#include "screen.h"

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

void screenLoop() {
    while (true) {
        const lemlib::Pose pose = chassis.getPose();

        pros::lcd::print(0, "Alianza: %s", (currentAlliance == RED) ? "RED" : "BLUE");
        pros::lcd::print(1, "Auto: %s", AUTO_MODE_NAMES[static_cast<int>(autoMode)]);
        pros::lcd::print(2, "Elevador: %.0f", elevator.get_position());
        pros::lcd::print(3, "Meta: %d", getNearestGoal());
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
