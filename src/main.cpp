#include "main.h"

#include "autos.h"
#include "constants.h"
#include "controllerScreen.h"
#include "robotConfigs.h"
#include "screen.h"
#include "subsystems.h"

// ============================================================================
//  Rocky - programa de competencia
//
//  Controles (teleoperado):
//    Stick izquierdo Y   avanzar / retroceder
//    Stick derecho X     girar
//    Stick derecho Y     subir / bajar un nivel del elevador (un toque = un nivel)
//    L1 (mantener)       gira el toggle hasta detectar el color de la alianza;
//                        se queda detenido (y vibra "..") hasta soltar L1
//    L2 (mantener)       recoger: elevador abajo, garra abierta, muñeca normal
//    R1                  gira la garra 180° (alterna)
//    R2 (mantener)       soltar: abre la garra y baja el elevador un poco
// ============================================================================

// Pantallas (brain y control):
//   Brain: tocar ROJO / AZUL para elegir y confirmar la alianza; tocar la
//          tarjeta del autónomo para cambiarlo.
//   Control: nivel del elevador, alianza/autónomo y batería/temperatura.
//   Vibración: corta al cambiar de nivel, larga si ya está en el tope,
//              y "- - -" si nadie confirmó la alianza.

namespace {
void warnIfAllianceUnconfirmed() {
    if (!allianceConfirmed) {
        rumbleController("- - -");
    }
}
}  // namespace

// Se ejecuta al encender el programa.
void initialize() {
    showSplashScreen();  // Rocky + "Calibrando... no mover"
    initControllerScreen();
    ensureCompetitionAuto();

    chassis.calibrate();
    chassis.setPose(INITIAL_POSE.x, INITIAL_POSE.y, INITIAL_POSE.theta);
    initScreen();  // tablero

    // El elevador toma como cero la posición en la que esté al encender:
    // bajarlo completamente antes de encender el robot.
    elevator.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
    elevator.tare_position_all();
    setElevatorLevel(0);

    initToggle();
}

void disabled() {}

// Antes del match, conectado al control de campo.
void competition_initialize() {
    ensureCompetitionAuto();
    warnIfAllianceUnconfirmed();
}

void autonomous() {
    runSelectedAuto();
}

void opcontrol() {
    setSelectedLevel(TELEOP_START_LEVEL);
    warnIfAllianceUnconfirmed();
    bool stickHeld = false;      // para contar un solo nivel por toque del stick
    bool intaking = false;       // L2 estaba presionado en el ciclo anterior
    std::uint32_t intakeReleaseTime = 0;

    while (true) {
        // ---- Chasis -------------------------------------------------------
        chassis.arcade(master.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y),
                       master.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X));

        // ---- Toggle -------------------------------------------------------
        const bool wasStopped = isToggleStopped();
        runToggle(master.get_digital(pros::E_CONTROLLER_DIGITAL_L1));
        if (!wasStopped && isToggleStopped()) {
            rumbleController("..");  // encontró el color de la alianza
        }

        // ---- Muñeca (giro de 180°) ----------------------------------------
        if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_R1)) {
            wrist.toggle();
        }

        // ---- Nivel del elevador (stick derecho) ---------------------------
        const int stickY = master.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_Y);
        if (stickY >= STICK_LEVEL_THRESHOLD || stickY <= -STICK_LEVEL_THRESHOLD) {
            if (!stickHeld) {
                const int step = (stickY > 0) ? 1 : -1;
                const bool changed = setSelectedLevel(getSelectedLevel() + step);
                rumbleController(changed ? "." : "-");  // larga = ya está en el tope
                stickHeld = true;
            }
        } else {
            stickHeld = false;
        }

        // ---- Recoger (L2) y soltar (R2) -----------------------------------
        const bool intakeHeld = master.get_digital(pros::E_CONTROLLER_DIGITAL_L2);
        const bool releaseHeld = master.get_digital(pros::E_CONTROLLER_DIGITAL_R2);

        if (intakeHeld) {
            wrist.retract();
            setElevatorLevel(0);
            claw.extend();
            intaking = true;
            setSelectedLevel(LEVEL_AFTER_INTAKE);
        } else if (!releaseHeld) {
            claw.retract();
            if (intaking) {
                intakeReleaseTime = pros::millis();
            }
            intaking = false;
        }

        // Mantiene el elevador en el nivel elegido, excepto mientras se
        // recoge, se suelta, o justo después de recoger.
        const bool settled = pros::millis() - intakeReleaseTime >= INTAKE_SETTLE_MS;
        if (!intakeHeld && !releaseHeld && settled) {
            setElevatorLevel(getSelectedLevel());
        }

        if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_R2)) {
            claw.extend();
            if (getSelectedLevel() != 0) {
                elevator.move_relative(-ELEVATOR_RELEASE_DROP, ELEVATOR_RPM);
            }
        }

        pros::delay(LOOP_DELAY_MS);
    }
}
