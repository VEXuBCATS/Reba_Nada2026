#include "autos.h"

#include <cmath>
#include <cstdio>

#include "constants.h"
#include "robotConfigs.h"
#include "screen.h"
#include "subsystems.h"

AutoMode autoMode = AutoMode::auto1;

// Rutas de pure pursuit (archivos en static/, "." se vuelve "_").
ASSET(rutaPrueba1_txt);
ASSET(rutaPrueba2_txt);
ASSET(path1_txt);
ASSET(path2_txt);

namespace {
int autoIndex() {
    return static_cast<int>(autoMode);
}

bool inCompetition() {
    return pros::competition::is_connected();
}
}  // namespace

const char* selectedAutoName() {
    return AUTO_MODE_NAMES[autoIndex()];
}

bool isSelectedAutoTest() {
    return AUTO_MODE_IS_TEST[autoIndex()];
}

void selectNextAuto() {
    int next = autoIndex();
    for (int tries = 0; tries < AUTO_MODE_COUNT; tries++) {
        next = (next + 1) % AUTO_MODE_COUNT;
        if (!inCompetition() || !AUTO_MODE_IS_TEST[next]) {
            break;
        }
    }
    autoMode = static_cast<AutoMode>(next);
}

void ensureCompetitionAuto() {
    if (inCompetition() && isSelectedAutoTest()) {
        selectNextAuto();
    }
}

void runSelectedAuto() {
    if (inCompetition() && isSelectedAutoTest()) {
        return;  // nunca correr una prueba en un match
    }
#define X(name, isTest)  \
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
    // PENDIENTE: estas alturas son de antes de recalibrar los niveles.
    // Ajustar cuando se pruebe en la meta central.
    constexpr double SCORE_HEIGHT = 5000;  // entre nivel 4 (4600) y 5 (5600) del centro
    constexpr double LOWER_HEIGHT = 500;

    chassis.setPose(INITIAL_POSE.x, INITIAL_POSE.y, INITIAL_POSE.theta);
    chassis.follow(path1_txt, 18, 4000);
    chassis.turnToHeading(180, 750);

    elevator.move_absolute(SCORE_HEIGHT, ELEVATOR_RPM);
    waitForElevator(SCORE_HEIGHT, 1500);
    chassis.moveToPoint(0, 0, 1000, {.maxSpeed = 80}, false);

    chassis.moveToPoint(0, 24, 1000, {.forwards = false, .maxSpeed = 80}, true);
    elevator.move_absolute(LOWER_HEIGHT, ELEVATOR_RPM);
    waitForElevator(LOWER_HEIGHT, 1500);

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
    waitForElevator(2300, 2000);

    chassis.moveToPoint(0, 15, 1250, {.forwards = false, .maxSpeed = 80}, true);
    elevator.move_absolute(200, ELEVATOR_RPM);
    waitForElevator(200, 1000);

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
//  centro de giro están los tracking wheels. El resultado sale en la barra
//  inferior de la pantalla del brain.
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

    char message[64];
    snprintf(message, sizeof(message), "Offset H: %.2f  V: %.2f", horizontalOffset,
             verticalOffset);
    showScreenMessage(message);
}
