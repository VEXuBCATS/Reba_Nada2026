#pragma once

#include "command/Subsystem.hpp"

// Toggle + sensor de color. El comando FindAllianceColorCommand lo usa para
// girar hasta que la pieza muestre el color de la alianza.
class ToggleSubsystem : public cmd::Subsystem {
public:
    // Color que detecta actualmente el sensor óptico.
    enum class DetectedColor { NONE, RED, BLUE, YELLOW };

    // Motor con freno hold (se frena en seco) y sensor con medición rápida.
    void initialize();

    // Empieza a buscar: prende el LED y reinicia el "ya encontró el color".
    void startSearch();
    // Gira (o se detiene si ya encontró el color). Llamar en cada ciclo.
    // Devuelve true en el ciclo en que encuentra el color.
    bool updateSearch();
    // Apaga el LED, detiene el motor y reinicia la búsqueda.
    void stop();

    // true si hay una pieza cerca del sensor (proximidad >= COLOR_MIN_PROXIMITY).
    bool isPieceInFront() const;
    // true si hay una pieza enfrente y es del color de nuestra alianza.
    bool isAllianceColorDetected() const;
    // Color detectado si hay una pieza enfrente (NONE si no hay pieza o no coincide).
    DetectedColor getDetectedColor() const;

    // Para las pantallas: buscando (L1 presionado) / ya encontró el color.
    bool isActive() const { return active_; }
    bool isColorFound() const { return colorFound_; }

private:
    bool active_ = false;
    bool colorFound_ = false;
};
