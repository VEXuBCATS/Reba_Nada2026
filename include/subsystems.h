#ifndef _SUBSYSTEMS_H_
#define _SUBSYSTEMS_H_

// Lógica de los mecanismos de Rocky (elevador, toggle, metas).

#include <cstdint>

#include "api.h"

// ----------------------------------------------------------------------------
//  Metas
// ----------------------------------------------------------------------------
// Recalcula la meta más cercana (con margen para no cambiar de meta a cada
// rato) y devuelve su índice (0-4).
int updateNearestGoal();

// Última meta calculada, sin recalcular (-1 si todavía no se calcula).
int getNearestGoal();

// Mueve el chasis a la meta seleccionada con setSelection().
void goToGoal();

// reset = true: selecciona la meta más cercana.
// reset = false: avanza (increment = true) o retrocede a la siguiente meta.
void setSelection(bool reset, bool increment);

// ----------------------------------------------------------------------------
//  Elevador
// ----------------------------------------------------------------------------
// Mueve el elevador al nivel indicado (0 a ELEVATOR_MAX_LEVEL), a la altura
// que corresponde a la meta más cercana.
void setElevatorLevel(int level);

// Baja el elevador despacio hasta el tope inferior y pone ahí el cero de los
// dos motores. Devuelve false si no detectó el tope (usa la posición actual
// como cero, como antes). Bloquea hasta ~3 s; se llama en initialize().
bool homeElevator();

// Espera a que el elevador llegue a target (± ELEVATOR_TOLERANCE) o a que
// pase timeoutMs. Para el autónomo, en vez de delays fijos.
void waitForElevator(double target, std::uint32_t timeoutMs);

// Temperatura más alta (°C) entre los motores de un grupo.
double maxTemperature(const pros::MotorGroup& motors);

// ----------------------------------------------------------------------------
//  Toggle + sensor de color
// ----------------------------------------------------------------------------
// true si el sensor ve el color de nuestra alianza.
bool isAllianceColorDetected();

// enabled = true: prende el LED y gira el toggle hasta detectar nuestro color.
// enabled = false: apaga el LED y detiene el toggle.
void runToggle(bool enabled);

#endif // _SUBSYSTEMS_H_
