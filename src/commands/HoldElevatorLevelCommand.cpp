#include "commands/HoldElevatorLevelCommand.hpp"

HoldElevatorLevelCommand::HoldElevatorLevelCommand(ElevatorSubsystem& elevator,
                                                   const DrivetrainSubsystem& drivetrain)
    : elevator_(elevator), drivetrain_(drivetrain) {
    addRequirement(&elevator_);
}

void HoldElevatorLevelCommand::execute() {
    elevator_.moveToLevel(elevator_.getTargetLevel(), drivetrain_.calculateNearGoal());
}
