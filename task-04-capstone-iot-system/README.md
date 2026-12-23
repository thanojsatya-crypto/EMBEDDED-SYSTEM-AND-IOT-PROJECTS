# Capstone: Complete IoT System (ESP32 + Transport + Dashboard)

**Task 04 (Embedded Systems & IoT)** — End-to-end IoT pipeline from an **ESP32** sensor node over **WiFi HTTP** to a **web dashboard**, with power/reliability safeguards and secrets kept out of firmware.

## System Diagram

![System Diagram](system-diagram.svg)

## Wokwi Simulation

![Wokwi Simulation](wokwi-simulation.png)

## Key Requirements Addressed
- **Device, Transport & Dashboard:**
  - **Device ([`sketch.ino`](sketch.ino)):** Samples an analog sensor (`GPIO 34`), drives Status (`GPIO 13`) and Alert (`GPIO 12`) LEDs, and formats JSON telemetry.
  - **Transport:** Publishes JSON over WiFi (`HTTP POST` with `X-API-Key` header) to `INGEST_URL`.
  - **Dashboard ([`dashboard/index.html`](dashboard/index.html)):** Self-contained web UI displaying live voltage, ADC raw value, RSSI, alert status, and a real-time voltage chart.
- **Power & Reliability:**
  - Enables `WiFi.setSleep(true)` (modem sleep) and supports optional `USE_DEEP_SLEEP` (`esp_deep_sleep_start()`) for battery-powered deployments.
  - Uses non-blocking WiFi reconnect intervals, a 4-second HTTP timeout, and a 16-entry circular buffer so readings are never lost during brief outages.
- **Secrets Kept Out of Firmware:**
  - Credentials (`WIFI_SSID`, `WIFI_PASS`, `API_KEY`, `INGEST_URL`) live in `secrets.h`, which is **gitignored** (see root `.gitignore`).
  - Copy [`secrets.h.example`](secrets.h.example) to `secrets.h` locally before flashing.

## How to Run
1. **Firmware (Wokwi):** Open [wokwi.com/projects/new/esp32](https://wokwi.com/projects/new/esp32), paste [`sketch.ino`](sketch.ino) and [`diagram.json`](diagram.json), and click **Start the simulation**.
2. **Dashboard:** Open [`dashboard/index.html`](dashboard/index.html) in any browser to view the live demo stream or paste JSON lines from the Wokwi Serial Monitor.
