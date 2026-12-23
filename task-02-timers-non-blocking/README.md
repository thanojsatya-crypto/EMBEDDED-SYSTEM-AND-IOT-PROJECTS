# Timers and Non-Blocking Code (Wokwi)

**Task 02 (Embedded Systems & IoT)** — Demonstrates a fully non-blocking Arduino Uno loop with **zero `delay()` calls**, combining a **Timer1 hardware interrupt** and a **`millis()` scheduler** running two tasks at different rates.

## Architecture & Why Non-Blocking Matters
- **Why avoid `delay()`?** `delay()` halts the CPU, preventing the microcontroller from reading inputs or updating other outputs while waiting.
- **Task 1 — Hardware Timer1 Interrupt (`500 ms` / 2 Hz):** Configured in CTC mode (`OCR1A = 7812`, `1024` prescaler). `ISR(TIMER1_COMPA_vect)` toggles the **Red LED (`D13`)** at a hardware-accurate 500 ms interval and sets a `volatile` flag so `loop()` handles Serial logging safely outside the ISR.
- **Task 2 — `millis()` Scheduler (`150 ms`):** Polls the **Potentiometer (`A0`)** every 150 ms without blocking and updates the **Green LED (`D11` PWM)** brightness smoothly.

## Components
- **Microcontroller:** Arduino Uno
- **Task 1 Output:** Red LED + 220 Ω resistor (`D13`)
- **Task 2 Input & Output:** Potentiometer (`A0`) + Green LED + 220 Ω resistor (`D11` PWM)

## Wiring Diagram

![Wiring Diagram](wiring-diagram.svg)

## Wokwi Simulation

![Wokwi Simulation](wokwi-simulation.png)

## How to Run in Wokwi
1. Open [wokwi.com/projects/new/arduino-uno](https://wokwi.com/projects/new/arduino-uno).
2. Paste [`sketch.ino`](sketch.ino) into the `sketch.ino` tab and [`diagram.json`](diagram.json) into the `diagram.json` tab.
3. Click **Start the simulation**.
4. Observe the **Red LED** blinking steadily every 500 ms while turning the **Potentiometer** updates the **Green LED** brightness every 150 ms with no stutter or blocking.
