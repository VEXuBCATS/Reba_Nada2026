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

// Alianza actual; se cambia con el botón izquierdo de la pantalla del brain.
extern AllianceColor currentAlliance;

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

// Las metas tienen distintas alturas. Cada meta usa una columna de la tabla:
//   columna 0 = centro (meta 0), 1 = metas 1 y 4, 2 = metas 2 y 3.
constexpr int GOAL_HEIGHT_COLUMN[GOAL_COUNT] = {0, 1, 2, 2, 1};

// Altura de cada nivel por columna.  { centro, metas 1/4, metas 2/3 }
constexpr double ELEVATOR_LEVELS[ELEVATOR_MAX_LEVEL + 1][3] = {
    {  15,   15,   15},  // nivel 0: abajo (recoger)
    {1750, 1300,  950},  // nivel 1
    {2600, 2200, 1750},  // nivel 2
    {3600, 3200, 2820},  // nivel 3
    {4600, 4050, 3800},  // nivel 4
    {5600, 4900, 4780},  // nivel 5
    {5950, 5250, 5130},  // nivel 6: nivel 5 + 350
};

// Límites de seguridad: ninguna orden del teleop pasa de aquí.
constexpr double ELEVATOR_MIN_POSITION = 0;
constexpr double ELEVATOR_MAX_POSITION = 5950;

// Cuánto baja el elevador al presionar R2 para soltar la pieza.
constexpr double ELEVATOR_RELEASE_DROP = 300;

// Tolerancia para considerar que el elevador ya llegó a su altura (autónomo).
constexpr double ELEVATOR_TOLERANCE = 50;

// Homing: al encender, el elevador baja despacio hasta topar y ahí pone su cero.
constexpr int HOMING_RPM = 50;                    // velocidad de bajada
constexpr int HOMING_CURRENT_LIMIT_MA = 1200;     // fuerza reducida para no forzar al topar
constexpr int NORMAL_CURRENT_LIMIT_MA = 2500;     // límite normal de un motor V5
constexpr double HOMING_STALL_RPM = 5;            // menos de esto = ya topó
constexpr std::uint32_t HOMING_STALL_MS = 150;    // ...durante este tiempo
constexpr std::uint32_t HOMING_SPINUP_MS = 200;   // tiempo para arrancar antes de medir
constexpr std::uint32_t HOMING_TIMEOUT_MS = 3000; // si no topa en este tiempo, se rinde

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

// Avisos de temperatura en la pantalla (°C). Los motores V5 bajan su
// potencia a partir de ~55 °C.
constexpr double MOTOR_TEMP_WARNING_C = 50;

// ----------------------------------------------------------------------------
//  Toggle + sensor de color
// ----------------------------------------------------------------------------
constexpr int TOGGLE_RPM = 100;
constexpr int COLOR_LED_PWM = 100;

// Rangos de hue (0-360) del sensor óptico.
constexpr double RED_HUE_MIN = 345;   // el rojo da la vuelta: > 345 o < 15
constexpr double RED_HUE_MAX = 15;
constexpr double BLUE_HUE_MIN = 180;
constexpr double BLUE_HUE_MAX = 300;

#endif // _CONSTANTS_H_
