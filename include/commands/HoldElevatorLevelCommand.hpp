#pragma once

#include "command/Command.hpp"
#include "subsystems/DrivetrainSubsystem.hpp"
#include "subsystems/ElevatorSubsystem.hpp"

class HoldElevatorLevelCommand : public cmd::Command {
public:
    HoldElevatorLevelCommand(ElevatorSubsystem& elevator,
                             const DrivetrainSubsystem& drivetrain);

    void execute() override;

private:
    ElevatorSubsystem& elevator_;
    const DrivetrainSubsystem& drivetrain_;
};
