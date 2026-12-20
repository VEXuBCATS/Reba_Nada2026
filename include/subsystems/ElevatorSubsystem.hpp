#pragma once

#include "command/Subsystem.hpp"
#include "subsystems/DrivetrainSubsystem.hpp"

// Elevador de Rocky. Guarda el nivel que eligió el piloto y el tipo de goal
// (forzado con las flechas o el de la meta más cercana), y convierte
// nivel + tipo de goal en grados del motor con la tabla de constants.h.
class ElevatorSubsystem : public cmd::Subsystem {
public:
    explicit ElevatorSubsystem(DrivetrainSubsystem& drivetrain);

    // Freno hold, toma la posición actual como cero y va al nivel 0.
    // El elevador debe estar abajo al encender.
    void initialize();

    // ---- Nivel elegido por el piloto (lo que muestran las pantallas) -------
    int getSelectedLevel() const { return selectedLevel_; }
    // Se limita a 0..ELEVATOR_MAX_LEVEL. Devuelve false si no cambió (tope).
    bool setSelectedLevel(int level);

    // ---- Tipo de goal ------------------------------------------------------
    // GOAL_TALL, GOAL_SHORT, GOAL_ALLIANCE o GOAL_TYPE_AUTO (meta más
    // cercana). Devuelve true si cambió.
    bool setGoalTypeOverride(int goalType);
    int getGoalTypeOverride() const { return goalTypeOverride_; }
    // El tipo forzado o, en automático, el de la meta más cercana.
    int getActiveGoalType();

    // ---- Movimiento --------------------------------------------------------
    // Nivel con el tipo de goal activo.
    void moveToLevel(int level);
    // Nivel para un tipo de goal específico (autónomo). Devuelve el objetivo
    // en grados.
    double moveToLevel(int level, int goalType);
    // Baja (o sube) relativo a la posición actual, sin salir de los límites.
    void moveBy(double deltaDegrees);

    double getPosition() const;

private:
    void moveToPosition(double position);

    DrivetrainSubsystem& drivetrain_;
    int selectedLevel_ = 0;
    int goalTypeOverride_;
};
