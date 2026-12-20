#pragma once

#include <functional>

#include "command/Command.hpp"
#include "pros/misc.hpp"

namespace cmd {

class Trigger {
public:
    explicit Trigger(std::function<bool()> condition);

    bool get() const;

    Trigger operator&&(const Trigger& other) const;
    Trigger operator||(const Trigger& other) const;
    Trigger operator!() const;

    const Trigger& onTrue(CommandPtr command) const;
    const Trigger& onFalse(CommandPtr command) const;
    const Trigger& whileTrue(CommandPtr command) const;
    const Trigger& toggleOnTrue(CommandPtr command) const;

private:
    void addEdgePoll(std::function<void(bool rising, bool falling)> onEdge) const;

    std::function<bool()> condition_;
};

class CommandController {
public:
    explicit CommandController(pros::controller_id_e_t id = pros::E_CONTROLLER_MASTER);

    Trigger button(pros::controller_digital_e_t btn) const;

    Trigger l1() const { return button(pros::E_CONTROLLER_DIGITAL_L1); }
    Trigger l2() const { return button(pros::E_CONTROLLER_DIGITAL_L2); }
    Trigger r1() const { return button(pros::E_CONTROLLER_DIGITAL_R1); }
    Trigger r2() const { return button(pros::E_CONTROLLER_DIGITAL_R2); }
    Trigger up() const { return button(pros::E_CONTROLLER_DIGITAL_UP); }
    Trigger down() const { return button(pros::E_CONTROLLER_DIGITAL_DOWN); }
    Trigger left() const { return button(pros::E_CONTROLLER_DIGITAL_LEFT); }
    Trigger right() const { return button(pros::E_CONTROLLER_DIGITAL_RIGHT); }
    Trigger a() const { return button(pros::E_CONTROLLER_DIGITAL_A); }
    Trigger b() const { return button(pros::E_CONTROLLER_DIGITAL_B); }
    Trigger x() const { return button(pros::E_CONTROLLER_DIGITAL_X); }
    Trigger y() const { return button(pros::E_CONTROLLER_DIGITAL_Y); }

    Trigger axisGreaterThan(pros::controller_analog_e_t axis, int threshold) const;
    Trigger axisLessThan(pros::controller_analog_e_t axis, int threshold) const;

    bool isPressed(pros::controller_digital_e_t btn) const;

    int getLeftY() const;
    int getLeftX() const;
    int getRightY() const;
    int getRightX() const;

    pros::Controller& raw() { return controller_; }

private:
    mutable pros::Controller controller_;
};

} // namespace cmd
