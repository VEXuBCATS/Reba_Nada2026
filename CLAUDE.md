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

The robot is "Rocky". The code uses an FRC-style Command-Based structure. The framework in `include/command/` and `src/command/` (`CommandScheduler`, `Command`, `Subsystem`, `Trigger`/`CommandController`, and the `cmd::instant/run/wait/sequence/parallel/deadline` helpers) was written by a teammate (Pablo C.) and copied from branch `frc_command_based_main`.

- **`include/constants.h`** holds every tunable number: elevator heights in inches per level and goal type (`ELEVATOR_LEVEL_HEIGHT_IN`, converted with `ELEVATOR_DEG_PER_IN`), timings, color hues, and drive curve. `src/constants.cpp` holds the alliance state, `INITIAL_POSE` `(0, -64, 0)`, and `GOAL_POSES`.
- **`src/robotConfigs.cpp`** defines the hardware globals (motors, sensors, pneumatics, LemLib `chassis` with PID and drive curves). `include/robotConfigs.h` exposes them with `extern`.
- **Subsystems (`src/subsystems/`)** wrap those globals. `DrivetrainSubsystem` also tracks the nearest goal with hysteresis in `periodic()`. `ElevatorSubsystem` keeps the driver's selected level and the goal-type override. `ClawSubsystem` and `WristSubsystem` are pistons. `ToggleSubsystem` handles the color search (proximity check, then hue).
- **`src/RobotContainer.cpp`** owns the subsystems and the controller. `configureBindings()` maps buttons to commands, and `configureDefaultCommands()` sets the arcade drive, elevator hold, and claw retract defaults. `robot()` returns the single instance; it is created first in `initialize()` because the screen tasks read from it.
- **Commands:** `src/commands/TeleopCommands.cpp` (intake, release, find alliance color, match timer) and `src/commands/AutoCommands.cpp` (LemLib motions run async, plus `ElevatorToLevelCommand`).
- **`src/main.cpp`** only handles modes. Autonomous and teleop run `CommandScheduler::run()` every `LOOP_DELAY_MS`. Triggers and default commands are on only in teleop.
- **Autos (`src/autos.cpp`)**: each auto returns a `cmd::CommandPtr`, and they are listed in the `AUTO_MODES` X-macro in `include/autos.h`. Test autos are hidden and blocked when connected to field control.
- **Screens:** `src/screen.cpp` (LVGL brain dashboard with alliance and auto selection, plus the BCATS splash from `bcatsLogo.cpp`) and `src/controllerScreen.cpp` (controller lines and the `rumbleController()` queue).
- **Paths:** the `.txt` files in `static/` are LemLib pure-pursuit paths (`x, y, speed` per line, e.g. from path.jerryio). `firmware/hot-cold-asset.mk` compiles every file in `static/` into the binary. To use one in code, write `ASSET(<name>_txt);` (dots become underscores) and use `FollowPathCommand(drive, <name>_txt, lookahead, timeout)`.
- **Field coordinates are in inches,** and the robot starts at `(0, -64)` heading 0. Motor ports and reversal are set by the sign of the port numbers in the `MotorGroup` constructors.

## Vendored / generated files

Don't edit `firmware/*.a`, `firmware/*.ld`, `common.mk`, or `include/pros/`, `include/lemlib/`, `include/liblvgl/`, `include/fmt/`, or `api.h`. These are PROS template system files (listed in `project.pros`) and get overwritten when templates are upgraded. `static/example.txt` is part of the LemLib template, and it is currently deleted in the working tree.
