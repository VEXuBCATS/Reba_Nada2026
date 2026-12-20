#pragma once

#include <cstdint>

#include "command/Command.hpp"
#include "lemlib/api.hpp"
#include "subsystems/DrivetrainSubsystem.hpp"
#include "subsystems/ElevatorSubsystem.hpp"

// ============================================================================
//  Comandos para los autónomos. Cada movimiento de LemLib se lanza en modo
//  asíncrono y el comando termina cuando LemLib termina (o por su timeout).
// ============================================================================

class LemLibMotionCommand : public cmd::Command {
public:
    explicit LemLibMotionCommand(DrivetrainSubsystem& drivetrain);

    void initialize() override;
    void execute() override;
    bool isFinished() override;
    void end(bool interrupted) override;

protected:
    virtual void startMotion(lemlib::Chassis& chassis) = 0;

    DrivetrainSubsystem& drivetrain_;

private:
    // LemLib tarda un momento en marcar el movimiento como activo.
    static constexpr std::uint32_t START_GRACE_MS = 50;

    std::uint32_t startMs_ = 0;
    bool motionSeen_ = false;
};

class MoveToPointCommand : public LemLibMotionCommand {
public:
    MoveToPointCommand(DrivetrainSubsystem& drivetrain, float x, float y, int timeout,
                       lemlib::MoveToPointParams params = {});

protected:
    void startMotion(lemlib::Chassis& chassis) override;

private:
    float x_;
    float y_;
    int timeout_;
    lemlib::MoveToPointParams params_;
};

class TurnToHeadingCommand : public LemLibMotionCommand {
public:
    TurnToHeadingCommand(DrivetrainSubsystem& drivetrain, float theta, int timeout,
                         lemlib::TurnToHeadingParams params = {});

protected:
    void startMotion(lemlib::Chassis& chassis) override;

private:
    float theta_;
    int timeout_;
    lemlib::TurnToHeadingParams params_;
};

class SwingToHeadingCommand : public LemLibMotionCommand {
public:
    SwingToHeadingCommand(DrivetrainSubsystem& drivetrain, float theta,
                          lemlib::DriveSide lockedSide, int timeout,
                          lemlib::SwingToHeadingParams params = {});

protected:
    void startMotion(lemlib::Chassis& chassis) override;

private:
    float theta_;
    lemlib::DriveSide lockedSide_;
    int timeout_;
    lemlib::SwingToHeadingParams params_;
};

class FollowPathCommand : public LemLibMotionCommand {
public:
    FollowPathCommand(DrivetrainSubsystem& drivetrain, const asset& path, float lookahead,
                      int timeout, bool forwards = true);

protected:
    void startMotion(lemlib::Chassis& chassis) override;

private:
    const asset& path_;
    float lookahead_;
    int timeout_;
    bool forwards_;
};

// Mueve el elevador a un nivel de un tipo de goal y termina cuando llega
// (± ELEVATOR_TOLERANCE) o cuando pasa timeoutMs.
class ElevatorToLevelCommand : public cmd::Command {
public:
    ElevatorToLevelCommand(ElevatorSubsystem& elevator, int level, int goalType,
                           std::uint32_t timeoutMs);

    void initialize() override;
    bool isFinished() override;

private:
    ElevatorSubsystem& elevator_;
    int level_;
    int goalType_;
    std::uint32_t timeoutMs_;
    double target_ = 0;
    std::uint32_t startMs_ = 0;
};

// ============================================================================
//  Atajos para escribir autónomos como una lista de pasos:
//
//    cmd::sequence({
//        auton::setPose(drive, 0, -64, 0),
//        auton::followPath(drive, path1_txt, 4000),
//        auton::turnTo(drive, 180, 750),
//        cmd::parallel({auton::moveTo(drive, 0, 24, 1000),
//                       auton::elevatorTo(elevator, 0, GOAL_TALL, 1500)}),
//    });
// ============================================================================
namespace auton {

cmd::CommandPtr setPose(DrivetrainSubsystem& drive, float x, float y, float theta);

cmd::CommandPtr moveTo(DrivetrainSubsystem& drive, float x, float y, int timeout,
                       lemlib::MoveToPointParams params = {});

cmd::CommandPtr turnTo(DrivetrainSubsystem& drive, float theta, int timeout,
                       lemlib::TurnToHeadingParams params = {});

cmd::CommandPtr swingTo(DrivetrainSubsystem& drive, float theta, lemlib::DriveSide lockedSide,
                        int timeout, lemlib::SwingToHeadingParams params = {});

// Pure pursuit con el lookahead de constants.h (PATH_LOOKAHEAD_IN).
cmd::CommandPtr followPath(DrivetrainSubsystem& drive, const asset& path, int timeout,
                           bool forwards = true);

cmd::CommandPtr elevatorTo(ElevatorSubsystem& elevator, int level, int goalType,
                           std::uint32_t timeoutMs);

}  // namespace auton
