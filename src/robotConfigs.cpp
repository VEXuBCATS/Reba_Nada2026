#include "robotConfigs.h"

#include <algorithm>
#include <vector>

#include "constants.h"

// ============================================================================
//  Hardware de Rocky.
//  Puertos negativos = motor/sensor invertido.
// ============================================================================

pros::Controller master(pros::E_CONTROLLER_MASTER);

// ----------------------------------------------------------------------------
//  Neumática (puertos ADI de 3 cables)
// ----------------------------------------------------------------------------
pros::adi::Pneumatics claw('B', false, false);   // garra
pros::adi::Pneumatics wrist('A', false, false);  // giro de 180° de la garra

// ----------------------------------------------------------------------------
//  Motores
// ----------------------------------------------------------------------------
pros::MotorGroup leftMotors({-11, -12, 19}, pros::v5::MotorGears::blue);
pros::MotorGroup rightMotors({1, 2, -9}, pros::v5::MotorGears::blue);
pros::MotorGroup elevator({-15, -8}, pros::v5::MotorGears::green);
pros::Motor toggle(17, pros::v5::MotorGears::red);

// ----------------------------------------------------------------------------
//  Sensores
// ----------------------------------------------------------------------------
pros::Imu imu(10);
pros::Optical colorSensor(13);
pros::Rotation horizontalEncoder(18);
pros::Rotation verticalEncoder(-4);

// ----------------------------------------------------------------------------
//  LemLib: chasis y odometría
// ----------------------------------------------------------------------------
lemlib::Drivetrain drivetrain(&leftMotors,
                              &rightMotors,
                              15,                          // track width (in)
                              lemlib::Omniwheel::NEW_325,  // ruedas omni 3.25"
                              360,                         // rpm del drivetrain
                              2                            // horizontal drift
);

// Tracking wheels de 2" (offset en pulgadas desde el centro de giro)
lemlib::TrackingWheel horizontalTrackingWheel(&horizontalEncoder, lemlib::Omniwheel::NEW_2, -7.5);
lemlib::TrackingWheel verticalTrackingWheel(&verticalEncoder, lemlib::Omniwheel::NEW_2, 3.5);

lemlib::OdomSensors odomSensors(&verticalTrackingWheel,
                                nullptr,  // sin segunda rueda vertical
                                &horizontalTrackingWheel,
                                nullptr,  // sin segunda rueda horizontal
                                &imu);

// Controlador lateral (avanzar). kP/kD = cómo llega; los rangos = cuándo termina.
lemlib::ControllerSettings lateralController(12.5,  // kP
                                             0,     // kI
                                             38,    // kD
                                             0,     // anti windup
                                             1,     // error pequeño (in)
                                             100,   // ...durante (ms) → termina
                                             3,     // error grande (in)
                                             500,   // ...durante (ms) → termina
                                             0      // slew (aceleración máxima)
);

// Controlador angular (girar).
lemlib::ControllerSettings angularController(2.75,  // kP
                                             0,     // kI
                                             25,    // kD
                                             0,     // anti windup
                                             1,     // error pequeño (grados)
                                             100,   // ...durante (ms) → termina
                                             3,     // error grande (grados)
                                             500,   // ...durante (ms) → termina
                                             3      // slew
);

// Curvas de los sticks para el piloto (avanzar y girar).
lemlib::ExpoDriveCurve throttleCurve(DRIVE_DEADBAND, DRIVE_MIN_OUTPUT, DRIVE_CURVE);
lemlib::ExpoDriveCurve steerCurve(DRIVE_DEADBAND, DRIVE_MIN_OUTPUT, DRIVE_CURVE);

lemlib::Chassis chassis(drivetrain, lateralController, angularController, odomSensors,
                        &throttleCurve, &steerCurve);

pros::adi::Led leds(LED_ADI_PORT, LED_COUNT);

double maxTemperature(const pros::MotorGroup& motors) {
    const std::vector<double> temperatures = motors.get_temperature_all();
    return temperatures.empty() ? 0 : *std::max_element(temperatures.begin(), temperatures.end());
}
