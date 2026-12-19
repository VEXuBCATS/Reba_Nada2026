#include "subsystems/ClawSubsystem.hpp"

#include "Constants.hpp"

ClawSubsystem::ClawSubsystem()
    : piston_(Constants::Ports::CLAW_PISTON, false, false) {}

void ClawSubsystem::extend() {
    piston_.extend();
}

void ClawSubsystem::retract() {
    piston_.retract();
}

void ClawSubsystem::toggle() {
    piston_.toggle();
}

bool ClawSubsystem::isExtended() const {
    return piston_.is_extended();
}
