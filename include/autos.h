#ifndef _AUTOS_H_
#define _AUTOS_H_

// ============================================================================
//  Autónomos de Rocky.
//  Para agregar uno: escribe la función en autos.cpp, declárala abajo y
//  agrégala a AUTO_MODES. El selector y runSelectedAuto() la toman solos.
//
//  Segundo valor de X(): true = autónomo de PRUEBA. Cuando el robot está
//  conectado al control de campo, los de prueba no se pueden elegir ni correr.
// ============================================================================

#define AUTO_MODES          \
    X(auto1, false)         \
    X(auto2, false)         \
    X(autoTest, true)       \
    X(autoOffset, true)

void auto1();
void auto2();
void autoTest();
void autoOffset();  // calibración: mide el offset de los tracking wheels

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

// Ejecuta el autónomo seleccionado (los de prueba no corren en competencia).
void runSelectedAuto();

#endif // _AUTOS_H_
