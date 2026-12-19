#include "subsystems/ToggleSubsystem.hpp"

ToggleSubsystem::ToggleSubsystem()
    : motor_(Constants::Ports::TOGGLE_MOTOR, pros::v5::MotorGears::red),
      sensor_(Constants::Ports::OPTICAL_SENSOR) {}

void ToggleSubsystem::setVelocity(int rpm) {
    motor_.move_velocity(rpm);
}

void ToggleSubsystem::stop() {
    motor_.move_velocity(0);
}

void ToggleSubsystem::setLedPwm(int pwm) {
    sensor_.set_led_pwm(pwm);
}

double ToggleSubsystem::getHue() const {
    return sensor_.get_hue();
}

bool ToggleSubsystem::isRed() const {
    const double hue = getHue();
    return hue > Constants::Toggle::RED_HUE_HIGH || hue < Constants::Toggle::RED_HUE_LOW;
}

bool ToggleSubsystem::isBlue() const {
    const double hue = getHue();
    return hue > Constants::Toggle::BLUE_HUE_MIN && hue < Constants::Toggle::BLUE_HUE_MAX;
}

bool ToggleSubsystem::isYellow() const {
    const double hue = getHue();
    return hue > Constants::Toggle::YELLOW_HUE_MIN && hue < Constants::Toggle::YELLOW_HUE_MAX;
}

bool ToggleSubsystem::matchesAlliance(AllianceColor alliance) const {
    if (alliance == AllianceColor::RED) {
        return isRed();
    }
    if (alliance == AllianceColor::BLUE) {
        return isBlue();
    }
    return isRed() || isBlue();
}
