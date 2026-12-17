#include "subsystems.h"

#include <algorithm>
#include <cmath>
#include <vector>

#include "constants.h"
#include "robotConfigs.h"

// ============================================================================
//  Metas
// ============================================================================

namespace {
int nearestGoal = -1;    // meta más cercana actual (con histéresis)
int selectedGoal = 0;    // meta elegida para goToGoal()

double distanceToGoal(const lemlib::Pose& pose, int goal) {
    return std::hypot(pose.x - GOAL_POSES[goal].x, pose.y - GOAL_POSES[goal].y);
}
}  // namespace

int updateNearestGoal() {
    const lemlib::Pose pose = chassis.getPose();

    int closest = 0;
    double closestDistance = distanceToGoal(pose, 0);
    for (int goal = 1; goal < GOAL_COUNT; goal++) {
        const double distance = distanceToGoal(pose, goal);
        if (distance < closestDistance) {
            closest = goal;
            closestDistance = distance;
        }
    }

    // Solo cambia de meta si la nueva está claramente más cerca.
    if (nearestGoal < 0 ||
        distanceToGoal(pose, nearestGoal) - closestDistance > GOAL_SWITCH_MARGIN_IN) {
        nearestGoal = closest;
    }
    return nearestGoal;
}

int getNearestGoal() {
    return nearestGoal;
}

void goToGoal() {
    selectedGoal = std::clamp(selectedGoal, 0, GOAL_COUNT - 1);
    chassis.moveToPoint(GOAL_POSES[selectedGoal].x, GOAL_POSES[selectedGoal].y, 50,
                        {.maxSpeed = 50});
}

void setSelection(bool reset, bool increment) {
    if (reset) {
        selectedGoal = updateNearestGoal();
    } else if (increment) {
        selectedGoal++;
    } else {
        selectedGoal--;
    }
}

// ============================================================================
//  Elevador
// ============================================================================

void setElevatorLevel(int level) {
    level = std::clamp(level, 0, ELEVATOR_MAX_LEVEL);
    const int column = GOAL_HEIGHT_COLUMN[updateNearestGoal()];
    const double target = std::clamp(ELEVATOR_LEVELS[level][column],
                                     ELEVATOR_MIN_POSITION, ELEVATOR_MAX_POSITION);
    elevator.move_absolute(target, ELEVATOR_RPM);
}

bool homeElevator() {
    elevator.set_current_limit_all(HOMING_CURRENT_LIMIT_MA);
    elevator.move_velocity(-HOMING_RPM);
    pros::delay(HOMING_SPINUP_MS);

    const std::uint32_t start = pros::millis();
    std::uint32_t stallStart = 0;
    bool foundBottom = false;

    while (pros::millis() - start < HOMING_TIMEOUT_MS) {
        if (std::fabs(elevator.get_actual_velocity()) < HOMING_STALL_RPM) {
            if (stallStart == 0) {
                stallStart = pros::millis();
            } else if (pros::millis() - stallStart >= HOMING_STALL_MS) {
                foundBottom = true;
                break;
            }
        } else {
            stallStart = 0;
        }
        pros::delay(10);
    }

    elevator.move_velocity(0);
    elevator.tare_position_all();
    elevator.set_current_limit_all(NORMAL_CURRENT_LIMIT_MA);
    return foundBottom;
}

void waitForElevator(double target, std::uint32_t timeoutMs) {
    const std::uint32_t start = pros::millis();
    while (std::fabs(elevator.get_position() - target) > ELEVATOR_TOLERANCE &&
           pros::millis() - start < timeoutMs) {
        pros::delay(10);
    }
}

double maxTemperature(const pros::MotorGroup& motors) {
    const std::vector<double> temperatures = motors.get_temperature_all();
    return temperatures.empty() ? 0 : *std::max_element(temperatures.begin(), temperatures.end());
}

// ============================================================================
//  Toggle + sensor de color
// ============================================================================

namespace {
bool isRed(double hue) {
    return hue > RED_HUE_MIN || hue < RED_HUE_MAX;
}

bool isBlue(double hue) {
    return hue > BLUE_HUE_MIN && hue < BLUE_HUE_MAX;
}
}  // namespace

bool isAllianceColorDetected() {
    const double hue = colorSensor.get_hue();
    return (currentAlliance == RED) ? isRed(hue) : isBlue(hue);
}

void runToggle(bool enabled) {
    colorSensor.set_led_pwm(enabled ? COLOR_LED_PWM : 0);
    const bool shouldSpin = enabled && !isAllianceColorDetected();
    toggle.move_velocity(shouldSpin ? TOGGLE_RPM : 0);
}
