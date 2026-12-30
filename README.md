# SOS Beacon – Arduino Project

## Project Overview

This is an Arduino project which consist of an LED controlled by a push button that allows the user to switch between four operating modes: SOS in Morse, slow blinking, fast blinking, and OFF.

The project uses non-blocking timing with the `millis()` function, allowing the Arduino to monitor button inputs while controlling the LED.

## Objectives

- Generate a repeating SOS signal using an LED.
- Implement multiple operating modes using a push button.
- Understand button debouncing.
- Implement non-blocking operations using `millis()`.
- Practise functions, arrays, and state-based programming.

## Components Used

- Arduino Uno
- One LED
- One push button
- Jumper wires
- Wokwi Arduino Simulator
- Mini breadboard.
- Resistor

## Operating Modes

| Mode       | Description                                                      |
| ---------- | ---------------------------------------------------------------- |
| SOS        | Repeatedly generates the SOS Morse code pattern (`... --- ...`). |
| Slow Blink | LED switches ON and OFF at a 1000 ms interval.                   |
| Fast Blink | LED switches ON and OFF at a 100 ms interval.                    |
| OFF        | LED remains OFF.                                                 |

## Circuit Connections

- LED connected to digital pin 13.
- Push button connected to digital pin 2.
- Push button uses the Arduino's internal pull-up resistor (`INPUT_PULLUP`).

## Programming Concepts Used

- `millis()` for non-blocking timing.
- Button debouncing using raw and stable button states.
- Arrays to store the SOS LED pattern and corresponding durations.
- Functions to organise the program.
- State-based mode switching.

## Simulation

The project was developed and tested using Wokwi.

**Wokwi Simulation:**[https://wokwi.com/projects/484624967824635905](https://wokwi.com/projects/484624967824635905)

## Author

Developed as part of the GDSC Hardware – Embedded Systems domain induction task at NIT Calicut.

