#include "commands/ArcadeDriveCommand.hpp"

#include <utility>

ArcadeDriveCommand::ArcadeDriveCommand(DrivetrainSubsystem& drivetrain,
                                       std::function<int()> throttleSupplier,
                                       std::function<int()> turnSupplier)
    : drivetrain_(drivetrain),
      throttleSupplier_(std::move(throttleSupplier)),
      turnSupplier_(std::move(turnSupplier)) {
    addRequirement(&drivetrain_);
}

void ArcadeDriveCommand::execute() {
    const int throttle = throttleSupplier_ ? throttleSupplier_() : 0;
    const int turn = turnSupplier_ ? turnSupplier_() : 0;
    drivetrain_.arcade(throttle, turn);
}
