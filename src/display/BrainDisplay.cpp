#include "display/BrainDisplay.hpp"

#include <mutex>
#include <utility>

#include "pros/llemu.hpp"

BrainDisplay* BrainDisplay::activeInstance_ = nullptr;

BrainDisplay::BrainDisplay(const DrivetrainSubsystem& drivetrain,
                           const ElevatorSubsystem& elevator,
                           std::function<void()> onToggleAlliance,
                           std::function<void()> onRunTimedAuto,
                           std::function<void()> onCycleAuto,
                           std::function<AllianceColor()> allianceSupplier,
                           std::function<AutoMode()> autoSupplier)
    : drivetrain_(drivetrain),
      elevator_(elevator),
      onToggleAlliance_(std::move(onToggleAlliance)),
      onRunTimedAuto_(std::move(onRunTimedAuto)),
      onCycleAuto_(std::move(onCycleAuto)),
      allianceSupplier_(std::move(allianceSupplier)),
      autoSupplier_(std::move(autoSupplier)) {}

BrainDisplay::~BrainDisplay() {
    if (activeInstance_ == this) {
        activeInstance_ = nullptr;
    }
}

void BrainDisplay::start() {
    pros::lcd::initialize();
    activeInstance_ = this;

    pros::lcd::register_btn0_cb(&BrainDisplay::onLeftButton);
    pros::lcd::register_btn1_cb(&BrainDisplay::onCenterButton);
    pros::lcd::register_btn2_cb(&BrainDisplay::onRightButton);

    if (task_ == nullptr) {
        task_ = std::make_unique<pros::Task>([this]() { renderLoop(); });
    }
}

void BrainDisplay::setStatus(const std::string& text, std::uint32_t holdMs) {
    std::lock_guard<pros::Mutex> lock(stateMutex_);
    statusText_ = text;
    if (holdMs > 0) {
        statusHasExpiry_ = true;
        statusExpiryMs_ = pros::millis() + holdMs;
    } else {
        statusHasExpiry_ = false;
        statusExpiryMs_ = 0;
    }
}

void BrainDisplay::clearStatus() {
    std::lock_guard<pros::Mutex> lock(stateMutex_);
    statusText_.clear();
    statusHasExpiry_ = false;
    statusExpiryMs_ = 0;
}

void BrainDisplay::showBanner(const std::string& line2,
                              const std::string& line3,
                              std::uint32_t durationMs) {
    std::lock_guard<pros::Mutex> lock(stateMutex_);
    bannerLine2_ = line2;
    bannerLine3_ = line3;
    bannerActive_ = true;
    bannerExpiryMs_ = pros::millis() + durationMs;
}

void BrainDisplay::onLeftButton() {
    if (activeInstance_ != nullptr && activeInstance_->onToggleAlliance_) {
        activeInstance_->onToggleAlliance_();
    }
}

void BrainDisplay::onCenterButton() {
    if (activeInstance_ != nullptr && activeInstance_->onRunTimedAuto_) {
        activeInstance_->onRunTimedAuto_();
    }
}

void BrainDisplay::onRightButton() {
    if (activeInstance_ != nullptr && activeInstance_->onCycleAuto_) {
        activeInstance_->onCycleAuto_();
    }
}

void BrainDisplay::renderLoop() {
    while (true) {
        const AllianceColor alliance =
            allianceSupplier_ ? allianceSupplier_() : AllianceColor::RED;
        const AutoMode mode = autoSupplier_ ? autoSupplier_() : AutoMode::AUTO1;
        const auto modeIndex = static_cast<std::size_t>(mode);
        const char* autoName = (modeIndex < kAutoModeNames.size()) ? kAutoModeNames[modeIndex] : "";

        const lemlib::Pose pose = drivetrain_.getPose();
        const std::uint32_t now = pros::millis();

        bool showBannerNow = false;
        std::string line2Copy;
        std::string line3Copy;
        {
            std::lock_guard<pros::Mutex> lock(stateMutex_);
            if (bannerActive_) {
                if (static_cast<std::int32_t>(now - bannerExpiryMs_) >= 0) {
                    bannerActive_ = false;
                } else {
                    showBannerNow = true;
                    line2Copy = bannerLine2_;
                    line3Copy = bannerLine3_;
                }
            }
            if (!showBannerNow) {
                if (statusHasExpiry_ && static_cast<std::int32_t>(now - statusExpiryMs_) >= 0) {
                    statusText_.clear();
                    statusHasExpiry_ = false;
                }
                line3Copy = statusText_.empty() ? "BtnC: Auto 30s" : statusText_;
            }
        }

        pros::lcd::print(0, "Alliance: %s ", allianceColorName(alliance));
        pros::lcd::print(1, "Autonomo: %s ", autoName);
        if (showBannerNow) {
            pros::lcd::print(2, "%s", line2Copy.c_str());
        } else {
            pros::lcd::print(2, "Elevator: %.1f (L%d)", elevator_.getPosition(), elevator_.getTargetLevel());
        }
        pros::lcd::print(3, "%s", line3Copy.c_str());
        pros::lcd::print(4, "X: %.2f", pose.x);
        pros::lcd::print(5, "Y: %.2f", pose.y);
        pros::lcd::print(6, "Theta: %.2f", pose.theta);
        pros::lcd::print(7, "Goal: %d", drivetrain_.calculateNearGoal());

        pros::delay(Constants::Controls::DISPLAY_DT_MS);
    }
}
