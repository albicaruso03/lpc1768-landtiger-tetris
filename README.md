# LPC1768 LandTiger Tetris

Tetris game implemented in C for the **NXP LPC1768** (ARM Cortex-M3) microcontroller and **LandTiger** board / simulator using **Keil µVision**, developed as an extra-point project for a university **Computer Architectures** course.

## Overview & Features
- **Tetrominoes & Movement**: Piece spawning, falling, and rotations (`O`, `I`, `T`, `J`, `L`, `S`, `Z` and rotated variants) driven by hardware timers and interrupts.
- **Controls & Input Handling**: Joystick, external interrupt buttons (`button_EXINT`), and Repetitive Interrupt Timer (`RIT`) polling/handling for movement, rotation, and game control.
- **Gameplay & Scoring**: Line detection and clearing, row shifting, score/high-score and cleared lines tracking, pause state, and Game Over handling.
- **GLCD Display**: TFT GLCD driver (`GLCD.c`, `GLCD.h`), character/font libraries (`AsciiLib`, `HzLib`), and Tetris rendering routines.

## Project Structure
- `sample.uvprojx`, `sample.uvoptx`, `EventRecorderStub.scvd`: Keil µVision project and configuration files.
- `RTE/`: Run-Time Environment configuration files for the LPC1768 targets.
- `Source/sample.c`: Main application entry point, GLCD/Tetris initialization, peripheral setup, and timer configuration.
- `Source/timer/`: Timer setup and interrupt handlers (`IRQ_timer.c`, `lib_timer.c`, `timer.h`).
- `Source/RIT/`: Repetitive Interrupt Timer routines (`IRQ_RIT.c`, `lib_RIT.c`, `RIT.h`).
- `Source/joystick/`: Joystick driver and control logic (`funct_joystick.c`, `lib_joystick.c`, `joystick.h`).
- `Source/button_EXINT/`: External interrupt button handlers (`IRQ_button.c`, `lib_button.c`, `button.h`).
- `Source/GLCD/`: GLCD driver, Tetris graphics/logic, and font files (`GLCD.c`, `GLCD.h`, `AsciiLib.c`, `AsciiLib.h`, `HzLib.c`, `HzLib.h`).
- `Source/CMSIS_core/`, `Source/startup_LPC17xx.s`, `Source/system_LPC17xx.c`: CMSIS Cortex-M3 core headers, startup assembly, and clock/peripheral initialization.

## Build & Run (Keil µVision)
1. Open `sample.uvprojx` in **Keil µVision** configured for **LPC1768**.
2. Select the desired target/configuration (e.g., simulator or LandTiger / `SW_Debug` target as configured in the project).
3. Build the project and run it in the simulator or debugger.

## Attribution & License
- Startup code (`startup_LPC17xx.s`), CMSIS headers/system initialization (`system_LPC17xx.c`, `CMSIS_core/`), and base peripheral/GLCD templates come from ARM, PowerMCU, and university course materials; Tetris gameplay logic and integration were developed for the course project.
- Licensed under the **MIT License** (see `LICENSE`).
