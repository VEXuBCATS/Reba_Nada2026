#pragma once

#include "command/Subsystem.hpp"
#include "lemlib/api.hpp"

// Chasis de Rocky (LemLib) y la meta más cercana según la odometría.
// El hardware y el PID están en robotConfigs.cpp.
class DrivetrainSubsystem : public cmd::Subsystem {
public:
    // Recalcula la meta más cercana en cada ciclo del scheduler.
    void periodic() override;

    // Calibra el IMU (bloquea ~3 s) y pone la pose inicial.
    void calibrate();

    void arcade(int throttle, int turn);
    void setPose(float x, float y, float theta);
    lemlib::Pose getPose() const;
    void cancelAllMotions();

    // Acceso directo a LemLib para los comandos de movimiento.
    lemlib::Chassis& chassis();

    // Recalcula la meta más cercana (con margen para no cambiar de meta a
    // cada rato) y devuelve su índice (0-4).
    int updateNearestGoal();

    // Última meta calculada, sin recalcular (-1 si todavía no se calcula).
    int getNearestGoal() const { return nearestGoal_; }

private:
    int nearestGoal_ = -1;
};
