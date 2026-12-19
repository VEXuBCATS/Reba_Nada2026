#pragma once

#include "Constants.hpp"
#include "command/Command.hpp"
#include "subsystems/DrivetrainSubsystem.hpp"
#include "subsystems/ElevatorSubsystem.hpp"

class AutoFactory {
public:
    static cmd::CommandPtr build(AutoMode mode,
                                 DrivetrainSubsystem& drivetrain,
                                 ElevatorSubsystem& elevator);

    static cmd::CommandPtr buildAuto1(DrivetrainSubsystem& drivetrain);
    static cmd::CommandPtr buildAuto2(DrivetrainSubsystem& drivetrain,
                                      ElevatorSubsystem& elevator);
    static cmd::CommandPtr buildAutoTest(DrivetrainSubsystem& drivetrain,
                                         ElevatorSubsystem& elevator);
    static cmd::CommandPtr buildAutoOffset(DrivetrainSubsystem& drivetrain);
};
