#pragma once

#include "command/Command.hpp"
#include "command/Trigger.hpp"
#include "subsystems/DrivetrainSubsystem.hpp"
#include "subsystems/ElevatorSubsystem.hpp"
#include "subsystems/PneumaticSubsystems.hpp"
#include "subsystems/ToggleSubsystem.hpp"
#include "subsystems/LedSubsystem.hpp"

// ============================================================================
//  RobotContainer: dueño de los subsistemas. Aquí se conectan los botones
//  del control con los comandos (configureBindings) y se eligen los comandos
//  por defecto de cada subsistema.
// ============================================================================
class RobotContainer {
public:
    RobotContainer();

    RobotContainer(const RobotContainer&) = delete;
    RobotContainer& operator=(const RobotContainer&) = delete;

    // Calibra, prepara los mecanismos y registra comandos y botones.
    void initialize();

    // Cambios de modo (los llama main.cpp).
    void onAutonomousInit();
    void onTeleopInit();
    void onDisabled();

    // Comando del autónomo seleccionado (nullptr si no se debe correr).
    cmd::CommandPtr getAutonomousCommand();

    DrivetrainSubsystem& drivetrain() { return drivetrain_; }
    ElevatorSubsystem& elevator() { return elevator_; }
    ClawSubsystem& claw() { return claw_; }
    WristSubsystem& wrist() { return wrist_; }
    ToggleSubsystem& toggle() { return toggle_; }
    LedSubsystem& led() { return led_; }

private:
    void configureDefaultCommands();
    void configureBindings();
    void stopEverything();

    cmd::CommandController controller_;

    DrivetrainSubsystem drivetrain_;
    ElevatorSubsystem elevator_;
    ClawSubsystem claw_;
    WristSubsystem wrist_;
    ToggleSubsystem toggle_;
    LedSubsystem led_;
};

// El robot (una sola instancia). Se crea la primera vez que se llama; la
// primera llamada debe ser al principio de initialize(), antes de arrancar
// las tareas de las pantallas.
RobotContainer& robot();
