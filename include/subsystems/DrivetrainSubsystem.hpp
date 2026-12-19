#pragma once

#include "command/Subsystem.hpp"
#include "lemlib/api.hpp"
#include "pros/imu.hpp"
#include "pros/motor_group.hpp"
#include "pros/rotation.hpp"

class DrivetrainSubsystem : public cmd::Subsystem {
public:
    DrivetrainSubsystem();

    // Non-copyable / non-movable because LemLib stores internal pointers to member devices
    DrivetrainSubsystem(const DrivetrainSubsystem&) = delete;
    DrivetrainSubsystem& operator=(const DrivetrainSubsystem&) = delete;
    DrivetrainSubsystem(DrivetrainSubsystem&&) = delete;
    DrivetrainSubsystem& operator=(DrivetrainSubsystem&&) = delete;

    void calibrate();
    void setPose(float x, float y, float theta);
    lemlib::Pose getPose() const;
    int calculateNearGoal() const;

    void arcade(int throttle, int turn);

    void moveToPoint(float x,
                     float y,
                     int timeout,
                     lemlib::MoveToPointParams params = {},
                     bool async = true);
    void turnToHeading(float theta,
                       int timeout,
                       lemlib::TurnToHeadingParams params = {},
                       bool async = true);
    void swingToHeading(float theta,
                        lemlib::DriveSide lockedSide,
                        int timeout,
                        lemlib::SwingToHeadingParams params = {},
                        bool async = true);
    void follow(const asset& path,
                float lookahead,
                int timeout,
                bool forwards = true,
                bool async = true);

    bool isInMotion() const;
    void cancelMotion();
    void cancelAllMotions();

    void resetHorizontalEncoder();
    double getHorizontalTicks() const;
    double getVerticalTicks() const;

private:
    pros::MotorGroup leftMotors_;
    pros::MotorGroup rightMotors_;
    pros::Imu imu_;
    mutable pros::Rotation horizontalEncoder_;
    mutable pros::Rotation verticalEncoder_;

    lemlib::TrackingWheel horizontalWheel_;
    lemlib::TrackingWheel verticalWheel_;
    lemlib::Drivetrain drivetrain_;
    lemlib::OdomSensors odomSensors_;
    lemlib::ControllerSettings lateralController_;
    lemlib::ControllerSettings angularController_;
    mutable lemlib::Chassis chassis_;
};
