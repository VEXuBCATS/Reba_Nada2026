#include "display/BrainDisplay.hpp"

#include <utility>

#include "pros/llemu.hpp"

BrainDisplay* BrainDisplay::activeInstance_ = nullptr;

BrainDisplay::BrainDisplay(const DrivetrainSubsystem& drivetrain,
                           const ElevatorSubsystem& elevator,
                           std::function<void()> onToggleAlliance,
                           std::function<void()> onCycleAuto,
                           std::function<AllianceColor()> allianceSupplier,
                           std::function<AutoMode()> autoSupplier)
    : drivetrain_(drivetrain),
      elevator_(elevator),
      onToggleAlliance_(std::move(onToggleAlliance)),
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

void BrainDisplay::onLeftButton() {
    if (activeInstance_ != nullptr && activeInstance_->onToggleAlliance_) {
        activeInstance_->onToggleAlliance_();
    }
}

void BrainDisplay::onCenterButton() {
    if (activeInstance_ == nullptr) {
        return;
    }
    activeInstance_->centerPressed_ = !activeInstance_->centerPressed_;
    if (activeInstance_->centerPressed_) {
        pros::lcd::set_text(3, "I was pressed!");
    } else {
        pros::lcd::clear_line(3);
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

        pros::lcd::print(0, "Alliance: %s ", allianceColorName(alliance));
        pros::lcd::print(1, "Autonomo: %s ", autoName);
        pros::lcd::print(2, "Elevator: %f", elevator_.getPosition());
        pros::lcd::print(4, "X: %f", pose.x);
        pros::lcd::print(5, "Y: %f", pose.y);
        pros::lcd::print(6, "Theta: %f", pose.theta);
        pros::lcd::print(7, "Goal: %d", drivetrain_.calculateNearGoal());

        pros::delay(Constants::Controls::DISPLAY_DT_MS);
    }
}
