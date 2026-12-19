#pragma once

#include <functional>

#include "command/Command.hpp"
#include "subsystems/DrivetrainSubsystem.hpp"

class ArcadeDriveCommand : public cmd::Command {
public:
    ArcadeDriveCommand(DrivetrainSubsystem& drivetrain,
                       std::function<int()> throttleSupplier,
                       std::function<int()> turnSupplier);

    void execute() override;

private:
    DrivetrainSubsystem& drivetrain_;
    std::function<int()> throttleSupplier_;
    std::function<int()> turnSupplier_;
};
