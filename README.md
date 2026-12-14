# Tetris-Game-ARM

Tetris for the NXP LPC1768 (ARM Cortex-M3) LandTiger board, written in bare-metal C as a Keil µVision project. The game runs on the board's 240x320 LCD and is driven entirely by interrupts.

Developed as an extra-points assignment at Politecnico di Torino. The original specification is in [extrapoints1_tetris.pdf](extrapoints1_tetris.pdf).

## Features

- 10x20 playing field drawn with 14-pixel blocks on the LCD
- All seven tetrominoes (I, O, T, J, L, S, Z), each with its own colour
- Move, rotate, soft drop and hard drop
- Collision detection against the walls, the floor and placed blocks
- Start, pause, resume and restart after game over
- The CPU goes into power-down mode between interrupts

## Controls

| Input | Action |
|---|---|
| Joystick left / right | Move the piece |
| Joystick up | Rotate the piece |
| Joystick down | Soft drop |
| Button | Start, pause, resume, restart |
| Second button | Hard drop |

## How it works

The playing field is a 20x10 integer matrix: `0` is an empty cell, values below 10 mark the falling piece and values above 10 mark blocks that have already landed.

- `Source/sample.c`: main loop, piece spawning, drawing and collision checks
- `Source/RIT/`: Repetitive Interrupt Timer handler that polls the joystick and applies moves and rotations
- `Source/timer/`: timer interrupt that makes the piece fall
- `Source/button_EXINT/`: external interrupts for the buttons (game state and hard drop)
- `Source/GLCD/`: LCD driver
- `Source/startup_LPC17xx.s`: ARM assembly startup code

## Not implemented yet

- Clearing full lines
- Score display (the right-hand side of the screen is reserved for it)

## Build and run

1. Open `sample.uvprojx` in Keil µVision 5.
2. Build the project.
3. Flash it to a LandTiger LPC1768 board, or run it in the LandTiger emulator inside µVision.

## Tech

C, ARM assembly (startup code), CMSIS, Keil µVision, NXP LPC1768
