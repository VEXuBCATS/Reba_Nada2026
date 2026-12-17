#include "screen.h"

#include <algorithm>

#include "autos.h"
#include "constants.h"
#include "robotConfigs.h"
#include "subsystems.h"

namespace {
constexpr int SCREEN_REFRESH_MS = 50;

void changeAlliance() {
    currentAlliance = (currentAlliance == RED) ? BLUE : RED;
}

void changeAuto() {
    autoMode = static_cast<AutoMode>((static_cast<int>(autoMode) + 1) % AUTO_MODE_COUNT);
}

// "!" junto a la temperatura si el motor ya está caliente.
const char* tempWarning(double celsius) {
    return (celsius >= MOTOR_TEMP_WARNING_C) ? " !CALIENTE" : "";
}

void screenLoop() {
    while (true) {
        const lemlib::Pose pose = chassis.getPose();
        const double elevatorTemp = maxTemperature(elevator);
        const double driveTemp = std::max(maxTemperature(leftMotors), maxTemperature(rightMotors));

        pros::lcd::print(0, "Alianza: %s", (currentAlliance == RED) ? "RED" : "BLUE");
        pros::lcd::print(1, "Auto: %s", AUTO_MODE_NAMES[static_cast<int>(autoMode)]);
        pros::lcd::print(2, "Elevador: %.0f  %.0fC%s", elevator.get_position(), elevatorTemp,
                         tempWarning(elevatorTemp));
        pros::lcd::print(3, "Meta: %d  Chasis: %.0fC%s", getNearestGoal(), driveTemp,
                         tempWarning(driveTemp));
        pros::lcd::print(4, "X: %.2f", pose.x);
        pros::lcd::print(5, "Y: %.2f", pose.y);
        pros::lcd::print(6, "Theta: %.2f", pose.theta);

        pros::delay(SCREEN_REFRESH_MS);
    }
}
}  // namespace

void initScreen() {
    pros::lcd::initialize();
    pros::lcd::register_btn0_cb(changeAlliance);
    pros::lcd::register_btn2_cb(changeAuto);

    static pros::Task screenTask(screenLoop, "screen");
}
