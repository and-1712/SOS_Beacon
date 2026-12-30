# SOS Beacon – Project Report

## 1. Aim

To design and simulate an Arduino-based SOS beacon using an LED and a push button. The system generates a repeating SOS signal in Morse code and allows the user to switch between four operating modes: SOS, slow blinking, fast blinking, and OFF.

The project aims to understand non-blocking programming using `millis()`, button debouncing, state-based programming, and the use of functions and arrays in Arduino programming.

## 2. Components and Tools Used

### Hardware Components

| Component       |    Quantity | Purpose                                         |
| --------------- | ----------: | ----------------------------------------------- |
| Arduino Uno     |           1 | Main microcontroller                            |
| LED             |           1 | Visual output for the SOS and blinking patterns |
| Push button     |           1 | Used to switch between operating modes          |
| Mini breadboard |           1 | Used to make circuit connections                |
| Jumper wires    |           4 | Used to connect components                      |
| Resistor(220ohm)|           1 | Used to limit current to protect LED            |           

### Software and Tools

- **Wokwi:** Online Arduino simulator used to build and test the circuit.
- **Arduino C/C++:** Used to program the Arduino Uno.
