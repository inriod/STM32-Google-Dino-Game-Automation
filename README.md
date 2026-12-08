# STM32 Google Dino Automation

![STM32](https://img.shields.io/badge/MCU-STM32F411-blue) ![Language](https://img.shields.io/badge/language-C-green) ![IDE](https://img.shields.io/badge/IDE-STM32CubeIDE-orange)

## Project Objective
To develop an autonomous system using the STM32F411CEU6 that detects obstacles in the Google Chrome Dino game and performs timely jumps and ducks using sensor feedback and servo motor control.

## Components and Their Purpose

- **STM32F411CEU6 Black Pill:** Main microcontroller responsible for sensor processing, timing, decision-making, and peripheral control.
- **GL5528 Photoresistors (2):** Detect approaching cacti (ground level) and flying birds (head level) by sensing changes in screen brightness.
- **10 kΩ Resistors (2):** Form voltage dividers with the photoresistors to provide measurable analog voltages to the STM32 ADC.
- **SG90 Servo Motors (2):** Physically press the keyboard's spacebar for jumping and down arrow for ducking.
- **Breadboard Power Module:** Powers the servos, the Bluetooth module and the LED matrix separately from the microcontroller.
- **470 µF Capacitor:** Stabilizes the servo power supply during current surges.
- **SSD1306 OLED Display (0.96"):** Displays operating mode and game statistics.
- **HC-05 Bluetooth Modules (2):** Wireless UART link between the STM32 and the guitar board.
- **MAX7219 8x8 LED Matrix:** Shows jump/duck arrows, a live LDR meter and a ripple animation.
- **Push Button:** Starts and stops a round.
- **KY-022 IR Receiver and Remote:** Controls the system wirelessly: START, mode change, jump and duck.

## Features

- Automatic obstacle detection and classification (cacti and birds).
- Jumping over cacti and ducking under birds.
- Continuous sensor acquisition with ADC and DMA.
- Automatic sensor calibration at the start of every round.
- Game over detection.
- Wireless UART communication with an external board over Bluetooth.
- Watchdog reset in case of a software freeze.
- Action indicator on the LED matrix (arrows for jump and duck, live LDR meter while waiting, ripple animation in Bluetooth mode).
- IR remote control (NEC protocol) using timer input capture.

## Software Structure

| File | Purpose |
|---|---|
| `main.c` | Peripheral setup and main loop: mode, START button, game state |
| `servo.c/.h` | Pressing and releasing the jump and duck keys, arrows on the matrix |
| `ObstacleDetection.c/.h` | Calibration and reading of the LDRs (cactus, bird, idle) |
| `bluetooth.c/.h` | Receiving 'H' / 'L' commands from the HC-05 over USART1 |
| `display.c/.h` | Drawing the OLED screens |
| `max7219.c/.h` | LED matrix driver: arrows, LDR meter, ripple |
| `ir_remote.c/.h` | Decoding the NEC signal from the KY-022 IR receiver with TIM3 input capture |
| `ssd1306.c/.h` | OLED library (stm32-ssd1306) |
| `arduino/bluetooth/bluetooth.ino` | Arduino Mega test sketch: sends 'H' / 'L' over Bluetooth from the Serial Monitor |

Interrupt callbacks only set flags; all logic runs in the main loop.

## How to Run

1. Wire the circuit as in the [wiring diagram](docs/wiring_diagram.pdf).
2. Open the project in STM32CubeIDE, build it and flash it with the ST-Link.
3. Open the Chrome Dino game (`chrome://dino`) and fix the speed with the console script from [Game Speed](#game-speed).
4. Place the LDRs on the screen: LDR 1 at ground level in front of the dino, LDR 2 at head height. The live LDR meter on the LED matrix helps to find the right spot.
5. **Auto mode:** press START. The board starts the game and plays by itself.
6. **Bluetooth mode:** press KEY, then send `H` (jump) or `L` (duck) from the guitar board, or from the Arduino test sketch in [`arduino/bluetooth`](arduino/bluetooth/bluetooth.ino) using the Serial Monitor at 9600 baud.

## Communication and Peripherals

| Peripheral | Pins | Use |
|---|---|---|
| ADC1 + DMA | PA1, PB0 | Photoresistor readings |
| TIM2 | - | ADC trigger, 10 kHz |
| TIM3 Input Capture | PA6 | IR remote receiver (KY-022) |
| TIM4 PWM | PB8, PB9 | Jump and duck servos |
| I2C1 | PB6, PB7 | OLED display |
| USART1 | PA9, PA10 | Bluetooth link with the guitar board, 9600 baud |
| SPI1 | PA5 (SCK), PA7 (MOSI), PB1 (CS) | MAX7219 LED matrix |
| GPIO / EXTI | PA0, PB12, PC13 | Mode button, START button, status LED |
| IWDG | - | Watchdog |

## Wiring Diagram

![Wiring diagram](docs/wiring_diagram.png)

Full quality version: [wiring_diagram.pdf](docs/wiring_diagram.pdf)

> [!WARNING]
> Power module GND must be connected to board GND. Breadboard power rails are split in the middle.



## Development

- STM32CubeIDE
- STM32 HAL Library
- C programming language

## Progress

| Part | Function | Peripherals | Status |
|---|---|---|---|
| 1 | Status LED and mode button | GPIO, EXTI | Done |
| 2 | Jump and duck servos | TIM4 PWM | Done |
| 3 | OLED screen with mode and counters | I2C1 | Done |
| 4 | Bluetooth link with guitar board | USART1 | Done (tested with Arduino Mega) |
| 5 | Watchdog | IWDG | Done |
| 6 | Photoresistor reading | ADC, DMA, TIM2 | Done |
| 7 | Cactus detection and jumping | - | Done |
| 8 | START button and auto calibration | GPIO, EXTI | Done |
| 9 | Bird detection and ducking | - | Done |
| 10 | Game over detection | - | Done |
| 11 | LED matrix action indicator | SPI1 | Done |
| 12 | Code split into modules | - | Done |
| 13 | New OLED screens and LED matrix animations | I2C1, SPI1 | Done |
| 14 | IR remote control | TIM3 Input Capture | Done |

## Sequence Diagrams

### Auto mode
```mermaid
sequenceDiagram
    actor User
    participant Screen as Dino game screen
    participant LDR as LDR 1 / LDR 2
    participant ADC as TIM2 + ADC + DMA
    participant MCU as STM32 main loop
    participant Servo as Jump / Duck servo
    participant Matrix as MAX7219 (SPI)
    participant OLED as OLED (I2C)

    User->>MCU: Press START (PB12, EXTI)
    MCU->>Servo: Press space (start game)
    MCU->>MCU: threshold = background - 250
    MCU->>OLED: "AUTO" header, counters

    loop every 0.1 ms
        ADC->>LDR: Sample PA1 and PB0
        ADC->>MCU: DMA writes adcValues[2]
    end

    Screen->>LDR: Cactus darkens LDR 1
    MCU->>MCU: adcValues[0] < threshold
    MCU->>Servo: Jump servo presses space
    MCU->>Matrix: Show up arrow
    MCU->>OLED: Jumps + 1
    Note over MCU,Servo: after 200 ms
    MCU->>Servo: Release jump servo
    MCU->>Matrix: Clear

    Screen->>LDR: Bird darkens LDR 2 (LDR 1 bright)
    MCU->>Servo: Duck servo holds down arrow
    MCU->>Matrix: Show down arrow
    MCU->>OLED: Ducks + 1
    Note over MCU,Servo: after 800 ms
    MCU->>Servo: Release duck servo
    MCU->>Matrix: Clear

    Note over Screen,MCU: No dark object for 5 s
    MCU->>OLED: Idle screen (game over)
```

### Bluetooth mode
```mermaid
sequenceDiagram
    actor User
    participant Guitar as Guitar board
    participant BT as HC-05 pair (Bluetooth)
    participant MCU as STM32
    participant Servo as Jump / Duck servo
    participant Matrix as MAX7219 (SPI)
    participant OLED as OLED (I2C)

    User->>MCU: Press KEY (PA0, EXTI)
    MCU->>OLED: "BLUETOOTH", counters reset

    Guitar->>BT: High note = 'H'
    BT->>MCU: USART1 RX interrupt (9600 baud)
    MCU->>Servo: Jump servo presses space
    MCU->>Matrix: Show up arrow
    MCU->>OLED: Jumps + 1
    Note over MCU,Servo: after 200 ms, release and clear

    Guitar->>BT: Low note = 'L'
    BT->>MCU: USART1 RX interrupt
    MCU->>Servo: Duck servo holds down arrow
    MCU->>Matrix: Show down arrow
    MCU->>OLED: Ducks + 1
    Note over MCU,Servo: after 300 ms, release and clear
```

## Game Speed

The game speed increases over time. A timing model based on the game source code was not accurate, because the game rounds the movement every frame and depends on the monitor refresh rate. For the demonstration, the speed is fixed from the browser console (speed 9, at which birds also appear):

```js
r = Runner.getInstance(); r.config.acceleration = 0; r.config.speed = 9; r.currentSpeed = 9
```
> [!TIP]
> Run the script again after every page reload.


## System Description

<details>
<summary><b>1. Status LED and mode button</b></summary>

The onboard LED (PC13) blinks slowly in Auto mode and fast in Bluetooth mode. The KEY button (PA0) toggles the mode through an external interrupt. Presses closer than 200 ms are ignored as button bounce.
</details>

<details>
<summary><b>2. Servos</b></summary>

TIM4 generates PWM for two servos: PB8 (jump) and PB9 (duck). Prescaler 99 and period 19999 give 50 Hz, so the CCR value equals the pulse width in µs.
$$f_{PWM} = \frac{100\ MHz}{(99+1)(19999+1)} = 50\ Hz$$

The jump servo presses <kbd>Space</kbd> and the duck servo presses <kbd>↓</kbd>. 
Each servo moves to the press position and returns after a set time (200 ms for jump, 800 ms for duck in Auto mode). The servos are powered from a separate breadboard power module.
</details>

<details>
<summary><b>3. OLED display</b></summary>

A 0.96" SSD1306 display on I2C1 (PB6, PB7) shows the system state. When waiting for START, an idle screen shows the project name "DINO PILOT" and short instructions. During a round, a white header bar shows the mode (AUTO or BLUETOOTH), and two large counters show the number of jumps and ducks. The screen is redrawn only when a value changes, since a full update takes about 25 ms. The stm32-ssd1306 library is used with three fonts (7x10, 11x18, 16x26).
</details>

<details>
<summary><b>4. Bluetooth link</b></summary>

USART1 (PA9, PA10) is connected to an HC-05 module at 9600 baud. The guitar board sends one character: 'H' (high note) for jump and 'L' (low note) for duck. Commands are accepted only in Bluetooth mode. Reception is interrupt-based and restarts automatically after a line error. The link was tested with a second HC-05 on an Arduino Mega (sketch: [`arduino/bluetooth`](arduino/bluetooth/bluetooth.ino)). The modules are configured as master and slave with AT commands and connect automatically.
</details>

<details>
<summary><b>5. Watchdog</b></summary>

The IWDG has a timeout of about 1 second and is refreshed in every main loop cycle. If the program freezes, the board resets. The watchdog is paused during debugging.
</details>

<details>
<summary><b>6. Photoresistor reading</b></summary>

Two photoresistors with 10 kΩ resistors form voltage dividers on PA1 (LDR 1, ground level) and PB0 (LDR 2, head level). TIM2 triggers the ADC 10,000 times per second, and DMA stores the results in an array without CPU involvement.
</details>

<details>
<summary><b>7. Cactus detection</b></summary>

LDR 1 is placed in front of the dino. An approaching cactus darkens the screen area, the reading drops below the threshold, and the jump servo presses space. The reading must rise clearly above the threshold (hysteresis of 100) before the next jump, so each cactus causes only one jump.
</details>

<details>
<summary><b>8. START button and calibration</b></summary>

The START button (PB12) presses space to start the game, measures the brightness of the empty screen as the average of 32 readings taken 1 ms apart, and sets each threshold 250 below it. Averaging removes the effect of screen flicker and electrical noise, which caused false jumps on some laptops. This keeps detection reliable under different room light and monitor brightness. A second press stops the round. A single fixed threshold for both sensors was also tested, but it missed fast obstacles, so automatic calibration is used.

</details>

<details>
<summary><b>9. Bird detection</b></summary>

LDR 2 is placed slightly above the dino's head. If LDR 2 detects an object while LDR 1 does not, the object is a bird, and the duck servo holds the down arrow until it passes. If both sensors are dark, the object is a tall cactus and the dino jumps.
</details>

<details>
<summary><b>10. Game over detection</b></summary>

If neither sensor detects an object for 5 seconds, the game is considered over (the picture stops moving after a crash), and the screen returns to the idle screen.
</details>

<details>
<summary><b>11. LED matrix</b></summary>

A MAX7219 8x8 LED matrix is connected to SPI1 (PA5 clock, PA7 data, PB1 chip select). Only transmission is needed. The driver is in `max7219.c` and `max7219.h`. The matrix shows a different picture in each state:

- **Auto mode, waiting for START:** a live LDR meter. Two bars show the current light level of LDR 1 and LDR 2, which helps to place the sensors on the screen.
- **During a jump or duck:** an up or down arrow, cleared when the servo returns.
- **Bluetooth mode, waiting for commands:** a ripple animation (squares growing from the center).

One matrix update takes well under 1 ms over SPI, so the animations do not slow down obstacle detection. The matrix is powered from the 5V output of the power module. A microSD card logger was planned for SPI originally, but it was not reliable on the breadboard, so it was replaced with the LED matrix.

</details>

<details>
<summary><b>12. IR remote</b></summary>

A KY-022 IR receiver is connected to PA6 and read with TIM3 Channel 1 in input capture mode. The timer counts in microseconds (prescaler 99) and captures every falling edge, with an input filter against noise. The driver is in `ir_remote.c` and `ir_remote.h`.

The remote uses the NEC protocol. A frame starts with a pulse of about 13.5 ms, followed by 32 data bits. A gap of about 1.1 ms between falling edges is a 0, and about 2.25 ms is a 1. After 32 bits the code is compared with the stored keys:

| Key | Code | Action |
|---|---|---|
| START | `0xBF40FF00` | Start / stop the round |
| MODE | `0xB847FF00` | Switch Auto / Bluetooth mode |
| UP | `0xF609FF00` | Jump (Bluetooth mode) |
| DOWN | `0xF807FF00` | Duck (Bluetooth mode) |

The remote works alongside the buttons and the Bluetooth commands, so the system can be controlled without touching the board.

</details>

## Power

The board is powered from the ST-Link 3.3V (or USB-C). The servos, the Bluetooth module and the LED matrix are powered from the breadboard power module, whose ground is connected to the board ground. On long breadboards the power rails are split in the middle and must be bridged with wires.

**Course:** ENGS 251 – Embedded Systems Project
