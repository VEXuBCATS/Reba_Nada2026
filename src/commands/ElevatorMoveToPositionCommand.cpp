#include "commands/ElevatorMoveToPositionCommand.hpp"

#include "pros/rtos.hpp"

ElevatorMoveToPositionCommand::ElevatorMoveToPositionCommand(ElevatorSubsystem& elevator,
                                                             double targetPosition,
                                                             std::uint32_t durationMs,
                                                             int velocity)
    : elevator_(elevator),
      targetPosition_(targetPosition),
      durationMs_(durationMs),
      velocity_(velocity) {
    addRequirement(&elevator_);
}

void ElevatorMoveToPositionCommand::initialize() {
    startTimeMs_ = pros::millis();
    elevator_.moveToPosition(targetPosition_, velocity_);
}

bool ElevatorMoveToPositionCommand::isFinished() {
    return (pros::millis() - startTimeMs_) >= durationMs_;
}
