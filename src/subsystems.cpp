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

namespace {
int goalTypeOverride = GOAL_TYPE_AUTO;
}  // namespace

bool setGoalTypeOverride(int goalType) {
    if (goalType < GOAL_TYPE_AUTO || goalType >= GOAL_TYPE_COUNT) return false;
    const bool changed = goalType != goalTypeOverride;
    goalTypeOverride = goalType;
    return changed;
}

int getGoalTypeOverride() {
    return goalTypeOverride;
}

int getActiveGoalType() {
    const int nearest = updateNearestGoal();  // se calcula siempre, para las pantallas
    return (goalTypeOverride != GOAL_TYPE_AUTO) ? goalTypeOverride : GOAL_TYPE[nearest];
}

double moveElevatorTo(int level, int goalType) {
    level = std::clamp(level, 0, ELEVATOR_MAX_LEVEL);
    goalType = std::clamp(goalType, 0, GOAL_TYPE_COUNT - 1);
    const double target = std::clamp(elevatorTarget(level, goalType),
                                     ELEVATOR_MIN_POSITION, ELEVATOR_MAX_POSITION);
    elevator.move_absolute(target, ELEVATOR_RPM);
    return target;
}

void setElevatorLevel(int level) {
    moveElevatorTo(level, getActiveGoalType());
}

namespace {
int selectedLevel = 0;
}  // namespace

int getSelectedLevel() {
    return selectedLevel;
}

bool setSelectedLevel(int level) {
    const int clamped = std::clamp(level, 0, ELEVATOR_MAX_LEVEL);
    const bool changed = clamped != selectedLevel;
    selectedLevel = clamped;
    return changed;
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

namespace {
bool toggleActive = false;  // L1 presionado
bool colorFound = false;    // ya encontró el color en esta presión de L1
}  // namespace

void initToggle() {
    toggle.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);  // se frena en seco, sin inercia
    colorSensor.set_integration_time(COLOR_INTEGRATION_MS);
    colorSensor.set_led_pwm(0);
}

bool isPieceInFront() {
    return colorSensor.get_proximity() >= COLOR_MIN_PROXIMITY;
}

bool isAllianceColorDetected() {
    if (!isPieceInFront()) return false;
    const double hue = colorSensor.get_hue();
    return (currentAlliance == RED) ? isRed(hue) : isBlue(hue);
}

void runToggle(bool enabled) {
    if (!enabled) {
        // Al soltar L1 se reinicia, para buscar de nuevo en la siguiente presión.
        toggleActive = false;
        colorFound = false;
        colorSensor.set_led_pwm(0);
        toggle.move_velocity(0);
        return;
    }

    toggleActive = true;
    colorSensor.set_led_pwm(COLOR_LED_PWM);

    // Una vez que encuentra el color se queda detenido (aunque la pieza se
    // mueva un poco) hasta soltar L1.
    if (!colorFound && isAllianceColorDetected()) {
        colorFound = true;
    }
    toggle.move_velocity(colorFound ? 0 : TOGGLE_RPM);
}

bool isToggleActive() {
    return toggleActive;
}

bool isToggleStopped() {
    return colorFound;
}
