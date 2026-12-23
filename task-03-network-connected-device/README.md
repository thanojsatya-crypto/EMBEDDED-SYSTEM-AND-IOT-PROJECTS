# Network-Connected Device — ESP32 WiFi Publisher + Offline Buffer (Wokwi)

**Task 03 (Embedded Systems & IoT)** — Samples an analog sensor (potentiometer on `GPIO 34`) every 2 seconds, publishes JSON telemetry over WiFi (`HTTP POST` to `http://httpbin.org/post`), automatically reconnects on network drops, and buffers readings in a circular queue while offline.

## Key Features
- **WiFi Publishing:** Connects to `Wokwi-GUEST` and sends JSON payloads (`seq`, `uptime_ms`, `pot_raw`, `voltage`) via `HTTPClient`.
- **Reconnect Logic:** `ensureWiFi()` monitors `WiFi.status()` and retries every 3 seconds without blocking sensor sampling.
- **Offline Ring Buffer:** A 20-entry circular queue (`ringBuffer`) stores readings whenever WiFi is disconnected (or when the **Offline Slide Switch** on `GPIO 14` is toggled), then flushes them in order once reconnected.

## Wiring Diagram

![Wiring Diagram](wiring-diagram.svg)

## Wokwi Simulation & Evidence of Delivery

![Wokwi Simulation](wokwi-simulation.png)

### Serial Monitor Output (Verified in Wokwi)
```text
Task 03 started: ESP32 WiFi + Offline Ring Buffer
[SAMPLE] seq=1 raw=0 (0.00V) | buffered=1
[NET] Simulated offline switch ON -> WiFi disconnected
[SAMPLE] seq=2 raw=0 (0.00V) | buffered=2
[NET] WiFi disconnected, attempting reconnect...
[HTTP 200] Delivered seq=1 payload={"seq":1,"uptime_ms":2000,"pot_raw":0,"voltage":0.00}
[SAMPLE] seq=3 raw=0 (0.00V) | buffered=2
[HTTP 200] Delivered seq=2 payload={"seq":2,"uptime_ms":4000,"pot_raw":0,"voltage":0.00}
[HTTP 200] Delivered seq=3 payload={"seq":3,"uptime_ms":6489,"pot_raw":0,"voltage":0.00}
```

| Component | Pin | ESP32 Pin |
|---|---|---|
| Potentiometer | `VCC` / `SIG` / `GND` | `3V3` / `GPIO34` / `GND` |
| WiFi Status LED (220 Ω) | Anode / Cathode | `GPIO13` / `GND` |
| Offline Simulation Switch | `Pin 2` / `Pin 1` | `GPIO14` / `GND` |

## How to Run in Wokwi
1. Open [wokwi.com/projects/new/esp32](https://wokwi.com/projects/new/esp32).
2. Paste [`sketch.ino`](sketch.ino) into `sketch.ino` and [`diagram.json`](diagram.json) into `diagram.json`.
3. Click **Start the simulation**.
4. Watch the Serial Monitor for `[HTTP 200] Delivered seq=...` confirming data arrival at `httpbin.org/post`.
5. Toggle the **Slide Switch** to simulate a network drop: readings buffer (`buffered=1, 2, ...`), and toggling it back reconnects WiFi and flushes all buffered readings.
