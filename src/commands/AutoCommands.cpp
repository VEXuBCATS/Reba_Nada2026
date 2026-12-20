#include "commands/AutoCommands.hpp"

#include <cmath>
#include <memory>

#include "command/Commands.hpp"
#include "constants.h"
#include "pros/rtos.hpp"

// ----------------------------------------------------------------------------
//  Base de los movimientos de LemLib
// ----------------------------------------------------------------------------
LemLibMotionCommand::LemLibMotionCommand(DrivetrainSubsystem& drivetrain)
    : drivetrain_(drivetrain) {
    addRequirement(&drivetrain_);
}

void LemLibMotionCommand::initialize() {
    startMs_ = pros::millis();
    motionSeen_ = false;
    startMotion(drivetrain_.chassis());
}

void LemLibMotionCommand::execute() {
    if (drivetrain_.chassis().isInMotion()) {
        motionSeen_ = true;
    }
}

bool LemLibMotionCommand::isFinished() {
    const bool inMotion = drivetrain_.chassis().isInMotion();
    if (motionSeen_) return !inMotion;
    return pros::millis() - startMs_ >= START_GRACE_MS && !inMotion;
}

void LemLibMotionCommand::end(bool interrupted) {
    if (interrupted) {
        drivetrain_.chassis().cancelMotion();
    }
}

// ----------------------------------------------------------------------------
//  Movimientos
// ----------------------------------------------------------------------------
MoveToPointCommand::MoveToPointCommand(DrivetrainSubsystem& drivetrain, float x, float y,
                                       int timeout, lemlib::MoveToPointParams params)
    : LemLibMotionCommand(drivetrain), x_(x), y_(y), timeout_(timeout), params_(params) {}

void MoveToPointCommand::startMotion(lemlib::Chassis& chassis) {
    chassis.moveToPoint(x_, y_, timeout_, params_, true);
}

TurnToHeadingCommand::TurnToHeadingCommand(DrivetrainSubsystem& drivetrain, float theta,
                                           int timeout, lemlib::TurnToHeadingParams params)
    : LemLibMotionCommand(drivetrain), theta_(theta), timeout_(timeout), params_(params) {}

void TurnToHeadingCommand::startMotion(lemlib::Chassis& chassis) {
    chassis.turnToHeading(theta_, timeout_, params_, true);
}

SwingToHeadingCommand::SwingToHeadingCommand(DrivetrainSubsystem& drivetrain, float theta,
                                             lemlib::DriveSide lockedSide, int timeout,
                                             lemlib::SwingToHeadingParams params)
    : LemLibMotionCommand(drivetrain),
      theta_(theta),
      lockedSide_(lockedSide),
      timeout_(timeout),
      params_(params) {}

void SwingToHeadingCommand::startMotion(lemlib::Chassis& chassis) {
    chassis.swingToHeading(theta_, lockedSide_, timeout_, params_, true);
}

FollowPathCommand::FollowPathCommand(DrivetrainSubsystem& drivetrain, const asset& path,
                                     float lookahead, int timeout, bool forwards)
    : LemLibMotionCommand(drivetrain),
      path_(path),
      lookahead_(lookahead),
      timeout_(timeout),
      forwards_(forwards) {}

void FollowPathCommand::startMotion(lemlib::Chassis& chassis) {
    chassis.follow(path_, lookahead_, timeout_, forwards_, true);
}

// ----------------------------------------------------------------------------
//  Elevador
// ----------------------------------------------------------------------------
ElevatorToLevelCommand::ElevatorToLevelCommand(ElevatorSubsystem& elevator, int level,
                                               int goalType, std::uint32_t timeoutMs)
    : elevator_(elevator), level_(level), goalType_(goalType), timeoutMs_(timeoutMs) {
    addRequirement(&elevator_);
}

void ElevatorToLevelCommand::initialize() {
    startMs_ = pros::millis();
    target_ = elevator_.moveToLevel(level_, goalType_);
}

bool ElevatorToLevelCommand::isFinished() {
    return std::fabs(elevator_.getPosition() - target_) <= ELEVATOR_TOLERANCE ||
           pros::millis() - startMs_ >= timeoutMs_;
}

// ----------------------------------------------------------------------------
//  Atajos
// ----------------------------------------------------------------------------
namespace auton {

cmd::CommandPtr setPose(DrivetrainSubsystem& drive, float x, float y, float theta) {
    return cmd::instant([&drive, x, y, theta] { drive.setPose(x, y, theta); }, {&drive});
}

cmd::CommandPtr moveTo(DrivetrainSubsystem& drive, float x, float y, int timeout,
                       lemlib::MoveToPointParams params) {
    return std::make_shared<MoveToPointCommand>(drive, x, y, timeout, params);
}

cmd::CommandPtr turnTo(DrivetrainSubsystem& drive, float theta, int timeout,
                       lemlib::TurnToHeadingParams params) {
    return std::make_shared<TurnToHeadingCommand>(drive, theta, timeout, params);
}

cmd::CommandPtr swingTo(DrivetrainSubsystem& drive, float theta, lemlib::DriveSide lockedSide,
                        int timeout, lemlib::SwingToHeadingParams params) {
    return std::make_shared<SwingToHeadingCommand>(drive, theta, lockedSide, timeout, params);
}

cmd::CommandPtr followPath(DrivetrainSubsystem& drive, const asset& path, int timeout,
                           bool forwards) {
    return std::make_shared<FollowPathCommand>(drive, path, PATH_LOOKAHEAD_IN, timeout, forwards);
}

cmd::CommandPtr elevatorTo(ElevatorSubsystem& elevator, int level, int goalType,
                           std::uint32_t timeoutMs) {
    return std::make_shared<ElevatorToLevelCommand>(elevator, level, goalType, timeoutMs);
}

}  // namespace auton
