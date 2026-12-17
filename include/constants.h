#ifndef _CONSTANTS_H_
#define _CONSTANTS_H_

#include <cstdint>
#include "lemlib/api.hpp"

// ============================================================================
//  Constantes de Rocky. Todo número que se ajusta en pruebas vive aquí.
//  Unidades: pulgadas y grados (campo), grados del motor (elevador), ms (tiempo).
// ============================================================================

// ----------------------------------------------------------------------------
//  Alianza
// ----------------------------------------------------------------------------
enum AllianceColor { RED, BLUE };

// Alianza actual; se elige tocando ROJO / AZUL en la pantalla del brain.
extern AllianceColor currentAlliance;

// true cuando alguien ya tocó la alianza en la pantalla. Mientras sea false,
// el brain y el control muestran un aviso para no jugar con el color equivocado.
extern bool allianceConfirmed;

// ----------------------------------------------------------------------------
//  Campo
// ----------------------------------------------------------------------------
// Pose inicial del robot (x, y en pulgadas; heading en grados).
extern const lemlib::Pose INITIAL_POSE;

// Metas del campo. Índice: 0 = centro, 1..4 = metas laterales.
constexpr int GOAL_COUNT = 5;
extern const lemlib::Pose GOAL_POSES[GOAL_COUNT];

// Para cambiar de "meta más cercana", otra meta tiene que estar al menos
// esta distancia más cerca que la actual. Evita que el elevador salte
// arriba y abajo cuando el robot pasa justo entre dos metas.
constexpr double GOAL_SWITCH_MARGIN_IN = 6.0;

// ----------------------------------------------------------------------------
//  Elevador (posiciones en grados del motor, desde donde estaba al encender)
// ----------------------------------------------------------------------------
constexpr int ELEVATOR_MAX_LEVEL = 6;
constexpr int ELEVATOR_RPM = 200;

// --- Alturas del juego (Override 2026-27, manual oficial) -------------------
// Tipos de goal. Cada meta de GOAL_POSES usa uno:
//   0 = centro (tall), 1 = neutral (short), 2 = alianza.
constexpr int GOAL_TYPE[GOAL_COUNT] = {0, 1, 2, 2, 1};
// Alturas de las goals: tall 8.77", short 5.77", alianza 3.25". Pin y cup miden ~6.5".

// --- Calibración del elevador -------------------------------------------------
// Todas las alturas se miden DEL PISO A LA MITAD DE LA PINZA (~mitad del pin).
// En el nivel 0 la pinza queda a la mitad de un pin parado en el piso.
constexpr double CLAW_LOWEST_IN = 3.25;
constexpr double ELEVATOR_LEVEL0_POSITION = 15;  // grados; un poco arriba del tope
// Grados del motor por pulgada de subida (100° = 0.71"; 1 vuelta = 2.55").
// Medido en el robot (2026-12-17) en la goal de alianza: nivel 0 = 3.25",
// nivel 1 = 10.25", nivel 2 = 15.75", nivel 3 = 23" (con 143.1 °/in).
// Ajuste por mínimos cuadrados desde el nivel 0 = 141.1 °/in.
constexpr double ELEVATOR_DEG_PER_IN = 141.1;

// Límites de seguridad: ninguna orden del teleop pasa de aquí.
constexpr double ELEVATOR_MIN_POSITION = 0;
constexpr double ELEVATOR_MAX_POSITION = 5950;  // ~45.3" de pinza; probado en el robot

// Altura de la pinza (pulgadas, piso a mitad de la pinza) por nivel y goal.
// AJUSTAR AQUÍ celda por celda según lo que se vea en el robot.
// Cálculo inicial: altura de la goal + 3.2" de margen + 6.5" por pieza ya
// apilada + 3.25" (media pieza). Nivel 1 = goal vacía, nivel 2 = 1 pieza, etc.
// Al soltar (R2) baja ELEVATOR_RELEASE_DROP_IN, así que la base de la pieza
// queda ~1.1" arriba de la pila antes de abrirse.
//                                                   tall   short  alianza
constexpr double ELEVATOR_LEVEL_HEIGHT_IN[ELEVATOR_MAX_LEVEL + 1][3] = {
    { 3.25,  3.25,  3.25},  // nivel 0: abajo (recoger)
    {15.22, 12.22,  9.70},  // nivel 1
    {21.72, 18.72, 16.20},  // nivel 2
    {28.22, 25.22, 22.70},  // nivel 3
    {34.72, 31.72, 29.20},  // nivel 4
    {41.22, 38.22, 35.70},  // nivel 5
    {45.30, 44.72, 42.20},  // nivel 6 (tall topa en el máximo del elevador)
};

// Convierte altura de pinza (pulgadas) a posición del elevador (grados).
constexpr double elevatorPositionForHeight(double clawHeightIn) {
    return ELEVATOR_LEVEL0_POSITION + (clawHeightIn - CLAW_LOWEST_IN) * ELEVATOR_DEG_PER_IN;
}

// Posición del elevador (grados) para el nivel y tipo de goal.
constexpr double elevatorTarget(int level, int goalType) {
    return elevatorPositionForHeight(ELEVATOR_LEVEL_HEIGHT_IN[level][goalType]);
}

// Cuánto baja el elevador al presionar R2 para soltar la pieza (≈300°).
constexpr double ELEVATOR_RELEASE_DROP_IN = 2.13;
constexpr double ELEVATOR_RELEASE_DROP = ELEVATOR_RELEASE_DROP_IN * ELEVATOR_DEG_PER_IN;

// Tolerancia para considerar que el elevador ya llegó a su altura (autónomo).
constexpr double ELEVATOR_TOLERANCE = 50;
// ----------------------------------------------------------------------------
//  Teleoperado
// ----------------------------------------------------------------------------
constexpr int TELEOP_START_LEVEL = 1;          // nivel al iniciar el teleop
constexpr int LEVEL_AFTER_INTAKE = 1;          // nivel después de recoger (L2)
constexpr std::uint32_t INTAKE_SETTLE_MS = 250; // espera tras soltar L2 antes de subir
constexpr int STICK_LEVEL_THRESHOLD = 120;     // qué tanto mover el stick para cambiar nivel
constexpr int LOOP_DELAY_MS = 20;

// Curva de manejo de los sticks (LemLib ExpoDriveCurve).
//   deadband: zona muerta del stick (0-127)
//   min output: potencia mínima al salir de la zona muerta
//   curve: 1 = lineal; más alto = más fino en movimientos pequeños
constexpr float DRIVE_DEADBAND = 3;
constexpr float DRIVE_MIN_OUTPUT = 10;
constexpr float DRIVE_CURVE = 1.019;

// Colores de temperatura en pantallas (°C). Los motores V5 bajan su
// potencia a partir de ~55 °C.
constexpr double MOTOR_TEMP_WARNING_C = 45;  // amarillo
constexpr double MOTOR_TEMP_HOT_C = 55;      // rojo + aviso en el control

// ----------------------------------------------------------------------------
//  Toggle + sensor de color
// ----------------------------------------------------------------------------
constexpr int TOGGLE_RPM = 100;
constexpr int COLOR_LED_PWM = 100;

// Cada cuánto mide el sensor de color (ms). De fábrica son 100 ms; más bajo
// = detecta antes y el toggle se pasa menos. Mínimo 3 ms.
constexpr double COLOR_INTEGRATION_MS = 20;

// Proximidad mínima (0 = nada, 255 = pegado) para confiar en el color. Así no
// se detiene por el color del fondo cuando no hay pieza enfrente.
// AJUSTAR: con L1 presionado, la barra inferior del brain muestra la
// proximidad; poner un valor un poco menor al que da la pieza en su lugar.
constexpr int COLOR_MIN_PROXIMITY = 100;

// Rangos de hue (0-360) del sensor óptico.
constexpr double RED_HUE_MIN = 345;   // el rojo da la vuelta: > 345 o < 15
constexpr double RED_HUE_MAX = 15;
constexpr double BLUE_HUE_MIN = 180;
constexpr double BLUE_HUE_MAX = 300;

#endif // _CONSTANTS_H_
