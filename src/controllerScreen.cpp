#include "controllerScreen.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <mutex>

#include "RobotContainer.hpp"
#include "autos.h"
#include "constants.h"
#include "robotConfigs.h"

namespace {

constexpr int LINE_COUNT = 3;
constexpr int LINE_WIDTH = 15;
constexpr int CONTROLLER_MESSAGE_MS = 60;  // el control acepta ~1 mensaje cada 50 ms

pros::Mutex rumbleMutex;
char pendingRumble[16] = "";

char shownLines[LINE_COUNT][LINE_WIDTH + 1];

void buildLine(int line, char* out) {
    char text[32];

    if (line == 0) {
        // "NIVEL 3 TALL*": el * indica que el piloto forzó el tipo de goal.
        const ElevatorSubsystem& elevatorSubsystem = robot().elevator();
        const int level = elevatorSubsystem.getSelectedLevel();
        const int forced = elevatorSubsystem.getGoalTypeOverride();
        const int goal = robot().drivetrain().getNearestGoal();
        if (forced != GOAL_TYPE_AUTO) {
            std::snprintf(text, sizeof(text), "NIVEL %d %s*", level, GOAL_TYPE_NAMES[forced]);
        } else if (goal >= 0) {
            std::snprintf(text, sizeof(text), "NIVEL %d %s", level,
                          GOAL_TYPE_NAMES[GOAL_TYPE[goal]]);
        } else {
            std::snprintf(text, sizeof(text), "NIVEL %d", level);
        }
    } else if (line == 1) {
        if (!allianceConfirmed) {
            std::snprintf(text, sizeof(text), "!! ALIANZA ??");
        } else {
            std::snprintf(text, sizeof(text), "%s %s", (currentAlliance == RED) ? "ROJO" : "AZUL",
                          selectedAutoName());
        }
    } else {
        const double elevatorTemp = maxTemperature(elevator);
        const double driveTemp = std::max(maxTemperature(leftMotors), maxTemperature(rightMotors));
        if (elevatorTemp >= MOTOR_TEMP_HOT_C) {
            std::snprintf(text, sizeof(text), "ELEV CALIENTE!");
        } else if (driveTemp >= MOTOR_TEMP_HOT_C) {
            std::snprintf(text, sizeof(text), "CHASIS CALIENTE");
        } else {
            std::snprintf(text, sizeof(text), "BAT %d%%  %.0fC",
                          static_cast<int>(pros::battery::get_capacity()),
                          std::max(elevatorTemp, driveTemp));
        }
    }

    // Rellena con espacios para borrar lo que había antes.
    std::snprintf(out, LINE_WIDTH + 1, "%-15.15s", text);
}

bool takePendingRumble(char* out) {
    std::lock_guard<pros::Mutex> lock(rumbleMutex);
    if (pendingRumble[0] == '\0') return false;
    std::strcpy(out, pendingRumble);
    pendingRumble[0] = '\0';
    return true;
}

void controllerLoop() {
    master.clear();
    pros::delay(CONTROLLER_MESSAGE_MS);

    int nextLine = 0;
    while (true) {
        char rumble[16];
        if (takePendingRumble(rumble)) {
            master.rumble(rumble);
            pros::delay(CONTROLLER_MESSAGE_MS);
            continue;
        }

        // Busca la siguiente línea que cambió y manda solo esa.
        for (int tries = 0; tries < LINE_COUNT; tries++) {
            const int line = nextLine;
            nextLine = (nextLine + 1) % LINE_COUNT;

            char text[LINE_WIDTH + 1];
            buildLine(line, text);
            if (std::strcmp(text, shownLines[line]) != 0) {
                master.print(line, 0, "%s", text);
                std::strcpy(shownLines[line], text);
                break;
            }
        }
        pros::delay(CONTROLLER_MESSAGE_MS);
    }
}

}  // namespace

void initControllerScreen() {
    static pros::Task controllerTask(controllerLoop, "controller screen");
}

void rumbleController(const char* pattern) {
    std::lock_guard<pros::Mutex> lock(rumbleMutex);
    std::snprintf(pendingRumble, sizeof(pendingRumble), "%s", pattern);
}
