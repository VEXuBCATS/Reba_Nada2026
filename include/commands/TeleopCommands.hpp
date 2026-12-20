#pragma once

#include <cstdint>

#include "command/Command.hpp"
#include "subsystems/ElevatorSubsystem.hpp"
#include "subsystems/PneumaticSubsystems.hpp"
#include "subsystems/ToggleSubsystem.hpp"

// Recoger (L2 mantenido): muñeca normal, garra abierta, elevador al nivel 0.
// El nivel elegido se conserva (para la pila), pero nunca queda en 0.
class IntakeCommand : public cmd::Command {
public:
    IntakeCommand(ElevatorSubsystem& elevator, ClawSubsystem& claw, WristSubsystem& wrist);

    void initialize() override;
    void execute() override;

private:
    ElevatorSubsystem& elevator_;
    ClawSubsystem& claw_;
    WristSubsystem& wrist_;
};

// Soltar (R2 mantenido): abre la garra y baja el elevador ELEVATOR_RELEASE_DROP
// para dejar la pieza. Subir el nivel al soltar R2 lo hace el binding.
class ReleaseCommand : public cmd::Command {
public:
    ReleaseCommand(ElevatorSubsystem& elevator, ClawSubsystem& claw);

    void initialize() override;
    void execute() override;

private:
    ElevatorSubsystem& elevator_;
    ClawSubsystem& claw_;
};

// Toggle (L1 mantenido): gira hasta encontrar el color de la alianza, vibra
// ".." y se queda detenido hasta soltar L1.
class FindAllianceColorCommand : public cmd::Command {
public:
    explicit FindAllianceColorCommand(ToggleSubsystem& toggle);

    void initialize() override;
    void execute() override;
    void end(bool interrupted) override;

private:
    ToggleSubsystem& toggle_;
};

// Avisos de tiempo del periodo de manejo: vibra "- -" cuando quedan 30 s y
// "- - -" cuando quedan 15 s. No usa ningún subsistema.
class MatchTimerCommand : public cmd::Command {
public:
    void initialize() override;
    void execute() override;
    bool isFinished() override;

private:
    std::uint32_t startMs_ = 0;
    bool warned1_ = false;
    bool warned2_ = false;
};
