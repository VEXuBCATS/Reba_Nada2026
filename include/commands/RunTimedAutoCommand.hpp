#pragma once

#include <cstdint>
#include <functional>
#include <string>

#include "Constants.hpp"
#include "command/Command.hpp"
#include "subsystems/ClawSubsystem.hpp"
#include "subsystems/DrivetrainSubsystem.hpp"
#include "subsystems/ElevatorSubsystem.hpp"
#include "subsystems/ToggleSubsystem.hpp"
#include "subsystems/WristSubsystem.hpp"

class RunTimedAutoCommand : public cmd::Command {
public:
    using AutoFactoryFn = std::function<cmd::CommandPtr()>;
    using StatusCallbackFn = std::function<void(const std::string&, std::uint32_t)>;
    using FinishedCallbackFn = std::function<void()>;

    RunTimedAutoCommand(
        DrivetrainSubsystem& drivetrain,
        ElevatorSubsystem& elevator,
        ClawSubsystem& claw,
        WristSubsystem& wrist,
        ToggleSubsystem& toggle,
        AutoFactoryFn autoFactory,
        StatusCallbackFn statusCallback,
        FinishedCallbackFn onFinishedCallback,
        std::uint32_t countdownSeconds = Constants::Autonomous::TIMED_AUTO_COUNTDOWN_S,
        std::uint32_t maxDurationMs = Constants::Autonomous::TIMED_AUTO_DURATION_MS);

    void initialize() override;
    void execute() override;
    bool isFinished() override;
    void end(bool interrupted) override;

private:
    enum class Phase { COUNTDOWN, RUNNING, DONE };

    void stopAllActuators();
    void reportStatus(const std::string& message, std::uint32_t holdMs = 0);

    DrivetrainSubsystem& drivetrain_;
    ElevatorSubsystem& elevator_;
    ClawSubsystem& claw_;
    WristSubsystem& wrist_;
    ToggleSubsystem& toggle_;

    AutoFactoryFn autoFactory_;
    StatusCallbackFn statusCallback_;
    FinishedCallbackFn onFinishedCallback_;

    std::uint32_t countdownSeconds_;
    std::uint32_t maxDurationMs_;

    Phase phase_ = Phase::DONE;
    std::uint32_t phaseStartMs_ = 0;
    std::uint32_t lastDisplayedSecond_ = 0;
    bool timedOut_ = false;
    cmd::CommandPtr autoCommand_;
};
