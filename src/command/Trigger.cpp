#include "command/Trigger.hpp"

#include <memory>
#include <utility>

#include "command/CommandScheduler.hpp"

namespace cmd {

Trigger::Trigger(std::function<bool()> condition)
    : condition_(std::move(condition)) {}

bool Trigger::get() const {
    return condition_ ? condition_() : false;
}

Trigger Trigger::operator&&(const Trigger& other) const {
    auto lhs = condition_;
    auto rhs = other.condition_;
    return Trigger([lhs, rhs]() { return (lhs && lhs()) && (rhs && rhs()); });
}

Trigger Trigger::operator||(const Trigger& other) const {
    auto lhs = condition_;
    auto rhs = other.condition_;
    return Trigger([lhs, rhs]() { return (lhs && lhs()) || (rhs && rhs()); });
}

Trigger Trigger::operator!() const {
    auto cond = condition_;
    return Trigger([cond]() { return !(cond && cond()); });
}

// Registra un poll que detecta flancos de la condición. El estado anterior se
// actualiza siempre, aunque los triggers estén apagados (autónomo): así, al
// prenderlos, un botón que ya estaba presionado no cuenta como flanco nuevo.
void Trigger::addEdgePoll(std::function<void(bool rising, bool falling)> onEdge) const {
    auto cond = condition_;
    auto prev = std::make_shared<bool>(false);
    CommandScheduler::getInstance().addTriggerPoll(
        [cond, prev, onEdge = std::move(onEdge)](bool enabled) {
            const bool current = cond && cond();
            if (enabled) {
                onEdge(!(*prev) && current, *prev && !current);
            }
            *prev = current;
        });
}

const Trigger& Trigger::onTrue(CommandPtr command) const {
    addEdgePoll([command](bool rising, bool /*falling*/) {
        if (rising) CommandScheduler::getInstance().schedule(command);
    });
    return *this;
}

const Trigger& Trigger::onFalse(CommandPtr command) const {
    addEdgePoll([command](bool /*rising*/, bool falling) {
        if (falling) CommandScheduler::getInstance().schedule(command);
    });
    return *this;
}

const Trigger& Trigger::whileTrue(CommandPtr command) const {
    addEdgePoll([command](bool rising, bool falling) {
        if (rising) {
            CommandScheduler::getInstance().schedule(command);
        } else if (falling) {
            CommandScheduler::getInstance().cancel(command);
        }
    });
    return *this;
}

const Trigger& Trigger::toggleOnTrue(CommandPtr command) const {
    addEdgePoll([command](bool rising, bool /*falling*/) {
        if (!rising) return;
        auto& scheduler = CommandScheduler::getInstance();
        if (scheduler.isScheduled(command)) {
            scheduler.cancel(command);
        } else {
            scheduler.schedule(command);
        }
    });
    return *this;
}

CommandController::CommandController(pros::controller_id_e_t id)
    : controller_(id) {}

Trigger CommandController::button(pros::controller_digital_e_t btn) const {
    return Trigger([this, btn]() { return isPressed(btn); });
}

Trigger CommandController::axisGreaterThan(pros::controller_analog_e_t axis, int threshold) const {
    return Trigger([this, axis, threshold]() { return controller_.get_analog(axis) >= threshold; });
}

Trigger CommandController::axisLessThan(pros::controller_analog_e_t axis, int threshold) const {
    return Trigger([this, axis, threshold]() { return controller_.get_analog(axis) <= threshold; });
}

bool CommandController::isPressed(pros::controller_digital_e_t btn) const {
    return controller_.get_digital(btn) != 0;
}

int CommandController::getLeftY() const {
    return controller_.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
}

int CommandController::getLeftX() const {
    return controller_.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_X);
}

int CommandController::getRightY() const {
    return controller_.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_Y);
}

int CommandController::getRightX() const {
    return controller_.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);
}

} // namespace cmd
