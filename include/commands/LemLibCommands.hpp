#pragma once

#include <cstdint>

#include "command/Command.hpp"
#include "lemlib/api.hpp"
#include "subsystems/DrivetrainSubsystem.hpp"

class LemLibMotionCommand : public cmd::Command {
public:
    explicit LemLibMotionCommand(DrivetrainSubsystem& drivetrain);

    void initialize() override;
    void execute() override;
    bool isFinished() override;
    void end(bool interrupted) override;

protected:
    virtual void startMotion() = 0;

    DrivetrainSubsystem& drivetrain_;

private:
    static constexpr std::uint32_t kStartGraceMs = 50;

    std::uint32_t startTimeMs_ = 0;
    bool motionSeen_ = false;
};

class MoveToPointCommand : public LemLibMotionCommand {
public:
    MoveToPointCommand(DrivetrainSubsystem& drivetrain,
                       float x,
                       float y,
                       int timeout,
                       lemlib::MoveToPointParams params = {});

protected:
    void startMotion() override;

private:
    float x_;
    float y_;
    int timeout_;
    lemlib::MoveToPointParams params_;
};

class TurnToHeadingCommand : public LemLibMotionCommand {
public:
    TurnToHeadingCommand(DrivetrainSubsystem& drivetrain,
                         float theta,
                         int timeout,
                         lemlib::TurnToHeadingParams params = {});

protected:
    void startMotion() override;

private:
    float theta_;
    int timeout_;
    lemlib::TurnToHeadingParams params_;
};

class SwingToHeadingCommand : public LemLibMotionCommand {
public:
    SwingToHeadingCommand(DrivetrainSubsystem& drivetrain,
                          float theta,
                          lemlib::DriveSide lockedSide,
                          int timeout,
                          lemlib::SwingToHeadingParams params = {});

protected:
    void startMotion() override;

private:
    float theta_;
    lemlib::DriveSide lockedSide_;
    int timeout_;
    lemlib::SwingToHeadingParams params_;
};

class FollowPathCommand : public LemLibMotionCommand {
public:
    FollowPathCommand(DrivetrainSubsystem& drivetrain,
                      const asset& path,
                      float lookahead,
                      int timeout,
                      bool forwards = true);

protected:
    void startMotion() override;

private:
    const asset& path_;
    float lookahead_;
    int timeout_;
    bool forwards_;
};

class CalibrateOffsetCommand : public cmd::Command {
public:
    explicit CalibrateOffsetCommand(DrivetrainSubsystem& drivetrain);

    void initialize() override;
    void execute() override;
    bool isFinished() override;
    void end(bool interrupted) override;

private:
    enum class Phase { TURNING, DISPLAYING, DONE };

    static constexpr std::uint32_t kStartGraceMs = 50;
    static constexpr std::uint32_t kDisplayHoldMs = 1000;

    DrivetrainSubsystem& drivetrain_;
    Phase phase_ = Phase::TURNING;
    std::uint32_t phaseStartMs_ = 0;
    bool motionSeen_ = false;
};
