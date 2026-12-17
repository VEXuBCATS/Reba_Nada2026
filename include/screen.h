#ifndef _SCREEN_H_
#define _SCREEN_H_

// ============================================================================
//  Pantalla táctil del brain (LVGL).
//
//  ┌ ALIANZA ─────────┐ ┌ AUTONOMO ───────────────────┐
//  │ [ ROJO ][ AZUL ] │ │ auto1                 PRUEBA │  ← toca para cambiar
//  └──────────────────┘ └─────────────────────────────┘
//  ┌ ELEVADOR ────────┐ ┌ TEMPERATURA ────────────────┐
//  │ 3 /6    Meta 0   │ │ ● Elevador            38 C  │
//  │         2600     │ │ ● Chasis              41 C  │
//  └──────────────────┘ └─────────────────────────────┘
//  ┌ X -23.5  Y -64.0  H 180.0               BAT 87% ┐
//  └─────────────────────────────────────────────────┘
// ============================================================================

// Pantalla de inicio con Rocky y "Calibrando... no mover". Se muestra al
// principio de initialize(), mientras calibra el IMU.
void showSplashScreen();

// Dibuja el tablero y arranca la tarea que lo actualiza. Llamar una sola vez
// desde initialize(), después de calibrar.
void initScreen();

// Muestra un mensaje en la barra inferior en lugar de la posición (para
// pruebas y calibración). Se queda hasta reiniciar el programa.
void showScreenMessage(const char* text);

#endif // _SCREEN_H_
