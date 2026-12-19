#pragma once

#include <cstdint>
#include <functional>
#include <memory>
#include <string>

#include "Constants.hpp"
#include "pros/rtos.hpp"
#include "subsystems/DrivetrainSubsystem.hpp"
#include "subsystems/ElevatorSubsystem.hpp"

class BrainDisplay {
public:
    BrainDisplay(const DrivetrainSubsystem& drivetrain,
                 const ElevatorSubsystem& elevator,
                 std::function<void()> onToggleAlliance,
                 std::function<void()> onRunTimedAuto,
                 std::function<void()> onCycleAuto,
                 std::function<AllianceColor()> allianceSupplier,
                 std::function<AutoMode()> autoSupplier);

    ~BrainDisplay();

    BrainDisplay(const BrainDisplay&) = delete;
    BrainDisplay& operator=(const BrainDisplay&) = delete;

    void start();

    // Thread-safe status text for line 3 (holdMs == 0 stays until replaced/cleared)
    void setStatus(const std::string& text, std::uint32_t holdMs = 0);
    void clearStatus();

    // Thread-safe temporary banner overriding lines 2 & 3 (e.g., autoOffset results)
    void showBanner(const std::string& line2,
                    const std::string& line3,
                    std::uint32_t durationMs);

private:
    static void onLeftButton();
    static void onCenterButton();
    static void onRightButton();

    void renderLoop();

    static BrainDisplay* activeInstance_;

    const DrivetrainSubsystem& drivetrain_;
    const ElevatorSubsystem& elevator_;
    std::function<void()> onToggleAlliance_;
    std::function<void()> onRunTimedAuto_;
    std::function<void()> onCycleAuto_;
    std::function<AllianceColor()> allianceSupplier_;
    std::function<AutoMode()> autoSupplier_;

    pros::Mutex stateMutex_;
    std::string statusText_;
    bool statusHasExpiry_ = false;
    std::uint32_t statusExpiryMs_ = 0;

    std::string bannerLine2_;
    std::string bannerLine3_;
    bool bannerActive_ = false;
    std::uint32_t bannerExpiryMs_ = 0;

    std::unique_ptr<pros::Task> task_;
};
