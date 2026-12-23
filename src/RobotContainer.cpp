#include "RobotContainer.hpp"

#include <memory>

#include "autos.h"
#include "command/CommandScheduler.hpp"
#include "command/Commands.hpp"
#include "commands/TeleopCommands.hpp"
#include "constants.h"
#include "controllerScreen.h"

RobotContainer& robot() {
    static RobotContainer instance;
    return instance;
}

RobotContainer::RobotContainer()
    : controller_(pros::E_CONTROLLER_MASTER),
      elevator_(drivetrain_),
      led_(elevator_, toggle_) {}

void RobotContainer::initialize() {
    auto& scheduler = cmd::CommandScheduler::getInstance();
    scheduler.registerSubsystem(&drivetrain_);
    scheduler.registerSubsystem(&elevator_);
    scheduler.registerSubsystem(&claw_);
    scheduler.registerSubsystem(&wrist_);
    scheduler.registerSubsystem(&toggle_);
    scheduler.registerSubsystem(&led_);

    drivetrain_.calibrate();
    elevator_.initialize();
    toggle_.initialize();

    configureDefaultCommands();
    configureBindings();
    stopEverything();
}

// ----------------------------------------------------------------------------
//  Comandos por defecto: corren cuando ningún otro comando usa el subsistema.
// ----------------------------------------------------------------------------
void RobotContainer::configureDefaultCommands() {
    // Chasis: arcade (stick izquierdo Y avanza, stick derecho X gira).
    drivetrain_.setDefaultCommand(cmd::run(
        [this] { drivetrain_.arcade(controller_.getLeftY(), controller_.getRightX()); },
        {&drivetrain_}));

    // Elevador: se mantiene en el nivel elegido, a la altura del tipo de goal.
    elevator_.setDefaultCommand(
        cmd::run([this] { elevator_.moveToLevel(elevator_.getSelectedLevel()); }, {&elevator_}));

    // Garra: cerrada si nadie la está usando.
    claw_.setDefaultCommand(cmd::run([this] { claw_.retract(); }, {&claw_}));

    led_.setDefaultCommand(
    cmd::run([this] { led_.setMode(LedSubsystem::Mode::ALLIANCE); }, {&led_}));
}

// ----------------------------------------------------------------------------
//  Botones del control. Lista completa en README.md.
// ----------------------------------------------------------------------------
void RobotContainer::configureBindings() {
    // L1 (mantener): toggle hasta encontrar el color de la alianza.
    controller_.l1().whileTrue(std::make_shared<FindAllianceColorCommand>(toggle_))
    .whileTrue(cmd::run([this] { led_.setMode(LedSubsystem::Mode::TOGGLE_SEARCH); }, {&led_}));

    // R1: gira la garra 180° (alterna).
    controller_.r1().onTrue(cmd::instant([this] { wrist_.toggle(); }, {&wrist_}));

    // Stick derecho Y: sube / baja un nivel por toque.
    auto changeLevel = [this](int step) {
        elevator_.setSelectedLevel(elevator_.getSelectedLevel() + step);
    };
    controller_.axisGreaterThan(pros::E_CONTROLLER_ANALOG_RIGHT_Y, STICK_LEVEL_THRESHOLD)
        .onTrue(cmd::instant([changeLevel] { changeLevel(1); }));
    controller_.axisLessThan(pros::E_CONTROLLER_ANALOG_RIGHT_Y, -STICK_LEVEL_THRESHOLD)
        .onTrue(cmd::instant([changeLevel] { changeLevel(-1); }));

    // Flechas: forzar el tipo de goal (izquierda = automático).
    auto bindGoalType = [this](const cmd::Trigger& button, int goalType) {
        button.onTrue(cmd::instant([this, goalType] {
            elevator_.setGoalTypeOverride(goalType);
        }));
    };
    bindGoalType(controller_.up(), GOAL_TALL);
    bindGoalType(controller_.right(), GOAL_SHORT);
    bindGoalType(controller_.down(), GOAL_ALLIANCE);
    bindGoalType(controller_.left(), GOAL_TYPE_AUTO);

    // L2 (mantener): recoger. Al soltar, el elevador espera INTAKE_SETTLE_MS
    // abajo (con la garra ya cerrada) antes de subir al nivel elegido.
    // Si R2 sigue presionado, no espera: R2 ya controla el elevador.
    auto settleAfterIntake = cmd::wait(INTAKE_SETTLE_MS, {&elevator_});
    controller_.l2()
        .whileTrue(std::make_shared<IntakeCommand>(elevator_, claw_, wrist_))
        .whileTrue(cmd::run([this] { led_.setMode(LedSubsystem::Mode::INTAKE); }, {&led_}))
        .onFalse(cmd::instant([this, settleAfterIntake] {
            if (!controller_.isPressed(pros::E_CONTROLLER_DIGITAL_R2)) {
                cmd::CommandScheduler::getInstance().schedule(settleAfterIntake);
            }
        }));

    // R2 (mantener): soltar la pieza. Al soltar R2 la pila creció una pieza,
    // así que el nivel sube uno.
    controller_.r2()
        .whileTrue(std::make_shared<ReleaseCommand>(elevator_, claw_))
        .whileTrue(cmd::run([this] { led_.setMode(LedSubsystem::Mode::RELEASE); }, {&led_}))
        .onFalse(cmd::instant([this] {
            if (ADVANCE_LEVEL_AFTER_RELEASE && elevator_.getSelectedLevel() != 0) {
                elevator_.setSelectedLevel(elevator_.getSelectedLevel() + 1);
            }
        }));
}

// ----------------------------------------------------------------------------
//  Cambios de modo
// ----------------------------------------------------------------------------
void RobotContainer::stopEverything() {
    auto& scheduler = cmd::CommandScheduler::getInstance();
    scheduler.cancelAll();
    scheduler.setTriggersEnabled(false);
    scheduler.setDefaultCommandsEnabled(false);
    drivetrain_.cancelAllMotions();
    toggle_.stop();
    led_.setMode(LedSubsystem::Mode::ALLIANCE);
}

void RobotContainer::onAutonomousInit() {
    // En el autónomo solo corre el comando del autónomo: sin botones ni
    // comandos por defecto (el elevador se queda donde lo deje el autónomo).
    stopEverything();
}

void RobotContainer::onTeleopInit() {
    stopEverything();
    elevator_.setSelectedLevel(TELEOP_START_LEVEL);

    auto& scheduler = cmd::CommandScheduler::getInstance();
    scheduler.setDefaultCommandsEnabled(true);
    scheduler.setTriggersEnabled(true);
    scheduler.schedule(std::make_shared<MatchTimerCommand>());
}

void RobotContainer::onDisabled() {
    stopEverything();
}

cmd::CommandPtr RobotContainer::getAutonomousCommand() {
    return buildSelectedAuto(*this);
}
