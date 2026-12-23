# Sensor and Actuator — Ultrasonic Distance Alert (Wokwi)

**Task 01 (Embedded Systems & IoT)** — Reads an **HC-SR04** ultrasonic distance sensor at a 200 ms interval and drives an **LED** in response when an object comes within 20 cm.

## Components
- **Microcontroller:** Arduino Uno
- **Sensor:** HC-SR04 Ultrasonic Distance Sensor
- **Actuator (Output):** Red LED + 220 Ω current-limiting resistor

## Wiring Diagram

![Wiring Diagram](wiring-diagram.svg)

| Component | Pin | Arduino Uno Pin |
|---|---|---|
| HC-SR04 | `VCC` | `5V` |
| HC-SR04 | `GND` | `GND` |
| HC-SR04 | `TRIG` | `D9` |
| HC-SR04 | `ECHO` | `D10` |
| LED (via 220 Ω resistor) | Anode (`+`) | `D13` |
| LED | Cathode (`-`) | `GND` |

## Wokwi Simulation

![Wokwi Simulation](wokwi-simulation.png)

## How to Run in Wokwi (No Hardware Required)
1. Go to [wokwi.com/projects/new/arduino-uno](https://wokwi.com/projects/new/arduino-uno).
2. Copy the contents of [`sketch.ino`](sketch.ino) into the Wokwi code editor tab.
3. Open the `diagram.json` tab in Wokwi and replace its contents with [`diagram.json`](diagram.json).
4. Click the green **Start Simulation** button.
5. Click on the **HC-SR04** sensor in the simulator and drag the distance slider:
   - **≤ 20 cm:** The red LED turns **ON**, and the Serial Monitor prints `LED: ON`.
   - **> 20 cm:** The red LED turns **OFF**, and the Serial Monitor prints `LED: OFF`.

## Design Notes
- **Sensible read interval (200 ms):** Uses non-blocking `millis()` timing rather than `delay()`, keeping the loop responsive while polling 5 times per second.
- **Echo timeout (30 ms):** `pulseIn(..., 30000)` prevents the microcontroller from hanging if no echo returns (out of range).
- **Current-limiting resistor (220 Ω):** Protects the LED and Arduino digital pin `D13`.
