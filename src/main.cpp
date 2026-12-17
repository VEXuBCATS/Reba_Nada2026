#include "main.h"

#include <algorithm>

#include "autos.h"
#include "constants.h"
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
//    L1 (mantener)       gira el toggle hasta detectar el color de la alianza
//    L2 (mantener)       recoger: elevador abajo, garra abierta, muñeca normal
//    R1                  gira la garra 180° (alterna)
//    R2 (mantener)       soltar: abre la garra y baja el elevador un poco
// ============================================================================

// Se ejecuta al encender el programa.
void initialize() {
    initScreen();

    chassis.calibrate();
    chassis.setPose(INITIAL_POSE.x, INITIAL_POSE.y, INITIAL_POSE.theta);

    // El elevador busca su tope inferior y pone ahí el cero, para que las
    // alturas sean correctas aunque se encienda con el elevador un poco arriba.
    elevator.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
    if (!homeElevator()) {
        pros::lcd::print(SCREEN_FREE_LINE, "! Homing elevador fallo");
        master.rumble("---");
    }
    setElevatorLevel(0);
}

void disabled() {}

void competition_initialize() {}

void autonomous() {
    runSelectedAuto();
}

void opcontrol() {
    int level = TELEOP_START_LEVEL;
    bool stickHeld = false;      // para contar un solo nivel por toque del stick
    bool intaking = false;       // L2 estaba presionado en el ciclo anterior
    std::uint32_t intakeReleaseTime = 0;

    while (true) {
        // ---- Chasis -------------------------------------------------------
        chassis.arcade(master.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y),
                       master.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X));

        // ---- Toggle -------------------------------------------------------
        runToggle(master.get_digital(pros::E_CONTROLLER_DIGITAL_L1));

        // ---- Muñeca (giro de 180°) ----------------------------------------
        if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_R1)) {
            wrist.toggle();
        }

        // ---- Nivel del elevador (stick derecho) ---------------------------
        const int stickY = master.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_Y);
        if (stickY >= STICK_LEVEL_THRESHOLD || stickY <= -STICK_LEVEL_THRESHOLD) {
            if (!stickHeld) {
                const int step = (stickY > 0) ? 1 : -1;
                level = std::clamp(level + step, 0, ELEVATOR_MAX_LEVEL);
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
            level = LEVEL_AFTER_INTAKE;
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
            setElevatorLevel(level);
        }

        if (master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_R2)) {
            claw.extend();
            if (level != 0) {
                elevator.move_relative(-ELEVATOR_RELEASE_DROP, ELEVATOR_RPM);
            }
        }

        pros::delay(LOOP_DELAY_MS);
    }
}
