#include "subsystems/ElevatorSubsystem.hpp"

#include <algorithm>

#include "constants.h"
#include "robotConfigs.h"

ElevatorSubsystem::ElevatorSubsystem(DrivetrainSubsystem& drivetrain)
    : drivetrain_(drivetrain), goalTypeOverride_(GOAL_TYPE_AUTO) {}

void ElevatorSubsystem::initialize() {
    elevator.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
    elevator.tare_position_all();
    moveToLevel(0);
}

bool ElevatorSubsystem::setSelectedLevel(int level) {
    const int clamped = std::clamp(level, 0, ELEVATOR_MAX_LEVEL);
    const bool changed = clamped != selectedLevel_;
    selectedLevel_ = clamped;
    return changed;
}

bool ElevatorSubsystem::setGoalTypeOverride(int goalType) {
    if (goalType < GOAL_TYPE_AUTO || goalType >= GOAL_TYPE_COUNT) return false;
    const bool changed = goalType != goalTypeOverride_;
    goalTypeOverride_ = goalType;
    return changed;
}

int ElevatorSubsystem::getActiveGoalType() {
    if (goalTypeOverride_ != GOAL_TYPE_AUTO) return goalTypeOverride_;
    int nearest = drivetrain_.getNearestGoal();
    if (nearest < 0) nearest = drivetrain_.updateNearestGoal();
    return GOAL_TYPE[nearest];
}

void ElevatorSubsystem::moveToLevel(int level) {
    moveToLevel(level, getActiveGoalType());
}

double ElevatorSubsystem::moveToLevel(int level, int goalType) {
    level = std::clamp(level, 0, ELEVATOR_MAX_LEVEL);
    goalType = std::clamp(goalType, 0, GOAL_TYPE_COUNT - 1);
    const double target = std::clamp(elevatorTarget(level, goalType), ELEVATOR_MIN_POSITION,
                                     ELEVATOR_MAX_POSITION);
    moveToPosition(target);
    return target;
}

void ElevatorSubsystem::moveBy(double deltaDegrees) {
    const double target = std::clamp(getPosition() + deltaDegrees, ELEVATOR_MIN_POSITION,
                                     ELEVATOR_MAX_POSITION);
    moveToPosition(target);
}

double ElevatorSubsystem::getPosition() const {
    return elevator.get_position();
}

void ElevatorSubsystem::moveToPosition(double position) {
    elevator.move_absolute(position, ELEVATOR_RPM);
}
