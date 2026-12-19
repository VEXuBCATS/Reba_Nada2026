# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

**Always respond to the user in Spanish.**

## Project

VEX V5 competition robot program (PROS project name `Reba2.0`), written in C++ on the PROS kernel 4.2.2 with LemLib 0.5.6 (chassis motion/odometry) and liblvgl 9.2.0 (brain screen). Comments and some identifiers are in Spanish.

## Commands

Builds use the PROS CLI (`pros`), which wraps `make` with the ARM toolchain. There are no tests or linters.

- `pros make` (or `make`): build. The default goal is `quick`. Hot/cold linking is on (`USE_PACKAGE:=1`), so it produces `bin/cold.package.bin` and `bin/hot.package.bin`.
- `pros make clean`: clean the build.
- `pros upload`: upload to the brain (slot 1, from `project.pros`).
- `pros mu`: build and upload.
- `pros terminal`: view the brain's serial output.

## Architecture

- **`src/robotConfigs.cpp` holds all hardware and global state.** It defines the motor groups, sensors, pneumatics, the LemLib `Drivetrain`, `OdomSensors`, the lateral and angular PID `ControllerSettings`, and `chassis`. It also contains `initialize()`, which calibrates the chassis, sets the starting pose `(0, -64, 0)`, sets the elevator motors to brake-hold, tares the elevator, and moves it to level 0. The `initialize()` in `main.cpp` is commented out. Don't add a second one.
- **`include/robotConfigs.h`** exposes those globals with `extern`.
- **`include/main.h`** declares the competition callbacks and the shared helpers (`auto2`, `autoTest`, `setLevelElevator`, `goToGoal`, `setSelection`) inside `extern "C"`. Add new cross-file functions here.
- **Screen task:** `screen_task` is a global `pros::Task` in `robotConfigs.cpp`, started at static initialization. It prints the pose, elevator position, nearest goal, and AI Vision tag ID to the LLEMU every 50 ms.
- **Goal-aware elevator:** `GoalPoses` lists 5 field goal positions. `calculateNearGoal()` returns the index of the goal closest to the current odometry pose. `setLevelElevator(level)` (levels 0–4) chooses an encoder target for the elevator based on that goal, because the goals have different heights. The trailing `//` numbers are earlier calibration values.
- **`src/main.cpp`** contains the `autonomous()` routines (`autonomous()` currently runs `auto2()`) and `opcontrol()`:
  - Arcade drive: left stick Y drives, right stick X turns.
  - Right stick Y flicks step the elevator level up or down (edge-triggered by `isExecute`).
  - L2 lowers the elevator and extends the piston. R2 extends the piston.
  - After L2 is released, the elevator waits 250 ms before going back to the selected level.
- **Paths:** the `.txt` files in `static/` are LemLib pure-pursuit paths (`x, y, speed` per line, e.g. from path.jerryio). `firmware/hot-cold-asset.mk` compiles every file in `static/` into the binary. To use one in code, write `ASSET(<name>_txt);` (dots become underscores) and call `chassis.follow(<name>_txt, lookahead, timeout)`.
- **Field coordinates are in inches,** and the robot starts at `(0, -64)` heading 0. Motor ports and reversal are set by the sign of the port numbers in the `MotorGroup` constructors.

## Vendored / generated files

Don't edit `firmware/*.a`, `firmware/*.ld`, `common.mk`, or `include/pros/`, `include/lemlib/`, `include/liblvgl/`, `include/fmt/`, or `api.h`. These are PROS template system files (listed in `project.pros`) and get overwritten when templates are upgraded. `static/example.txt` is part of the LemLib template, and it is currently deleted in the working tree.
