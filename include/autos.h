#ifndef _AUTOS_H_
#define _AUTOS_H_

// ============================================================================
//  Autónomos de Rocky.
//  Para agregar uno: escribe la función en autos.cpp, declárala abajo y
//  agrégala a AUTO_MODES. El selector de la pantalla y autonomous() la
//  toman solos.
// ============================================================================

#define AUTO_MODES \
    X(auto1)       \
    X(auto2)       \
    X(autoTest)    \
    X(autoOffset)

void auto1();
void auto2();
void autoTest();
void autoOffset();  // calibración: mide el offset de los tracking wheels

#define X(name) name,
enum class AutoMode { AUTO_MODES };
#undef X

#define X(name) #name,
inline const char* AUTO_MODE_NAMES[] = {AUTO_MODES};
#undef X

#define X(name) +1
constexpr int AUTO_MODE_COUNT = 0 AUTO_MODES;
#undef X

// Autónomo seleccionado; se cambia con el botón derecho de la pantalla.
extern AutoMode autoMode;

// Ejecuta el autónomo seleccionado.
void runSelectedAuto();

#endif // _AUTOS_H_
