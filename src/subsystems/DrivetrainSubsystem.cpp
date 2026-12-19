#include "subsystems/DrivetrainSubsystem.hpp"

#include <cmath>
#include <limits>

#include "Constants.hpp"

DrivetrainSubsystem::DrivetrainSubsystem()
    : leftMotors_({Constants::Ports::LEFT_MOTOR_1,
                   Constants::Ports::LEFT_MOTOR_2,
                   Constants::Ports::LEFT_MOTOR_3},
                  pros::v5::MotorGears::blue),
      rightMotors_({Constants::Ports::RIGHT_MOTOR_1,
                    Constants::Ports::RIGHT_MOTOR_2,
                    Constants::Ports::RIGHT_MOTOR_3},
                   pros::v5::MotorGears::blue),
      imu_(Constants::Ports::IMU),
      horizontalEncoder_(Constants::Ports::HORIZONTAL_ENCODER),
      verticalEncoder_(Constants::Ports::VERTICAL_ENCODER),
      horizontalWheel_(&horizontalEncoder_,
                       lemlib::Omniwheel::NEW_2,
                       Constants::Drivetrain::HORIZONTAL_WHEEL_OFFSET),
      verticalWheel_(&verticalEncoder_,
                     lemlib::Omniwheel::NEW_2,
                     Constants::Drivetrain::VERTICAL_WHEEL_OFFSET),
      drivetrain_(&leftMotors_,
                  &rightMotors_,
                  Constants::Drivetrain::TRACK_WIDTH,
                  lemlib::Omniwheel::NEW_325,
                  Constants::Drivetrain::RPM,
                  Constants::Drivetrain::HORIZONTAL_DRIFT),
      odomSensors_(&verticalWheel_, nullptr, &horizontalWheel_, nullptr, &imu_),
      lateralController_(Constants::Drivetrain::LATERAL_KP,
                         Constants::Drivetrain::LATERAL_KI,
                         Constants::Drivetrain::LATERAL_KD,
                         0,
                         0,
                         0,
                         0,
                         0,
                         0),
      angularController_(Constants::Drivetrain::ANGULAR_KP,
                         Constants::Drivetrain::ANGULAR_KI,
                         Constants::Drivetrain::ANGULAR_KD,
                         0,
                         0,
                         0,
                         0,
                         0,
                         Constants::Drivetrain::ANGULAR_SLEW),
      chassis_(drivetrain_, lateralController_, angularController_, odomSensors_) {}

void DrivetrainSubsystem::calibrate() {
    chassis_.calibrate();
    setPose(Constants::Drivetrain::INITIAL_POSE.x,
            Constants::Drivetrain::INITIAL_POSE.y,
            Constants::Drivetrain::INITIAL_POSE.theta);
}

void DrivetrainSubsystem::setPose(float x, float y, float theta) {
    chassis_.setPose(x, y, theta);
}

lemlib::Pose DrivetrainSubsystem::getPose() const {
    return chassis_.getPose();
}

int DrivetrainSubsystem::calculateNearGoal() const {
    const lemlib::Pose pose = chassis_.getPose();
    int nearestIndex = 0;
    double bestDistance = std::numeric_limits<double>::max();

    for (std::size_t i = 0; i < Constants::Field::GOAL_POSES.size(); ++i) {
        const double dist = std::hypot(pose.x - Constants::Field::GOAL_POSES[i].x,
                                       pose.y - Constants::Field::GOAL_POSES[i].y);
        if (dist < bestDistance) {
            bestDistance = dist;
            nearestIndex = static_cast<int>(i);
        }
    }
    return nearestIndex;
}

void DrivetrainSubsystem::arcade(int throttle, int turn) {
    chassis_.arcade(throttle, turn);
}

void DrivetrainSubsystem::moveToPoint(float x,
                                      float y,
                                      int timeout,
                                      lemlib::MoveToPointParams params,
                                      bool async) {
    chassis_.moveToPoint(x, y, timeout, params, async);
}

void DrivetrainSubsystem::turnToHeading(float theta,
                                        int timeout,
                                        lemlib::TurnToHeadingParams params,
                                        bool async) {
    chassis_.turnToHeading(theta, timeout, params, async);
}

void DrivetrainSubsystem::swingToHeading(float theta,
                                         lemlib::DriveSide lockedSide,
                                         int timeout,
                                         lemlib::SwingToHeadingParams params,
                                         bool async) {
    chassis_.swingToHeading(theta, lockedSide, timeout, params, async);
}

void DrivetrainSubsystem::follow(const asset& path,
                                 float lookahead,
                                 int timeout,
                                 bool forwards,
                                 bool async) {
    chassis_.follow(path, lookahead, timeout, forwards, async);
}

bool DrivetrainSubsystem::isInMotion() const {
    return chassis_.isInMotion();
}

void DrivetrainSubsystem::cancelMotion() {
    chassis_.cancelMotion();
}

void DrivetrainSubsystem::cancelAllMotions() {
    chassis_.cancelAllMotions();
}

void DrivetrainSubsystem::resetTrackingEncoders() {
    horizontalEncoder_.reset_position();
    verticalEncoder_.reset_position();
}

double DrivetrainSubsystem::getHorizontalTicks() const {
    return static_cast<double>(horizontalEncoder_.get_position());
}

double DrivetrainSubsystem::getVerticalTicks() const {
    return static_cast<double>(verticalEncoder_.get_position());
}
