#include "commands/ToggleToAllianceColorCommand.hpp"

#include <utility>

ToggleToAllianceColorCommand::ToggleToAllianceColorCommand(
    ToggleSubsystem& toggle,
    std::function<AllianceColor()> allianceSupplier)
    : toggle_(toggle), allianceSupplier_(std::move(allianceSupplier)) {
    addRequirement(&toggle_);
}

void ToggleToAllianceColorCommand::initialize() {
    toggle_.setLedPwm(Constants::Toggle::LED_PWM);
}

void ToggleToAllianceColorCommand::execute() {
    toggle_.setLedPwm(Constants::Toggle::LED_PWM);
    const AllianceColor alliance =
        allianceSupplier_ ? allianceSupplier_() : AllianceColor::RED;
    if (toggle_.matchesAlliance(alliance)) {
        toggle_.stop();
    } else {
        toggle_.setVelocity(Constants::Toggle::RUN_VELOCITY);
    }
}

void ToggleToAllianceColorCommand::end(bool /*interrupted*/) {
    toggle_.setLedPwm(0);
    toggle_.stop();
}
