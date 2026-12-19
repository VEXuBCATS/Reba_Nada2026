#include "subsystems/WristSubsystem.hpp"

#include "Constants.hpp"

WristSubsystem::WristSubsystem()
    : wrist_(Constants::Ports::WRIST_PISTON, false, false) {}

void WristSubsystem::extend() {
    wrist_.extend();
}

void WristSubsystem::retract() {
    wrist_.retract();
}

void WristSubsystem::toggle() {
    wrist_.toggle();
}

bool WristSubsystem::isExtended() const {
    return wrist_.is_extended();
}
