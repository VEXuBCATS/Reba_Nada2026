#include "commands/LemLibCommands.hpp"

#include <cmath>
#include <cstdio>
#include <utility>

#include "Constants.hpp"
#include "pros/llemu.hpp"
#include "pros/rtos.hpp"

LemLibMotionCommand::LemLibMotionCommand(DrivetrainSubsystem& drivetrain)
    : drivetrain_(drivetrain) {
    addRequirement(&drivetrain_);
}

void LemLibMotionCommand::initialize() {
    startTimeMs_ = pros::millis();
    motionSeen_ = false;
    startMotion();
}

void LemLibMotionCommand::execute() {
    if (drivetrain_.isInMotion()) {
        motionSeen_ = true;
    }
}

bool LemLibMotionCommand::isFinished() {
    if (motionSeen_) {
        return !drivetrain_.isInMotion();
    }
    const std::uint32_t elapsed = pros::millis() - startTimeMs_;
    return elapsed >= kStartGraceMs && !drivetrain_.isInMotion();
}

void LemLibMotionCommand::end(bool interrupted) {
    if (interrupted) {
        drivetrain_.cancelMotion();
    }
}

MoveToPointCommand::MoveToPointCommand(DrivetrainSubsystem& drivetrain,
                                       float x,
                                       float y,
                                       int timeout,
                                       lemlib::MoveToPointParams params)
    : LemLibMotionCommand(drivetrain), x_(x), y_(y), timeout_(timeout), params_(params) {}

void MoveToPointCommand::startMotion() {
    drivetrain_.moveToPoint(x_, y_, timeout_, params_, true);
}

TurnToHeadingCommand::TurnToHeadingCommand(DrivetrainSubsystem& drivetrain,
                                           float theta,
                                           int timeout,
                                           lemlib::TurnToHeadingParams params)
    : LemLibMotionCommand(drivetrain), theta_(theta), timeout_(timeout), params_(params) {}

void TurnToHeadingCommand::startMotion() {
    drivetrain_.turnToHeading(theta_, timeout_, params_, true);
}

SwingToHeadingCommand::SwingToHeadingCommand(DrivetrainSubsystem& drivetrain,
                                             float theta,
                                             lemlib::DriveSide lockedSide,
                                             int timeout,
                                             lemlib::SwingToHeadingParams params)
    : LemLibMotionCommand(drivetrain),
      theta_(theta),
      lockedSide_(lockedSide),
      timeout_(timeout),
      params_(params) {}

void SwingToHeadingCommand::startMotion() {
    drivetrain_.swingToHeading(theta_, lockedSide_, timeout_, params_, true);
}

FollowPathCommand::FollowPathCommand(DrivetrainSubsystem& drivetrain,
                                     const asset& path,
                                     float lookahead,
                                     int timeout,
                                     bool forwards)
    : LemLibMotionCommand(drivetrain),
      path_(path),
      lookahead_(lookahead),
      timeout_(timeout),
      forwards_(forwards) {}

void FollowPathCommand::startMotion() {
    drivetrain_.follow(path_, lookahead_, timeout_, forwards_, true);
}

CalibrateOffsetCommand::CalibrateOffsetCommand(DrivetrainSubsystem& drivetrain,
                                               BannerCallbackFn bannerCallback)
    : drivetrain_(drivetrain), bannerCallback_(std::move(bannerCallback)) {
    addRequirement(&drivetrain_);
}

void CalibrateOffsetCommand::initialize() {
    phase_ = Phase::TURNING;
    phaseStartMs_ = pros::millis();
    motionSeen_ = false;
    drivetrain_.resetTrackingEncoders();
    drivetrain_.turnToHeading(1800.0f, 4000, {.maxSpeed = 80}, true);
}

void CalibrateOffsetCommand::execute() {
    if (phase_ == Phase::TURNING) {
        if (drivetrain_.isInMotion()) {
            motionSeen_ = true;
        }
        const bool turnDone =
            motionSeen_ ? !drivetrain_.isInMotion()
                        : ((pros::millis() - phaseStartMs_) >= kStartGraceMs &&
                           !drivetrain_.isInMotion());
        if (turnDone) {
            const double horizontalTicks = drivetrain_.getHorizontalTicks();
            const double verticalTicks = drivetrain_.getVerticalTicks();

            constexpr double kPi = 3.14159265358979323846;
            const double radiansTurned = 1800.0 * (kPi / 180.0);
            const double inchesPerRev = Constants::Drivetrain::TRACKING_WHEEL_DIAMETER * kPi;

            const double horizontalInches = (horizontalTicks / 360.0) * inchesPerRev;
            const double verticalInches = (verticalTicks / 360.0) * inchesPerRev;
            const double horizontalOffset = horizontalInches / radiansTurned;
            const double verticalOffset = verticalInches / radiansTurned;

            char hBuf[48];
            char vBuf[48];
            std::snprintf(hBuf, sizeof(hBuf), "Offset Horiz: %.3f", horizontalOffset);
            std::snprintf(vBuf, sizeof(vBuf), "Offset Vert: %.3f", verticalOffset);

            if (bannerCallback_) {
                bannerCallback_(hBuf, vBuf, Constants::Autonomous::OFFSET_DISPLAY_HOLD_MS);
            } else {
                pros::lcd::print(2, "%s", hBuf);
                pros::lcd::print(3, "%s", vBuf);
            }

            phase_ = Phase::DISPLAYING;
            phaseStartMs_ = pros::millis();
        }
    } else if (phase_ == Phase::DISPLAYING) {
        if ((pros::millis() - phaseStartMs_) >= Constants::Autonomous::OFFSET_DISPLAY_HOLD_MS) {
            phase_ = Phase::DONE;
        }
    }
}

bool CalibrateOffsetCommand::isFinished() {
    return phase_ == Phase::DONE;
}

void CalibrateOffsetCommand::end(bool interrupted) {
    if (interrupted) {
        drivetrain_.cancelMotion();
    }
}
