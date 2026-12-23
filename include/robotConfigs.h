#ifndef _ROBOT_CONFIGS_H_
#define _ROBOT_CONFIGS_H_

#include "api.h"
#include "lemlib/api.hpp"
#include "pros/adi.hpp"

// Hardware de Rocky. Los objetos se definen en robotConfigs.cpp.

extern pros::Controller master;

extern pros::adi::Led leds;

// Neumática
extern pros::adi::Pneumatics claw;   // garra: abre / cierra
extern pros::adi::Pneumatics wrist;  // giro de 180° de la garra

// Motores
extern pros::MotorGroup leftMotors;
extern pros::MotorGroup rightMotors;
extern pros::MotorGroup elevator;
extern pros::Motor toggle;

// Sensores
extern pros::Imu imu;
extern pros::Optical colorSensor;
extern pros::Rotation horizontalEncoder;
extern pros::Rotation verticalEncoder;

// Chasis (LemLib)
extern lemlib::Chassis chassis;

// Temperatura más alta (°C) entre los motores de un grupo.
double maxTemperature(const pros::MotorGroup& motors);

#endif // _ROBOT_CONFIGS_H_
