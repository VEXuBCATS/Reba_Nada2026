#include "RobotContainer.hpp"

#include <memory>

#include "autos/AutoFactory.hpp"
#include "command/CommandScheduler.hpp"
#include "command/Commands.hpp"
#include "commands/ArcadeDriveCommand.hpp"
#include "commands/HoldElevatorLevelCommand.hpp"
#include "commands/IntakeCommand.hpp"
#include "commands/RunTimedAutoCommand.hpp"
#include "commands/ScoreDropCommand.hpp"
#include "commands/ToggleToAllianceColorCommand.hpp"
#include "pros/misc.hpp"

RobotContainer::RobotContainer()
    : controller_(pros::E_CONTROLLER_MASTER),
      display_(
          drivetrain_,
          elevator_,
          [this]() { toggleAlliance(); },
          [this]() { requestTimedAutoToggle(); },
          [this]() { cycleAutoMode(); },
          [this]() { return getAlliance(); },
          [this]() { return getSelectedAuto(); }) {}

void RobotContainer::initialize() {
    auto& scheduler = cmd::CommandScheduler::getInstance();
    scheduler.registerSubsystem(&drivetrain_);
    scheduler.registerSubsystem(&elevator_);
    scheduler.registerSubsystem(&claw_);
    scheduler.registerSubsystem(&wrist_);
    scheduler.registerSubsystem(&toggle_);

    display_.start();
    drivetrain_.calibrate();
    elevator_.initialize();

    configureDefaultCommands();
    configureBindings();
}

void RobotContainer::onAutonomousInit() {
    inTeleop_ = false;
    timedAutoToggleRequested_.store(false);
    activeTimedAuto_.reset();

    auto& scheduler = cmd::CommandScheduler::getInstance();
    scheduler.cancelAll();
    scheduler.setTriggersEnabled(false);
    scheduler.setDefaultCommandsEnabled(false);
    drivetrain_.cancelAllMotions();
}

void RobotContainer::onTeleopInit() {
    inTeleop_ = true;
    timedAutoToggleRequested_.store(false);
    activeTimedAuto_.reset();

    auto& scheduler = cmd::CommandScheduler::getInstance();
    scheduler.cancelAll();
    drivetrain_.cancelAllMotions();

    elevator_.setTargetLevel(Constants::Elevator::DEFAULT_LEVEL);
    scheduler.setDefaultCommandsEnabled(true);
    scheduler.setTriggersEnabled(true);
}

void RobotContainer::onDisabled() {
    inTeleop_ = false;
    timedAutoToggleRequested_.store(false);
    activeTimedAuto_.reset();

    auto& scheduler = cmd::CommandScheduler::getInstance();
    scheduler.cancelAll();
    scheduler.setTriggersEnabled(false);
    scheduler.setDefaultCommandsEnabled(false);
    drivetrain_.cancelAllMotions();
}

void RobotContainer::processDisplayRequests() {
    if (!inTeleop_ || !timedAutoToggleRequested_.exchange(false)) {
        return;
    }

    if (pros::competition::is_connected()) {
        display_.setStatus("Bloqueado: Comp", Constants::Autonomous::TIMED_AUTO_STATUS_HOLD_MS);
        return;
    }

    auto& scheduler = cmd::CommandScheduler::getInstance();
    if (activeTimedAuto_ != nullptr && scheduler.isScheduled(activeTimedAuto_)) {
        scheduler.cancel(activeTimedAuto_);
        activeTimedAuto_.reset();
        return;
    }

    scheduler.setTriggersEnabled(false);
    scheduler.cancelAll();
    drivetrain_.cancelAllMotions();

    activeTimedAuto_ = std::make_shared<RunTimedAutoCommand>(
        drivetrain_,
        elevator_,
        claw_,
        wrist_,
        toggle_,
        [this]() { return getAutonomousCommand(); },
        [this](const std::string& msg, std::uint32_t holdMs) { display_.setStatus(msg, holdMs); },
        [this]() {
            if (inTeleop_ && !pros::competition::is_disabled()) {
                cmd::CommandScheduler::getInstance().setTriggersEnabled(true);
            }
        });
    scheduler.schedule(activeTimedAuto_);
}

cmd::CommandPtr RobotContainer::getAutonomousCommand() {
    return AutoFactory::build(
        getSelectedAuto(),
        drivetrain_,
        elevator_,
        [this](const std::string& line2, const std::string& line3, std::uint32_t durationMs) {
            display_.showBanner(line2, line3, durationMs);
        });
}

void RobotContainer::toggleAlliance() {
    const AllianceColor next =
        (currentAlliance_.load() == AllianceColor::RED) ? AllianceColor::BLUE : AllianceColor::RED;
    currentAlliance_.store(next);
}

void RobotContainer::cycleAutoMode() {
    const auto count = static_cast<int>(AutoMode::COUNT);
    const auto next = (static_cast<int>(selectedAuto_.load()) + 1) % count;
    selectedAuto_.store(static_cast<AutoMode>(next));
}

void RobotContainer::requestTimedAutoToggle() {
    timedAutoToggleRequested_.store(true);
}

void RobotContainer::configureDefaultCommands() {
    drivetrain_.setDefaultCommand(std::make_shared<ArcadeDriveCommand>(
        drivetrain_,
        [this]() { return controller_.getLeftY(); },
        [this]() { return controller_.getRightX(); }));

    elevator_.setDefaultCommand(
        std::make_shared<HoldElevatorLevelCommand>(elevator_, drivetrain_));

    claw_.setDefaultCommand(cmd::run([this]() { claw_.retract(); }, {&claw_}));
}

void RobotContainer::configureBindings() {
    // L1: run toggle motor until optical sensor detects our alliance color
    controller_.l1().whileTrue(std::make_shared<ToggleToAllianceColorCommand>(
        toggle_, [this]() { return getAlliance(); }));

    // R1: toggle wrist pneumatic independently
    controller_.r1().onTrue(cmd::instant([this]() { wrist_.toggle(); }, {&wrist_}));

    // RIGHT_Y stick edge triggers: increment/decrement elevator target level (0..6)
    controller_.axisGreaterThan(pros::E_CONTROLLER_ANALOG_RIGHT_Y,
                                Constants::Controls::LEVEL_STICK_THRESHOLD)
        .onTrue(cmd::instant([this]() { elevator_.incrementLevel(); }));

    controller_.axisLessThan(pros::E_CONTROLLER_ANALOG_RIGHT_Y,
                             -Constants::Controls::LEVEL_STICK_THRESHOLD)
        .onTrue(cmd::instant([this]() { elevator_.decrementLevel(); }));

    // L2: lower elevator to 0, retract wrist, extend claw, reset level = 1;
    // on release (if R2 is not held), retract claw and hold elevator for 250 ms before raising
    auto intakeCmd = std::make_shared<IntakeCommand>(elevator_, claw_, wrist_);
    auto intakeReleaseCmd = cmd::sequence({
        cmd::instant([this]() { claw_.retract(); }, {&claw_}),
        cmd::wait(Constants::Elevator::INTAKE_RELEASE_DELAY_MS, {&elevator_, &claw_}),
    });

    controller_.l2().whileTrue(intakeCmd).onFalse(cmd::instant([this, intakeReleaseCmd]() {
        if (!controller_.isPressed(pros::E_CONTROLLER_DIGITAL_R2)) {
            cmd::CommandScheduler::getInstance().schedule(intakeReleaseCmd);
        }
    }));

    // R2: extend claw and drop elevator by -300 (when level != 0) while held
    controller_.r2().whileTrue(std::make_shared<ScoreDropCommand>(elevator_, claw_));
}
