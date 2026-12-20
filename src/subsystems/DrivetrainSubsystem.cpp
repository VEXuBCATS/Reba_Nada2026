#include "subsystems/DrivetrainSubsystem.hpp"

#include <cmath>

#include "constants.h"
#include "robotConfigs.h"

namespace {
double distanceToGoal(const lemlib::Pose& pose, int goal) {
    return std::hypot(pose.x - GOAL_POSES[goal].x, pose.y - GOAL_POSES[goal].y);
}
}  // namespace

void DrivetrainSubsystem::periodic() {
    updateNearestGoal();
}

void DrivetrainSubsystem::calibrate() {
    ::chassis.calibrate();
    ::chassis.setPose(INITIAL_POSE.x, INITIAL_POSE.y, INITIAL_POSE.theta);
}

void DrivetrainSubsystem::arcade(int throttle, int turn) {
    ::chassis.arcade(throttle, turn);
}

void DrivetrainSubsystem::setPose(float x, float y, float theta) {
    ::chassis.setPose(x, y, theta);
}

lemlib::Pose DrivetrainSubsystem::getPose() const {
    return ::chassis.getPose();
}

void DrivetrainSubsystem::cancelAllMotions() {
    ::chassis.cancelAllMotions();
}

lemlib::Chassis& DrivetrainSubsystem::chassis() {
    return ::chassis;
}

int DrivetrainSubsystem::updateNearestGoal() {
    const lemlib::Pose pose = ::chassis.getPose();

    int closest = 0;
    double closestDistance = distanceToGoal(pose, 0);
    for (int goal = 1; goal < GOAL_COUNT; goal++) {
        const double distance = distanceToGoal(pose, goal);
        if (distance < closestDistance) {
            closest = goal;
            closestDistance = distance;
        }
    }

    // Solo cambia de meta si la nueva está claramente más cerca.
    if (nearestGoal_ < 0 ||
        distanceToGoal(pose, nearestGoal_) - closestDistance > GOAL_SWITCH_MARGIN_IN) {
        nearestGoal_ = closest;
    }
    return nearestGoal_;
}
