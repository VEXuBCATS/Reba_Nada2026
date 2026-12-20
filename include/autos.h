#ifndef _AUTOS_H_
#define _AUTOS_H_

#include "command/Command.hpp"

class RobotContainer;

// ============================================================================
//  Autónomos de Rocky. Cada autónomo es una función que arma un comando
//  (normalmente una secuencia de comandos).
//  Para agregar uno: escribe la función en autos.cpp, declárala abajo y
//  agrégala a AUTO_MODES. El selector y buildSelectedAuto() la toman solos.
//
//  Segundo valor de X(): true = autónomo de PRUEBA. Cuando el robot está
//  conectado al control de campo, los de prueba no se pueden elegir ni correr.
// ============================================================================

#define AUTO_MODES          \
    X(auto1, false)         \
    X(auto2, false)         \
    X(autoTest, true)       \
    X(autoOffset, true)

cmd::CommandPtr auto1(RobotContainer& robot);
cmd::CommandPtr auto2(RobotContainer& robot);
cmd::CommandPtr autoTest(RobotContainer& robot);
cmd::CommandPtr autoOffset(RobotContainer& robot);  // calibración: offset de los tracking wheels

#define X(name, isTest) name,
enum class AutoMode { AUTO_MODES };
#undef X

#define X(name, isTest) #name,
inline const char* AUTO_MODE_NAMES[] = {AUTO_MODES};
#undef X

#define X(name, isTest) isTest,
inline const bool AUTO_MODE_IS_TEST[] = {AUTO_MODES};
#undef X

#define X(name, isTest) +1
constexpr int AUTO_MODE_COUNT = 0 AUTO_MODES;
#undef X

// Autónomo seleccionado.
extern AutoMode autoMode;

// Nombre del autónomo seleccionado.
const char* selectedAutoName();

// true si el autónomo seleccionado es de prueba.
bool isSelectedAutoTest();

// Pasa al siguiente autónomo. Conectado a competencia, salta los de prueba.
void selectNextAuto();

// Si está conectado a competencia y hay uno de prueba seleccionado, cambia
// al primer autónomo de competencia.
void ensureCompetitionAuto();

// Arma el comando del autónomo seleccionado. Devuelve nullptr si es de
// prueba y el robot está en competencia (nunca correr una prueba en un match).
cmd::CommandPtr buildSelectedAuto(RobotContainer& robot);

#endif // _AUTOS_H_
