#include "commands/AutoCommands.hpp"

#include <cmath>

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
