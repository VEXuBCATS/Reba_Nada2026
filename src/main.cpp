#include "main.h"

#include "RobotContainer.hpp"
#include "autos.h"
#include "command/CommandScheduler.hpp"
#include "constants.h"
#include "controllerScreen.h"
#include "screen.h"

// ============================================================================
//  Rocky - programa de competencia (estructura Command-Based).
//
//  Aquí solo están los modos del robot. Los botones del control están en
//  RobotContainer::configureBindings() (src/RobotContainer.cpp), los
//  mecanismos en src/subsystems/ y lo que hacen los botones en src/commands/.
//  Lista completa de controles: README.md
// ============================================================================

namespace {
void warnIfAllianceUnconfirmed() {
    if (!allianceConfirmed) {
        rumbleController("- - -");
    }
}
}  // namespace

// Se ejecuta al encender el programa.
void initialize() {
    robot();             // crea los subsistemas antes de arrancar las pantallas
    showSplashScreen();  // logo de BCATS + "Calibrando... no mover"
    initControllerScreen();
    ensureCompetitionAuto();

    // Calibra el chasis y toma como cero la posición del elevador al
    // encender: bajarlo completamente antes de encender el robot.
    robot().initialize();
    initScreen();  // tablero
}

void disabled() {
    robot().onDisabled();
}

// Antes del match, conectado al control de campo.
void competition_initialize() {
    ensureCompetitionAuto();
    warnIfAllianceUnconfirmed();
}

void autonomous() {
    robot().onAutonomousInit();

    auto& scheduler = cmd::CommandScheduler::getInstance();
    const cmd::CommandPtr autoCommand = robot().getAutonomousCommand();
    if (autoCommand == nullptr) return;

    scheduler.schedule(autoCommand);
    while (scheduler.isScheduled(autoCommand)) {
        scheduler.run();
        pros::delay(LOOP_DELAY_MS);
    }
}

void opcontrol() {
    robot().onTeleopInit();
    warnIfAllianceUnconfirmed();

    auto& scheduler = cmd::CommandScheduler::getInstance();
    while (true) {
        scheduler.run();
        pros::delay(LOOP_DELAY_MS);
    }
}
