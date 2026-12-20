#include "commands/TeleopCommands.hpp"

#include "constants.h"
#include "controllerScreen.h"
#include "pros/rtos.hpp"

// ----------------------------------------------------------------------------
//  Recoger
// ----------------------------------------------------------------------------
IntakeCommand::IntakeCommand(ElevatorSubsystem& elevator, ClawSubsystem& claw,
                             WristSubsystem& wrist)
    : elevator_(elevator), claw_(claw), wrist_(wrist) {
    addRequirements({&elevator_, &claw_, &wrist_});
}

void IntakeCommand::initialize() {
    // Conserva el nivel de la pila (subido al soltar); solo evita el 0.
    if (elevator_.getSelectedLevel() < LEVEL_AFTER_INTAKE) {
        elevator_.setSelectedLevel(LEVEL_AFTER_INTAKE);
    }
    execute();
}

void IntakeCommand::execute() {
    wrist_.retract();
    claw_.extend();
    elevator_.moveToLevel(0);
}

// ----------------------------------------------------------------------------
//  Soltar
// ----------------------------------------------------------------------------
ReleaseCommand::ReleaseCommand(ElevatorSubsystem& elevator, ClawSubsystem& claw)
    : elevator_(elevator), claw_(claw) {
    addRequirements({&elevator_, &claw_});
}

void ReleaseCommand::initialize() {
    claw_.extend();
    if (elevator_.getSelectedLevel() != 0) {
        elevator_.moveBy(-ELEVATOR_RELEASE_DROP);
    }
}

void ReleaseCommand::execute() {
    claw_.extend();
}

// ----------------------------------------------------------------------------
//  Toggle
// ----------------------------------------------------------------------------
FindAllianceColorCommand::FindAllianceColorCommand(ToggleSubsystem& toggle) : toggle_(toggle) {
    addRequirement(&toggle_);
}

void FindAllianceColorCommand::initialize() {
    toggle_.startSearch();
}

void FindAllianceColorCommand::execute() {
    if (toggle_.updateSearch()) {
        rumbleController("..");  // encontró el color de la alianza
    }
}

void FindAllianceColorCommand::end(bool /*interrupted*/) {
    toggle_.stop();
}

// ----------------------------------------------------------------------------
//  Avisos de tiempo
// ----------------------------------------------------------------------------
void MatchTimerCommand::initialize() {
    startMs_ = pros::millis();
    warned1_ = false;
    warned2_ = false;
}

void MatchTimerCommand::execute() {
    const std::uint32_t elapsed = pros::millis() - startMs_;
    if (!warned1_ && elapsed >= DRIVER_PERIOD_MS - TIME_WARNING_1_MS) {
        rumbleController("- -");
        warned1_ = true;
    }
    if (!warned2_ && elapsed >= DRIVER_PERIOD_MS - TIME_WARNING_2_MS) {
        rumbleController("- - -");
        warned2_ = true;
    }
}

bool MatchTimerCommand::isFinished() {
    return warned2_;
}
