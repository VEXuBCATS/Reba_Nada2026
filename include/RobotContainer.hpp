#pragma once

#include <atomic>

#include "Constants.hpp"
#include "command/Command.hpp"
#include "command/Trigger.hpp"
#include "display/BrainDisplay.hpp"
#include "subsystems/ClawSubsystem.hpp"
#include "subsystems/DrivetrainSubsystem.hpp"
#include "subsystems/ElevatorSubsystem.hpp"
#include "subsystems/ToggleSubsystem.hpp"
#include "subsystems/WristSubsystem.hpp"

class RobotContainer {
public:
    RobotContainer();

    RobotContainer(const RobotContainer&) = delete;
    RobotContainer& operator=(const RobotContainer&) = delete;

    void initialize();
    void onAutonomousInit();
    void onTeleopInit();
    void onDisabled();

    // Processes asynchronous requests from the Brain LCD (e.g. center button 30s auto)
    void processDisplayRequests();

    cmd::CommandPtr getAutonomousCommand();

    AllianceColor getAlliance() const { return currentAlliance_.load(); }
    AutoMode getSelectedAuto() const { return selectedAuto_.load(); }
    void toggleAlliance();
    void cycleAutoMode();
    void requestTimedAutoToggle();

private:
    void configureDefaultCommands();
    void configureBindings();

    cmd::CommandController controller_;

    DrivetrainSubsystem drivetrain_;
    ElevatorSubsystem elevator_;
    ClawSubsystem claw_;
    WristSubsystem wrist_;
    ToggleSubsystem toggle_;

    std::atomic<AllianceColor> currentAlliance_{AllianceColor::RED};
    std::atomic<AutoMode> selectedAuto_{AutoMode::AUTO1};
    std::atomic<bool> timedAutoToggleRequested_{false};
    bool inTeleop_ = false;
    cmd::CommandPtr activeTimedAuto_;

    BrainDisplay display_;
};
