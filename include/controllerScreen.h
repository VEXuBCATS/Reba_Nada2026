#ifndef _CONTROLLER_SCREEN_H_
#define _CONTROLLER_SCREEN_H_

// ============================================================================
//  Pantalla y vibración del control (3 líneas x 15 caracteres).
//
//    NIVEL 3   M0       ← nivel del elevador y meta más cercana
//    ROJO auto1         ← alianza y autónomo ("!! ALIANZA ??" si falta)
//    BAT 87%  38C       ← batería del brain y motor más caliente (o aviso)
//
//  El control solo acepta un mensaje cada ~50 ms, así que una tarea manda
//  una línea a la vez y solo cuando cambió. Las vibraciones tienen prioridad.
// ============================================================================

// Arranca la tarea del control. Llamar una sola vez desde initialize().
void initControllerScreen();

// Pide una vibración: "." corta, "-" larga, " " pausa (ej. "- -").
void rumbleController(const char* pattern);

#endif // _CONTROLLER_SCREEN_H_
