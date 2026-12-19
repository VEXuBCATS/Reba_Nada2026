#include "subsystems/ElevatorSubsystem.hpp"

#include <algorithm>

ElevatorSubsystem::ElevatorSubsystem()
    : motors_({Constants::Ports::ELEVATOR_MOTOR_1, Constants::Ports::ELEVATOR_MOTOR_2},
              pros::v5::MotorGears::green) {}

void ElevatorSubsystem::initialize() {
    motors_.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
    motors_.brake();
    motors_.tare_position();
    moveToPosition(Constants::Elevator::MIN_HEIGHT);
}

void ElevatorSubsystem::setTargetLevel(int level) {
    targetLevel_ = std::clamp(level, Constants::Elevator::MIN_LEVEL, Constants::Elevator::MAX_LEVEL);
}

void ElevatorSubsystem::incrementLevel() {
    setTargetLevel(targetLevel_ + 1);
}

void ElevatorSubsystem::decrementLevel() {
    setTargetLevel(targetLevel_ - 1);
}

int ElevatorSubsystem::heightForLevel(int level, int nearGoal) const {
    const int clampedLevel =
        std::clamp(level, Constants::Elevator::MIN_LEVEL, Constants::Elevator::MAX_LEVEL);
    const int group = Constants::Elevator::goalGroup(nearGoal);
    return Constants::Elevator::LEVEL_HEIGHTS[static_cast<std::size_t>(clampedLevel)]
                                             [static_cast<std::size_t>(group)];
}

void ElevatorSubsystem::moveToLevel(int level, int nearGoal) {
    moveToPosition(heightForLevel(level, nearGoal), Constants::Elevator::VELOCITY);
}

void ElevatorSubsystem::moveToPosition(double position, int velocity) {
    motors_.move_absolute(position, velocity);
}

void ElevatorSubsystem::moveRelative(double delta, int velocity) {
    motors_.move_relative(delta, velocity);
}

double ElevatorSubsystem::getPosition() const {
    return motors_.get_position();
}
