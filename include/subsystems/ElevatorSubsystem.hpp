#pragma once

#include "Constants.hpp"
#include "command/Subsystem.hpp"
#include "pros/motor_group.hpp"

class ElevatorSubsystem : public cmd::Subsystem {
public:
    ElevatorSubsystem();

    void initialize();

    void setTargetLevel(int level);
    void incrementLevel();
    void decrementLevel();
    int getTargetLevel() const { return targetLevel_; }

    int heightForLevel(int level, int nearGoal) const;
    void moveToLevel(int level, int nearGoal);
    void moveToPosition(double position, int velocity = Constants::Elevator::VELOCITY);
    void moveRelative(double delta, int velocity = Constants::Elevator::VELOCITY);

    double getPosition() const;

private:
    mutable pros::MotorGroup motors_;
    int targetLevel_ = Constants::Elevator::DEFAULT_LEVEL;
};
