# Rocky — BCATS (VEX U, Override 2026-27)

Código de competencia de **Rocky**, el robot del equipo BCATS. Está hecho con
[PROS](https://pros.cs.purdue.edu/) y [LemLib](https://github.com/LemLib/LemLib).

Todo número que se ajusta en pruebas vive en [`include/constants.h`](include/constants.h).

---

## Antes de encender

1. **Bajar el elevador hasta abajo con la mano.** El elevador toma como cero la
   posición en la que está al encender.
2. Encender y **no mover el robot** mientras aparece "Calibrando..." (IMU).
3. En la pantalla del brain, **tocar ROJO o AZUL** para confirmar la alianza.
   Si no se confirma, el control vibra `- - -` y muestra `!! ALIANZA ??`.
4. Tocar la tarjeta del autónomo para elegirlo. Conectado al control de
   campo, los autónomos de prueba no aparecen.

---

## Controles (teleoperado)

| Botón | Qué hace |
|---|---|
| Stick izquierdo ↕ | Avanzar / retroceder |
| Stick derecho ↔ | Girar |
| Stick derecho ↕ | Subir / bajar **un nivel** del elevador por toque |
| **L1** (mantener) | Gira el toggle hasta encontrar el color de la alianza; se detiene y vibra `..` |
| **L2** (mantener) | Recoger: elevador al nivel 0, garra abierta, muñeca normal. Al soltar, la garra cierra y el elevador sube al nivel elegido |
| **R1** | Gira la garra 180° (alterna) |
| **R2** (mantener) | Soltar: abre la garra y baja el elevador 2.13". **Al soltar R2 el nivel sube uno** (la pila creció una pieza) |
| Flecha ↑ | Forzar goal **TALL** (centro) |
| Flecha → | Forzar goal **SHORT** (neutral) |
| Flecha ↓ | Forzar goal **ALIANZA** |
| Flecha ← | **Automático**: la goal se elige por la meta más cercana (odometría) |

### Vibraciones del control

| Patrón | Significado |
|---|---|
| `.` (corta) | Cambió el nivel o el tipo de goal |
| `-` (larga) | El nivel ya está en el tope, no cambió |
| `..` | El toggle encontró el color de la alianza |
| `- -` | Quedan 30 s del periodo de manejo |
| `- - -` | Quedan 15 s (también: alianza sin confirmar al iniciar) |

### Pantalla del control

```
NIVEL 3 TALL*      ← nivel elegido y tipo de goal (* = forzado con flechas)
ROJO auto1         ← alianza y autónomo
BAT 87%  41C       ← batería y temperatura más alta (avisa si se calienta)
```

---

## Elevador

### Cómo se mide

Todas las alturas van **del piso a la mitad de la pinza** (más o menos la mitad
del pin). En el nivel 0 la pinza queda a **3.25"**, la mitad de un pin parado
en el piso.

- **141.1° del motor = 1 pulgada** de subida
- **100° = 0.71"**, **1 vuelta del motor (360°) = 2.55"**
- Máximo seguro: **5950° ≈ 45.3"** de pinza

Calibración hecha el 2026-12-17 midiendo los niveles 0 a 3 en la goal de alianza.

### Alturas por nivel y goal

Pulgadas, del piso a la mitad de la pinza. Se editan en
`ELEVATOR_LEVEL_HEIGHT_IN` ([`include/constants.h`](include/constants.h)) y el
código las convierte a grados solo.

| Nivel | Tall (centro) | Short | Alianza |
|---|---|---|---|
| 0 | 3.25 | 3.25 | 3.25 |
| 1 | 15.22 | 12.22 | 9.70 |
| 2 | 21.72 | 18.72 | 16.20 |
| 3 | 28.22 | 25.22 | 22.70 |
| 4 | 34.72 | 31.72 | 29.20 |
| 5 | 41.22 | 38.22 | 35.70 |
| 6 | 45.30 (tope) | 44.72 | 42.20 |

Así se calcularon: altura de la goal (tall 8.77", short 5.77", alianza 3.25") +
3.2" de margen + 6.5" por cada pieza ya apilada + 3.25" (media pieza). El nivel 1
es la goal vacía, el nivel 2 es con una pieza, etc.

**Para ajustar un nivel:** si la pieza queda alta o baja, cambiar solo esa celda
en pulgadas. Para recalibrar todo: medir la altura de la pinza en varios
niveles, ajustar `ELEVATOR_DEG_PER_IN` y actualizar el comentario con las medidas.

### Tipo de goal

El elevador necesita saber en qué tipo de goal va a colocar:

- **Automático** (flecha ←): usa la meta más cercana según la odometría. Para
  cambiar de meta, otra tiene que estar al menos 6" más cerca.
- **Forzado** (flechas ↑ → ↓): el piloto lo fija. Úsenlo si el robot recibió un
  golpe y la odometría ya no es confiable.

---

## Autónomos

| Nombre | Tipo | Qué hace |
|---|---|---|
| `auto1` | Competencia | Sigue `rutaPrueba2` y regresa a la posición inicial |
| `auto2` | Competencia | `path1`, sube al nivel 5 de tall, deja en el centro, `path2` y regresa |
| `autoTest` | Prueba | Recorrido de prueba desde (0, 0) |
| `autoOffset` | Prueba | Gira 5 vueltas y muestra el offset de los tracking wheels |

Cada autónomo es una función que regresa una secuencia de comandos
(`cmd::sequence`); para hacer dos cosas a la vez se usa `cmd::parallel`.
Para agregar un autónomo: escribir la función en `src/autos.cpp`, declararla en
`include/autos.h` y agregarla a `AUTO_MODES`.

---

## Hardware

| Puerto | Dispositivo |
|---|---|
| 11, 12, 19 | Chasis izquierdo (azul, 600 rpm) |
| 1, 2, 9 | Chasis derecho (azul, 600 rpm) |
| 15, 8 | Elevador (verde, 200 rpm) |
| 17 | Toggle (rojo, 100 rpm) |
| 10 | IMU |
| 13 | Sensor óptico (color de la alianza) |
| 18 | Rotation — tracking wheel horizontal (2", offset −7.5") |
| 4 | Rotation — tracking wheel vertical (2", offset 3.5") |
| ADI A | Pistón de la muñeca (giro 180°) |
| ADI B | Pistón de la garra |

Chasis: ruedas omni 3.25", track width 15", 360 rpm.

---

## Estructura del código

El código usa la estructura **Command-Based** (como en FRC), con el framework
que hizo Pablo C. en `src/command/`:

- Un **subsistema** es un mecanismo (chasis, elevador, garra, muñeca, toggle).
  Sabe *cómo* moverse, pero no decide *cuándo*.
- Un **comando** es una acción (recoger, soltar, buscar el color, ir a un punto).
  Dice qué subsistemas usa; si otro comando necesita el mismo subsistema, el
  anterior se cancela solo.
- El **scheduler** corre los comandos activos cada 20 ms. Cuando un subsistema
  está libre, corre su **comando por defecto** (por ejemplo, el elevador se
  mantiene en el nivel elegido).
- `RobotContainer` conecta los botones con los comandos.

| Archivo | Contenido |
|---|---|
| `include/constants.h` | Todos los números ajustables (alturas, tiempos, colores) |
| `src/main.cpp` | Inicio y modos (autónomo y teleoperado corren el scheduler) |
| `src/RobotContainer.cpp` | **Botones del control** y comandos por defecto |
| `src/subsystems/` | Chasis (y meta más cercana), elevador, garra/muñeca, toggle |
| `src/commands/TeleopCommands.cpp` | Recoger (L2), soltar (R2), buscar color (L1), avisos de tiempo |
| `src/commands/AutoCommands.cpp` | Movimientos de LemLib y elevador como comandos |
| `src/autos.cpp` | Autónomos (secuencias de comandos) y selector |
| `src/command/` | Framework Command-Based (scheduler, triggers, grupos) |
| `src/robotConfigs.cpp` | Puertos, chasis y PID de LemLib |
| `src/screen.cpp` | Pantalla del brain |
| `src/controllerScreen.cpp` | Pantalla y vibraciones del control |
| `static/` | Rutas de pure pursuit |

### Recetas rápidas

- **Cambiar qué hace un botón:** `configureBindings()` en `src/RobotContainer.cpp`.
  `onTrue` = al presionar, `whileTrue` = mientras se mantiene (se cancela al
  soltar), `onFalse` = al soltar.
- **Acción nueva de un mecanismo:** crear una clase que herede de `cmd::Command`
  en `src/commands/`, declarar los subsistemas que usa con `addRequirements()`
  y conectarla a un botón. Si es de una sola línea, basta con
  `cmd::instant([...] { ... }, {&subsistema})`.
- **Paso nuevo de autónomo:** usar los atajos de `auton::` (`moveTo`, `turnTo`,
  `swingTo`, `followPath`, `elevatorTo`, `setPose`) dentro de `cmd::sequence`;
  para hacer dos cosas a la vez, `cmd::parallel`.
- **Cuánto tardó el autónomo:** `pros terminal` imprime
  `[auto] auto2: terminó en 12345 ms`.

Comentarios en español, nombres en inglés.

## Compilar y subir

```
pros make
pros upload
```
