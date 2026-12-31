# SOS Beacon – Project Report
Submitted as part of 
GDSC Hardware – Embedded Systems Domain Induction

**Submitted by:** 
Anand Manu

**Roll Number**: 
B260273EE

**Branch**: 
Electrical and Electronics Engineering (EEE)
## Project links:
**GitHub Repository:** https://github.com/and-1712/SOS_Beacon
**Demo Video:** https://youtu.be/fdTzFJ38mqA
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
## 3. Working Principle

The SOS Beacon operates using an Arduino Uno, an LED, a resistor is added to limit current and a push button. The push button is used to cycle through four operating modes: SOS, slow blinking, fast blinking, and OFF.

When the Arduino starts, the LED remains OFF. Each valid button press advances the system to the next operating mode. After the OFF mode, the sequence repeats from the SOS mode.

### 3.1 SOS Mode

In this mode, the LED generates the Morse code representation of SOS (`... --- ...`).

The pattern consists of:

- Three short flashes representing S.
- Three long flashes representing O.
- Three short flashes representing S.

The LED switches between ON and OFF states, with corresponding time durations. After completing the sequence, it pauses before repeating the SOS signal.

### 3.2 Slow Blink Mode

In this mode, the LED switches between ON and OFF at an interval of 1000 milliseconds.

### 3.3 Fast Blink Mode

In this mode, the LED switches between ON and OFF at an interval of 100 milliseconds.

### 3.4 OFF Mode

In this mode, the LED remains OFF until the next valid button press changes the operating mode.

### 3.5 Button Operation

The push button uses the Arduino's internal pull-up resistor. Therefore, its input reads HIGH when released and LOW when pressed.

Since physical switches have bounce, a debouncing mechanism is implemented in the software to prevent multiple mode changes caused by rapid electrical fluctuations when the button is pressed or released.

### 3.6 Non-Blocking Operation

The `millis()` function is used to control LED timing without stopping the execution of the program.

This allows the Arduino to monitor the push button continuously while generating the required LED patterns.
## 4. Circuit Connections

![SOS Beacon Circuit Diagram](Circuit%20diagram.png)

The circuit consists of an Arduino Uno, an LED, a 220 Ω current-limiting resistor, and a push button. A mini breadboard is used to mount the LED and resistor, while jumper wires are used to connect the components to the Arduino.

### 4.1 LED Connections

- The anode (longer leg) of the LED is connected to digital pin 13 through a 220 Ω resistor.
- The cathode (shorter leg) of the LED is connected to GND.
- The resistor limits the current flowing through the LED and protects it from excessive current.

### 4.2 Push Button Connections

- One terminal of the push button is connected to digital pin 2.
- The other terminal is connected to GND.
- The Arduino's internal pull-up resistor is enabled using `INPUT_PULLUP`.

With this configuration:
- When the button is released, the input reads HIGH.
- When the button is pressed, the input reads LOW.

### 4.3 Pin Configuration

| Component | Arduino connection |
|---|---|
| LED anode | Digital pin 13 (through 220 Ω resistor) |
| LED cathode | GND |
| Push button terminal 1 | Digital pin 2 |
| Push button terminal 2 | GND |

## 5. Program Implementation

The program is written in Arduino C/C++ and is organised into separate functions to make it easier to understand and maintain.

### 5.1 Pin and Variable Declaration

The LED is assigned to digital pin 13, while the push button is assigned to digital pin 2.

Variables are declared to keep track of the button states, LED states, operating mode, and timing information.

The `currentMode` variable represents the active operating mode:
- 0 – SOS
- 1 – Slow Blink
- 2 – Fast Blink
- 3 – OFF

### 5.2 Button Debouncing

Mechanical push buttons may produce multiple rapid electrical transitions when pressed or released. This phenomenon is known as switch bounce.

To prevent these unwanted transitions from causing multiple mode changes, a software debouncing technique is implemented.

The program uses three variables:
- `rawButtonState` – stores the immediate reading from the button.
- `lastRawButtonState` – stores the previous raw reading.
- `stableButtonState` – stores the last confirmed button state.

The program uses `millis()` to check whether the button reading has remained unchanged for at least 50 milliseconds. Only after this interval is the new state accepted.

A mode change occurs only when a stable LOW state is detected, indicating a valid button press.

### 5.3 Non-Blocking LED Blinking

The `blinkLed()` function controls the slow and fast blinking modes.

It uses the `millis()` function to measure the time elapsed since the previous LED state change.

When the specified interval has elapsed, the LED state is toggled between HIGH and LOW.

The function is called with:
- 1000 milliseconds for slow blinking.
- 100 milliseconds for fast blinking.

This approach avoids using `delay()`, allowing the Arduino to continue monitoring the push button while controlling the LED.

### 5.4 SOS Pattern Generation Using Arrays

The SOS signal is represented using two arrays:

- `ledpattern[]` stores the LED states (HIGH or LOW).
- `sosDurations[]` stores the corresponding time duration for each state.

Both arrays contain 18 elements. The same index in both arrays represents one step of the SOS sequence.

The `sosMode()` function reads the LED state and duration corresponding to the current sequence index.

After the specified duration has elapsed, the index advances to the next element. The modulo operator (`%`) is used to return the index to zero after the final element, allowing the SOS pattern to repeat continuously.

### 5.5 Mode Switching

The button press increments the `currentMode` variable using:

`currentMode = (currentMode + 1) % 4;`

This allows the system to cycle through all four operating modes.

A separate variable, `lastMode`, is used to detect when the operating mode changes. Whenever a change is detected, the relevant timing variables and SOS sequence index are reset.

This ensures that the newly selected mode starts from its initial state.

### 5.6 Main Loop
The loop() function continuously performs three main operations:

Calls the button debouncing function to check for a valid button press.

Detects changes in the operating mode and resets the required variables.

Executes the LED control function corresponding to the currently selected mode.

Since the program uses non-blocking timing, button monitoring and LED control can continue without one operation unnecessarily stopping the other.

## 6. Challenges Faced and Solutions

### 6.1 Implementing Button Debouncing Using `millis()`

One of the main challenges I faced was implementing button debouncing using `millis()`. It took me quite some time to understand how it worked.

The key to understanding the implementation was the use of three variables: `rawButtonState`, `lastRawButtonState` and `stableButtonState`.

When a push button is pressed, the spring-like metal contacts inside it may vibrate briefly before settling. This is known as switch bouncing. Due to this, the raw button reading may fluctuate between HIGH and LOW for a few milliseconds, which can cause the Arduino to register multiple presses instead of one.

To solve this, I used `millis()` along with a timestamp variable called `previousTime`.

Whenever `rawButtonState` became different from `lastRawButtonState`, I updated `previousTime` with the current value of `millis()` and updated `lastRawButtonState`.

The program then checked whether the raw button reading had remained unchanged for at least the debounce interval of 50 milliseconds.

If this condition was satisfied and `stableButtonState` was different from `rawButtonState`, I updated `stableButtonState` to the new reading. If the confirmed stable state was LOW, it meant that the button had been pressed, and `currentMode` was incremented to switch to the next mode.

Understanding the roles of these three variables and how they worked together was what finally helped me implement debouncing successfully.

### 6.2 Implementing the SOS Pattern

Implementing the SOS blinking pattern was another major challenge.

Initially, I tried to implement it using nested `if` statements, following an approach similar to the `blinkLed()` function.

However, the LED kept switching ON and OFF at intervals of 200 milliseconds and never progressed to the longer 600-millisecond interval.

The problem was that I updated `SOStime` with the current value of `millis()` immediately after the first condition was satisfied. I then checked the second condition using this newly updated timestamp. Since almost no time had elapsed since the timestamp was reset, the condition checking for 600 milliseconds could not become true.

After getting stuck, I searched online and came across an approach that used a `switch` statement. I created two variables, `SOSmode` and `duration`, and used different cases to assign the LED state and duration for each step of the SOS pattern.

Although this approach worked conceptually, the `switch` statement became lengthy because every step of the SOS pattern required a separate case.

I then learned about arrays and realised that they could simplify the implementation considerably. I created two arrays:

1. `ledpattern[]` – Stores the LED state (HIGH or LOW) for each step of the SOS pattern.
2. `sosDurations[]` – Stores the duration of each corresponding step.

I used `SOSmode` as the index to access the corresponding elements from both arrays. The retrieved values were assigned to `ledState` and `duration`, respectively.

This allowed me to remove the lengthy `switch` statement and implement the SOS pattern using just the two arrays and a common timing condition.

Using arrays made the code shorter, more organised and easier to understand and modify.
The `loop()` function continuously performs three main operations:

1. Calls the button debouncing function to check for a valid button press.
2. Detects changes in the operating mode and resets the required variables.
3. Executes the LED control function corresponding to the currently selected mode.

Since the program uses non-blocking timing, button monitoring and LED control can continue without one operation unnecessarily stopping the other.
## 7. References

1. Paul Mcwhorter,Setting up and programming the Arduino for absolute beginners,Available at: [https://www.youtube.com/watch?v=fJWR7dBuc18](https://www.youtube.com/watch?v=fJWR7dBuc18)

2. Arduino Documentation, *Debounce on a Pushbutton*. Available at: [https://docs.arduino.cc/built-in-examples/digital/Debounce](https://docs.arduino.cc/built-in-examples/digital/Debounce)

3. Arduino Documentation, *How to Use Arrays*. Available at: [https://docs.arduino.cc/built-in-examples/control-structures/Arrays](https://docs.arduino.cc/built-in-examples/control-structures/Arrays)

4. Arduino Documentation, *Digital Input Pull-Up Resistor*. Available at: [https://docs.arduino.cc/tutorials/generic/digital-input-pullup](https://docs.arduino.cc/tutorials/generic/digital-input-pullup)

5. TechToTinker, Morse Code SOS Flasher Using Millis with Switch | Arduino. Available at: [https://www.youtube.com/watch?v=WujRf5Dha7w&t=357s](https://www.youtube.com/watch?v=WujRf5Dha7w\&t=357s)

