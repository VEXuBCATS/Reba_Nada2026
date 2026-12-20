#include "autos.h"

#include <cmath>
#include <cstdio>

#include "RobotContainer.hpp"
#include "command/Commands.hpp"
#include "commands/AutoCommands.hpp"
#include "constants.h"
#include "robotConfigs.h"
#include "screen.h"

using namespace auton;

AutoMode autoMode = AutoMode::auto1;

// Rutas de pure pursuit (archivos en static/, "." se vuelve "_").
// Declarar solo las que se usan: una ruta declarada sin usar da warning.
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

cmd::CommandPtr buildSelectedAuto(RobotContainer& robot) {
    if (inCompetition() && isSelectedAutoTest()) {
        return nullptr;  // nunca correr una prueba en un match
    }
#define X(name, isTest)  \
    case AutoMode::name: \
        return name(robot);
    switch (autoMode) { AUTO_MODES }
#undef X
    return nullptr;
}

// ----------------------------------------------------------------------------
//  auto1: sigue rutaPrueba2 y regresa a la posición inicial.
// ----------------------------------------------------------------------------
cmd::CommandPtr auto1(RobotContainer& robot) {
    DrivetrainSubsystem& drive = robot.drivetrain();
    const lemlib::Pose start = INITIAL_POSE;

    return cmd::sequence({
        setPose(drive, start.x, start.y, start.theta),
        followPath(drive, rutaPrueba2_txt, 6500),
        moveTo(drive, start.x, start.y, 2000),
        turnTo(drive, 0, 1000),
        moveTo(drive, start.x, start.y, 2000, {.forwards = false}),
    });
}

// ----------------------------------------------------------------------------
//  auto2: path1, sube el elevador, deja en el centro, path2 y regresa.
// ----------------------------------------------------------------------------
cmd::CommandPtr auto2(RobotContainer& robot) {
    // Alturas de la tabla ELEVATOR_LEVEL_HEIGHT_IN (constants.h).
    // PENDIENTE probar en la meta central: antes iba a 5000° fijo; el nivel 5
    // de tall (5373°) es el más cercano por arriba, para no chocar con la meta.
    constexpr int SCORE_LEVEL = 5;

    DrivetrainSubsystem& drive = robot.drivetrain();
    ElevatorSubsystem& elevator = robot.elevator();
    const lemlib::Pose start = INITIAL_POSE;

    return cmd::sequence({
        setPose(drive, start.x, start.y, start.theta),
        followPath(drive, path1_txt, 4000),
        turnTo(drive, 180, 750),

        // Sube el elevador y se acerca a la meta central.
        elevatorTo(elevator, SCORE_LEVEL, GOAL_TALL, 1500),
        moveTo(drive, 0, 0, 1000, {.maxSpeed = 80}),

        // Se aleja mientras baja el elevador.
        cmd::parallel({
            moveTo(drive, 0, 24, 1000, {.forwards = false, .maxSpeed = 80}),
            elevatorTo(elevator, 0, GOAL_TALL, 1500),
        }),

        turnTo(drive, 135, 750),
        followPath(drive, path2_txt, 4000),

        // Regresa a la posición inicial.
        turnTo(drive, 0, 750),
        moveTo(drive, start.x, start.y, 3000, {.forwards = false, .maxSpeed = 80}),
    });
}

// ----------------------------------------------------------------------------
//  autoTest: recorrido de prueba desde (0, 0).
// ----------------------------------------------------------------------------
cmd::CommandPtr autoTest(RobotContainer& robot) {
    DrivetrainSubsystem& drive = robot.drivetrain();
    ElevatorSubsystem& elevator = robot.elevator();
    const lemlib::MoveToPointParams forward{.maxSpeed = 80};
    const lemlib::MoveToPointParams backward{.forwards = false, .maxSpeed = 80};
    const lemlib::TurnToHeadingParams turn{.maxSpeed = 80};

    return cmd::sequence({
        setPose(drive, 0, 0, 0),

        // Antes 2300° fijo; el nivel 2 de short (2198°) es el más parecido.
        cmd::parallel({
            moveTo(drive, 0, 32, 1250, forward),
            elevatorTo(elevator, 2, GOAL_SHORT, 2000),
        }),
        cmd::parallel({
            moveTo(drive, 0, 15, 1250, backward),
            elevatorTo(elevator, 0, GOAL_SHORT, 1000),
        }),

        turnTo(drive, 40, 750, turn),
        moveTo(drive, 11.5, 22.5, 1250, forward),
        swingTo(drive, 0, lemlib::DriveSide::LEFT, 750, {.maxSpeed = 80}),
        moveTo(drive, 11.5, 56.5, 1250, forward),
        turnTo(drive, -90, 750, turn),
        moveTo(drive, -19, 56.5, 1250, forward),
        turnTo(drive, -180, 750, turn),
        moveTo(drive, -19, 25, 1250, forward),
        moveTo(drive, 0, 0, 1250, forward),
        turnTo(drive, 0, 750, turn),
        moveTo(drive, 0, 0, 1250, backward),
    });
}

// ----------------------------------------------------------------------------
//  autoOffset: gira 5 vueltas en su lugar y calcula a qué distancia del
//  centro de giro están los tracking wheels. El resultado sale en la barra
//  inferior de la pantalla del brain.
// ----------------------------------------------------------------------------
cmd::CommandPtr autoOffset(RobotContainer& robot) {
    constexpr double TURN_DEGREES = 1800;  // 5 vueltas

    DrivetrainSubsystem& drive = robot.drivetrain();
    return cmd::sequence({
        cmd::instant(
            [&drive] {
                horizontalEncoder.reset_position();
                verticalEncoder.reset_position();
                drive.setPose(0, 0, 0);
            },
            {&drive}),
        turnTo(drive, TURN_DEGREES, 4000, {.maxSpeed = 80}),
        cmd::instant([] {
            // Rotation::get_position() regresa centigrados.
            const double horizontalDegrees = horizontalEncoder.get_position() / 100.0;
            const double verticalDegrees = verticalEncoder.get_position() / 100.0;

            const double inchesPerRev = lemlib::Omniwheel::NEW_2 * M_PI;
            const double radiansTurned = TURN_DEGREES * M_PI / 180.0;

            const double horizontalOffset =
                (horizontalDegrees / 360.0) * inchesPerRev / radiansTurned;
            const double verticalOffset = (verticalDegrees / 360.0) * inchesPerRev / radiansTurned;

            char message[64];
            std::snprintf(message, sizeof(message), "Offset H: %.2f  V: %.2f", horizontalOffset,
                          verticalOffset);
            showScreenMessage(message);
        }),
    });
}
