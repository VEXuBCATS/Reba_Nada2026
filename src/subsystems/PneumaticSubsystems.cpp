#include "subsystems/PneumaticSubsystems.hpp"

#include "robotConfigs.h"

ClawSubsystem::ClawSubsystem() : PistonSubsystem(claw) {}

WristSubsystem::WristSubsystem() : PistonSubsystem(wrist) {}
