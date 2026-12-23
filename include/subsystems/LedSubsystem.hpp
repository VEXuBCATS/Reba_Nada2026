#pragma once

#include <cstddef>
#include <cstdint>

#include "command/Subsystem.hpp"

class ElevatorSubsystem;
class ToggleSubsystem;

// Controla la tira LED de 60 LEDs dividida en 3 zonas:
//   - Derecha (vertical):   barra de progreso del nivel del elevador (1..6)
//   - Centro (horizontal):  animación de la acción actual (L1, L2, R2 o idle)
//   - Izquierda (vertical): barra de progreso del nivel del elevador (1..6)
class LedSubsystem : public cmd::Subsystem {
public:
    enum class Mode {
        OFF,
        ALLIANCE,       // idle: centro con pulso suave de la alianza
        INTAKE,         // L2: animación recogiendo (hacia el centro)
        RELEASE,        // R2: animación colocando (desde el centro hacia afuera)
        TOGGLE_SEARCH   // L1: color que detecta el sensor (rojo, azul, amarillo)
    };

    LedSubsystem(const ElevatorSubsystem& elevator, const ToggleSubsystem& toggle);

    void setMode(Mode mode);
    void periodic() override;

private:
    void renderSideBars();
    void renderBar(std::size_t start, std::size_t count, bool reversed,
                   int level, std::uint32_t color);
    void renderCenter(std::uint32_t nowMs);
    void renderCenterSolid(std::uint32_t color);
    void renderCenterPulse(std::uint8_t r, std::uint8_t g, std::uint8_t b, std::uint32_t nowMs);
    void renderCenterIntake(std::uint32_t nowMs);
    void renderCenterRelease(std::uint32_t nowMs);
    void renderCenterScanner(std::uint32_t color, std::uint32_t nowMs);
    void renderCenterToggleColor(std::uint32_t nowMs);

    std::uint32_t allianceColor() const;

    const ElevatorSubsystem& elevator_;
    const ToggleSubsystem& toggle_;
    Mode mode_ = Mode::ALLIANCE;
    std::uint32_t lastUpdateMs_ = 0;
};