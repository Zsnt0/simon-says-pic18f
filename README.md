# Simon Says on a PIC18F4580 (custom PCB)

A memory game built from scratch: custom PCBs designed in **KiCad**, firmware written in **C** for a **PIC18F4580** microcontroller (MPLAB X + XC8).

> EE366 · King Abdulaziz University · Spring 2026 · Built with Rashed Hota and Abdulrhman Rajab

<img src="media/demo.gif" width="240" alt="Simon Says demo">

## How it plays

1. **Idle:** while the board waits for the player, the firmware keeps re-rolling a 10-step random sequence. The exact moment you press start becomes the random seed, so every game is different.
2. **Levels 1–10:** the board shows the first *n* steps of the sequence on 4 LEDs, with a buzzer tone for each step. The player repeats them on 4 push buttons.
3. Each press must arrive within the time limit (3 s). A wrong or late press ends the game with a lose pattern. Clearing all 10 levels plays a win animation.

## Hardware

| Part | Details |
|---|---|
| MCU | PIC18F4580, internal 8 MHz oscillator (no crystal) |
| Inputs | 4 push buttons on `RB0–RB3` |
| Outputs | 4 LEDs on `RC0–RC3`, buzzer on `RC4` |
| PCB | KiCad layouts in [`pcb/`](pcb) |

## Repo layout

```
firmware/
  simon_says.c     game logic: idle roll, levels, win/lose, buzzer
  config.h         PIC18F4580 configuration bits
  production.hex   ready-to-flash build
pcb/               KiCad PCB files (*.kicad_pcb)
media/             demo video
```

## Build and flash

1. Open MPLAB X and create a PIC18F4580 project with the XC8 compiler.
2. Add `firmware/simon_says.c` and `firmware/config.h`, then build.
3. Flash with a PICkit, or flash `firmware/production.hex` directly.

Full demo video: [media/demo.mp4](media/demo.mp4)
