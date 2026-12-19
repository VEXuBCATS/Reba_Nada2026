#pragma once

#include <functional>
#include <memory>

#include "Constants.hpp"
#include "pros/rtos.hpp"
#include "subsystems/DrivetrainSubsystem.hpp"
#include "subsystems/ElevatorSubsystem.hpp"

class BrainDisplay {
public:
    BrainDisplay(const DrivetrainSubsystem& drivetrain,
                 const ElevatorSubsystem& elevator,
                 std::function<void()> onToggleAlliance,
                 std::function<void()> onCycleAuto,
                 std::function<AllianceColor()> allianceSupplier,
                 std::function<AutoMode()> autoSupplier);

    ~BrainDisplay();

    BrainDisplay(const BrainDisplay&) = delete;
    BrainDisplay& operator=(const BrainDisplay&) = delete;

    void start();

private:
    static void onLeftButton();
    static void onCenterButton();
    static void onRightButton();

    void renderLoop();

    static BrainDisplay* activeInstance_;

    const DrivetrainSubsystem& drivetrain_;
    const ElevatorSubsystem& elevator_;
    std::function<void()> onToggleAlliance_;
    std::function<void()> onCycleAuto_;
    std::function<AllianceColor()> allianceSupplier_;
    std::function<AutoMode()> autoSupplier_;
    bool centerPressed_ = false;
    std::unique_ptr<pros::Task> task_;
};
