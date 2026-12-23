#ifndef _CONSTANTS_H_
#define _CONSTANTS_H_

#include <cstddef>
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
// Tipos de goal (columna de la tabla de alturas).
constexpr int GOAL_TALL = 0;      // centro
constexpr int GOAL_SHORT = 1;     // neutral
constexpr int GOAL_ALLIANCE = 2;  // alianza
constexpr int GOAL_TYPE_COUNT = 3;
constexpr int GOAL_TYPE_AUTO = -1;  // sin forzar: usa la meta más cercana
// Nombre corto de cada tipo para las pantallas.
constexpr const char* GOAL_TYPE_NAMES[GOAL_TYPE_COUNT] = {"TALL", "SHORT", "ALIA"};
// Tipo de cada meta de GOAL_POSES.
constexpr int GOAL_TYPE[GOAL_COUNT] = {GOAL_TALL, GOAL_SHORT, GOAL_ALLIANCE, GOAL_ALLIANCE,
                                       GOAL_SHORT};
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
//  Autónomo
// ----------------------------------------------------------------------------
// Lookahead del pure pursuit (pulgadas). Más grande = curvas más suaves pero
// menos exactas; más chico = sigue la ruta más pegado pero puede oscilar.
constexpr float PATH_LOOKAHEAD_IN = 18;

// ----------------------------------------------------------------------------
//  Teleoperado
// ----------------------------------------------------------------------------
// Nivel al iniciar el teleop. En 0 para no salirse de la medida de inicio
// (24" de alto): el nivel 1 sube la pinza a ~15" y el robot pasa de 24".
constexpr int TELEOP_START_LEVEL = 0;
constexpr int LEVEL_AFTER_INTAKE = 1;          // nivel mínimo después de recoger (L2)
// Al terminar de soltar (soltar R2) el nivel elegido sube uno, porque la pila
// creció una pieza. false = el nivel se queda igual.
constexpr bool ADVANCE_LEVEL_AFTER_RELEASE = true;

// Avisos de tiempo (vibración) durante el periodo de manejo.
// AJUSTAR DRIVER_PERIOD_MS a la duración del manual del juego.
constexpr std::uint32_t DRIVER_PERIOD_MS = 75000;  // VEX U: 1:15
constexpr std::uint32_t TIME_WARNING_1_MS = 30000; // quedan 30 s → "- -"
constexpr std::uint32_t TIME_WARNING_2_MS = 15000; // quedan 15 s → "- - -"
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
constexpr double YELLOW_HUE_MIN = 35;
constexpr double YELLOW_HUE_MAX = 85;
constexpr double BLUE_HUE_MIN = 180;
constexpr double BLUE_HUE_MAX = 300;

// ----------------------------------------------------------------------------
//  Tira LED RGB direccionable (60 LEDs, índices 0..59)
// ----------------------------------------------------------------------------
constexpr char LED_ADI_PORT = 'C';
constexpr std::uint32_t LED_COUNT = 60;

// Segmentos de la tira (los índices son 0-based: LED #N del robot = N - 1).
//   Derecha (vertical):  LEDs  1..17 → índices  0..16 (17 LEDs)
//   Centro (horizontal): LEDs 18..44 → índices 17..43 (27 LEDs)
//   Izquierda (vertical): LEDs 45..60 → índices 44..59 (16 LEDs)
constexpr std::size_t LED_RIGHT_START = 0;
constexpr std::size_t LED_RIGHT_COUNT = 17;
constexpr std::size_t LED_CENTER_START = 17;
constexpr std::size_t LED_CENTER_COUNT = 27;
constexpr std::size_t LED_LEFT_START = 44;
constexpr std::size_t LED_LEFT_COUNT = 16;

// Dirección de llenado de las barras verticales (true = se llena hacia el índice menor).
// En un montaje en "U" (sube por la derecha, cruza el centro, baja por la izquierda):
//   derecha: false (0 abajo → 16 arriba)
//   izquierda: true (59 abajo → 44 arriba)
constexpr bool LED_RIGHT_REVERSED = false;
constexpr bool LED_LEFT_REVERSED = true;

#endif // _CONSTANTS_H_
