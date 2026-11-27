# LPC1768 LandTiger Tetris

Tetris game implemented in C for the **NXP LPC1768** (ARM Cortex-M3) microcontroller and **LandTiger** board / simulator using **Keil µVision**, developed for a university **Computer Architectures** course.

## Overview & Features
- **Tetrominoes & Movement**: Piece spawning, falling, and rotations (`O`, `I`, `T`, `J`, `L`, `S`, `Z` and rotated variants) driven by hardware timers and interrupts.
- **Controls**: Joystick and pushbuttons (`BUTTON_init()`, `joystick_init()`, `RIT`) for movement, rotation, and game control.
- **Gameplay & Scoring**: Line detection and clearing, row shifting, score/high-score and cleared lines tracking, and Game Over handling.
- **GLCD Display**: Custom/adapted TFT GLCD driver (`GLCD.c`, `GLCD.h`) rendering the playfield, blocks, score counters, and screens.

## Project Structure (Key Files)
- `sample.c` (`main.c`): System initialization, GLCD & Tetris setup, peripheral initialization (`joystick`, `RIT`, `BUTTON`), and timer configuration (`TIMER0`, `TIMER1`, `TIMER2`, `TIMER3`).
- `IRQ_timer.c`, `lib_timer.c`, `timer.h`: Timer interrupt handlers and timer control routines.
- `GLCD.c`, `GLCD.h`, `HzLib.c`: GLCD hardware control, drawing primitives, Tetris rendering/logic, and character data.
- `startup_LPC17xx.s`, `system_LPC17xx.c`: CMSIS Cortex-M3 startup code and clock/peripheral initialization.

## Build & Run (Keil µVision)
1. Open the project file in **Keil µVision** configured for **LPC1768**.
2. Build the target (`SIMULATOR` or `SW_Debug` / LandTiger target as configured in your project).
3. Run in the simulator or flash/debug on the target/emulator.

## Attribution & License
- Startup (`startup_LPC17xx.s`), CMSIS system configuration (`system_LPC17xx.c`), and base GLCD/timer templates come from ARM / PowerMCU / university course materials; gameplay logic and application integration were developed for the course project.
- Licensed under the **MIT License** (see `LICENSE`).
