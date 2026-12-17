#include "autos.h"

#include <cmath>

#include "constants.h"
#include "robotConfigs.h"
#include "screen.h"

AutoMode autoMode = AutoMode::auto1;

// Rutas de pure pursuit (archivos en static/, "." se vuelve "_").
ASSET(rutaPrueba1_txt);
ASSET(rutaPrueba2_txt);
ASSET(path1_txt);
ASSET(path2_txt);

void runSelectedAuto() {
#define X(name)          \
    case AutoMode::name: \
        name();          \
        break;
    switch (autoMode) { AUTO_MODES }
#undef X
}

// ----------------------------------------------------------------------------
//  auto1: sigue rutaPrueba2 y regresa a la posición inicial.
// ----------------------------------------------------------------------------
void auto1() {
    chassis.setPose(INITIAL_POSE.x, INITIAL_POSE.y, INITIAL_POSE.theta);
    chassis.follow(rutaPrueba2_txt, 18, 6500);
    chassis.moveToPoint(INITIAL_POSE.x, INITIAL_POSE.y, 2000);
    chassis.turnToHeading(0, 1000);
    chassis.moveToPoint(INITIAL_POSE.x, INITIAL_POSE.y, 2000, {.forwards = false});
}

// ----------------------------------------------------------------------------
//  auto2: path1, sube el elevador, deja en el centro, path2 y regresa.
// ----------------------------------------------------------------------------
void auto2() {
    chassis.setPose(INITIAL_POSE.x, INITIAL_POSE.y, INITIAL_POSE.theta);
    chassis.follow(path1_txt, 18, 4000);
    chassis.turnToHeading(180, 750);

    // NOTA: 5000 / 500 son de antes de recalibrar los niveles del elevador.
    elevator.move_absolute(5000, ELEVATOR_RPM);
    pros::delay(1500);
    chassis.moveToPoint(0, 0, 1000, {.maxSpeed = 80}, false);

    chassis.moveToPoint(0, 24, 1000, {.forwards = false, .maxSpeed = 80}, true);
    elevator.move_absolute(500, ELEVATOR_RPM);
    pros::delay(1500);

    chassis.turnToHeading(135, 750);
    chassis.follow(path2_txt, 18, 4000);

    chassis.turnToHeading(0, 750);
    chassis.moveToPoint(INITIAL_POSE.x, INITIAL_POSE.y, 3000,
                        {.forwards = false, .maxSpeed = 80}, false);
}

// ----------------------------------------------------------------------------
//  autoTest: recorrido de prueba desde (0, 0).
// ----------------------------------------------------------------------------
void autoTest() {
    chassis.setPose(0, 0, 0);

    chassis.moveToPoint(0, 32, 1250, {.maxSpeed = 80}, true);
    elevator.move_absolute(2300, ELEVATOR_RPM);
    pros::delay(2000);

    chassis.moveToPoint(0, 15, 1250, {.forwards = false, .maxSpeed = 80}, true);
    elevator.move_absolute(200, ELEVATOR_RPM);
    pros::delay(1000);

    chassis.turnToHeading(40, 750, {.maxSpeed = 80});
    chassis.moveToPoint(11.5, 22.5, 1250, {.maxSpeed = 80}, false);
    chassis.swingToHeading(0, lemlib::DriveSide::LEFT, 750, {.maxSpeed = 80});
    chassis.moveToPoint(11.5, 56.5, 1250, {.maxSpeed = 80}, false);
    chassis.turnToHeading(-90, 750, {.maxSpeed = 80});
    chassis.moveToPoint(-19, 56.5, 1250, {.maxSpeed = 80}, false);
    chassis.turnToHeading(-180, 750, {.maxSpeed = 80});
    chassis.moveToPoint(-19, 25, 1250, {.maxSpeed = 80}, false);
    chassis.moveToPoint(0, 0, 1250, {.maxSpeed = 80}, false);
    chassis.turnToHeading(0, 750, {.maxSpeed = 80});
    chassis.moveToPoint(0, 0, 1250, {.forwards = false, .maxSpeed = 80}, false);
}

// ----------------------------------------------------------------------------
//  autoOffset: gira 5 vueltas en su lugar y calcula a qué distancia del
//  centro de giro están los tracking wheels. El resultado sale en la última
//  línea de la pantalla.
// ----------------------------------------------------------------------------
void autoOffset() {
    constexpr double TURN_DEGREES = 1800;  // 5 vueltas

    horizontalEncoder.reset_position();
    verticalEncoder.reset_position();
    chassis.setPose(0, 0, 0);
    chassis.turnToHeading(TURN_DEGREES, 4000, {.maxSpeed = 80}, false);

    // Rotation::get_position() regresa centigrados.
    const double horizontalDegrees = horizontalEncoder.get_position() / 100.0;
    const double verticalDegrees = verticalEncoder.get_position() / 100.0;

    const double inchesPerRev = lemlib::Omniwheel::NEW_2 * M_PI;
    const double radiansTurned = TURN_DEGREES * M_PI / 180.0;

    const double horizontalOffset = (horizontalDegrees / 360.0) * inchesPerRev / radiansTurned;
    const double verticalOffset = (verticalDegrees / 360.0) * inchesPerRev / radiansTurned;

    pros::lcd::print(SCREEN_FREE_LINE, "Offset H: %.2f  V: %.2f", horizontalOffset,
                     verticalOffset);
}
