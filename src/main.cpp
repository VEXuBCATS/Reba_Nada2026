#include "main.h"

#include <cstdint>
#include <cstdio>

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
    if (autoCommand == nullptr) {
        std::printf("[auto] %s no corre en competencia (es de prueba)\n", selectedAutoName());
        return;
    }

    const std::uint32_t start = pros::millis();
    std::printf("[auto] %s: inicio\n", selectedAutoName());
    scheduler.schedule(autoCommand);
    while (scheduler.isScheduled(autoCommand)) {
        scheduler.run();
        pros::delay(LOOP_DELAY_MS);
    }
    // Se ve con `pros terminal`: sirve para saber cuánto margen queda.
    std::printf("[auto] %s: terminó en %lu ms\n", selectedAutoName(),
                static_cast<unsigned long>(pros::millis() - start));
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
