#ifndef _SCREEN_H_
#define _SCREEN_H_

// Pantalla del brain (LLEMU).
//   Botón izquierdo: cambia la alianza (RED / BLUE).
//   Botón derecho:   cambia el autónomo.
// Líneas 0-6 se actualizan solas; la línea 7 queda libre para pruebas.
constexpr int SCREEN_FREE_LINE = 7;

// Inicializa la pantalla, registra los botones y arranca la tarea que la
// actualiza. Llamar una sola vez desde initialize().
void initScreen();

#endif // _SCREEN_H_
