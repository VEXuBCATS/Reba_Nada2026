#include "commands/RunTimedAutoCommand.hpp"

#include <utility>

#include "pros/rtos.hpp"

RunTimedAutoCommand::RunTimedAutoCommand(DrivetrainSubsystem& drivetrain,
                                         ElevatorSubsystem& elevator,
                                         ClawSubsystem& claw,
                                         WristSubsystem& wrist,
                                         ToggleSubsystem& toggle,
                                         AutoFactoryFn autoFactory,
                                         StatusCallbackFn statusCallback,
                                         FinishedCallbackFn onFinishedCallback,
                                         std::uint32_t countdownSeconds,
                                         std::uint32_t maxDurationMs)
    : drivetrain_(drivetrain),
      elevator_(elevator),
      claw_(claw),
      wrist_(wrist),
      toggle_(toggle),
      autoFactory_(std::move(autoFactory)),
      statusCallback_(std::move(statusCallback)),
      onFinishedCallback_(std::move(onFinishedCallback)),
      countdownSeconds_(countdownSeconds),
      maxDurationMs_(maxDurationMs) {
    addRequirements({&drivetrain_, &elevator_, &claw_, &wrist_, &toggle_});
}

void RunTimedAutoCommand::initialize() {
    stopAllActuators();
    autoCommand_.reset();
    timedOut_ = false;
    phaseStartMs_ = pros::millis();

    if (countdownSeconds_ > 0) {
        phase_ = Phase::COUNTDOWN;
        lastDisplayedSecond_ = countdownSeconds_;
        reportStatus("Auto en: " + std::to_string(countdownSeconds_));
    } else {
        autoCommand_ = autoFactory_ ? autoFactory_() : nullptr;
        if (autoCommand_ != nullptr) {
            phase_ = Phase::RUNNING;
            lastDisplayedSecond_ = (maxDurationMs_ + 999) / 1000;
            reportStatus("Auto: " + std::to_string(lastDisplayedSecond_) + "s");
            autoCommand_->initialize();
        } else {
            phase_ = Phase::DONE;
        }
    }
}

void RunTimedAutoCommand::execute() {
    const std::uint32_t now = pros::millis();
    const std::uint32_t elapsed = now - phaseStartMs_;

    if (phase_ == Phase::COUNTDOWN) {
        const std::uint32_t countdownMs = countdownSeconds_ * 1000;
        if (elapsed >= countdownMs) {
            autoCommand_ = autoFactory_ ? autoFactory_() : nullptr;
            if (autoCommand_ == nullptr) {
                phase_ = Phase::DONE;
                return;
            }
            phase_ = Phase::RUNNING;
            phaseStartMs_ = now;
            lastDisplayedSecond_ = (maxDurationMs_ + 999) / 1000;
            reportStatus("Auto: " + std::to_string(lastDisplayedSecond_) + "s");
            autoCommand_->initialize();
            return;
        }

        const std::uint32_t remainingSec = ((countdownMs - elapsed) + 999) / 1000;
        if (remainingSec != lastDisplayedSecond_) {
            lastDisplayedSecond_ = remainingSec;
            reportStatus("Auto en: " + std::to_string(remainingSec));
        }
        return;
    }

    if (phase_ == Phase::RUNNING) {
        if (elapsed >= maxDurationMs_) {
            if (autoCommand_ != nullptr) {
                autoCommand_->end(true);
                autoCommand_.reset();
            }
            stopAllActuators();
            timedOut_ = true;
            phase_ = Phase::DONE;
            return;
        }

        const std::uint32_t remainingSec = ((maxDurationMs_ - elapsed) + 999) / 1000;
        if (remainingSec != lastDisplayedSecond_) {
            lastDisplayedSecond_ = remainingSec;
            reportStatus("Auto: " + std::to_string(remainingSec) + "s");
        }

        if (autoCommand_ != nullptr) {
            autoCommand_->execute();
            if (autoCommand_->isFinished()) {
                autoCommand_->end(false);
                autoCommand_.reset();
                stopAllActuators();
                phase_ = Phase::DONE;
            }
        } else {
            phase_ = Phase::DONE;
        }
    }
}

bool RunTimedAutoCommand::isFinished() {
    return phase_ == Phase::DONE;
}

void RunTimedAutoCommand::end(bool interrupted) {
    if (autoCommand_ != nullptr) {
        autoCommand_->end(true);
        autoCommand_.reset();
    }
    stopAllActuators();
    phase_ = Phase::DONE;

    if (interrupted) {
        reportStatus("Auto cancelado", Constants::Autonomous::TIMED_AUTO_STATUS_HOLD_MS);
    } else if (timedOut_) {
        reportStatus("Auto finalizado (30s)", Constants::Autonomous::TIMED_AUTO_STATUS_HOLD_MS);
    } else {
        reportStatus("Auto finalizado", Constants::Autonomous::TIMED_AUTO_STATUS_HOLD_MS);
    }

    if (onFinishedCallback_) {
        onFinishedCallback_();
    }
}

void RunTimedAutoCommand::stopAllActuators() {
    drivetrain_.cancelAllMotions();
    drivetrain_.arcade(0, 0);
    toggle_.setLedPwm(0);
    toggle_.stop();
}

void RunTimedAutoCommand::reportStatus(const std::string& message, std::uint32_t holdMs) {
    if (statusCallback_) {
        statusCallback_(message, holdMs);
    }
}
