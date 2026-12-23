#include "subsystems/ToggleSubsystem.hpp"

#include "constants.h"
#include "robotConfigs.h"

namespace {
bool isRed(double hue) {
    return hue > RED_HUE_MIN || hue < RED_HUE_MAX;
}

bool isBlue(double hue) {
    return hue > BLUE_HUE_MIN && hue < BLUE_HUE_MAX;
}

bool isYellow(double hue) {
    return hue >= YELLOW_HUE_MIN && hue <= YELLOW_HUE_MAX;
}
}  // namespace

void ToggleSubsystem::initialize() {
    toggle.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    colorSensor.set_integration_time(COLOR_INTEGRATION_MS);
    colorSensor.set_led_pwm(0);
}

void ToggleSubsystem::startSearch() {
    active_ = true;
    colorFound_ = false;
    colorSensor.set_led_pwm(COLOR_LED_PWM);
}

bool ToggleSubsystem::updateSearch() {
    // Una vez que encuentra el color se queda detenido (aunque la pieza se
    // mueva un poco) hasta que se llame stop().
    bool foundNow = false;
    if (!colorFound_ && isAllianceColorDetected()) {
        colorFound_ = true;
        foundNow = true;
    }
    toggle.move_velocity(colorFound_ ? 0 : TOGGLE_RPM);
    return foundNow;
}

void ToggleSubsystem::stop() {
    active_ = false;
    colorFound_ = false;
    colorSensor.set_led_pwm(0);
    toggle.move_velocity(0);
}

bool ToggleSubsystem::isPieceInFront() const {
    return colorSensor.get_proximity() >= COLOR_MIN_PROXIMITY;
}

bool ToggleSubsystem::isAllianceColorDetected() const {
    const DetectedColor detected = getDetectedColor();
    return (currentAlliance == RED) ? (detected == DetectedColor::RED)
                                    : (detected == DetectedColor::BLUE);
}

ToggleSubsystem::DetectedColor ToggleSubsystem::getDetectedColor() const {
    if (!isPieceInFront()) return DetectedColor::NONE;
    const double hue = colorSensor.get_hue();
    if (isRed(hue)) return DetectedColor::RED;
    if (isBlue(hue)) return DetectedColor::BLUE;
    if (isYellow(hue)) return DetectedColor::YELLOW;
    return DetectedColor::NONE;
}
