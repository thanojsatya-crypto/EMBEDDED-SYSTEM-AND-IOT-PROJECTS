// Task 04 Capstone: Complete IoT System (ESP32 Firmware)
// - Secrets kept out of firmware via gitignored secrets.h (with safe fallback for Wokwi).
// - Power & reliability: WiFi modem sleep, HTTP timeouts, offline ring buffer,
//   and optional ESP32 deep-sleep mode for battery deployments.
// - Transport: Publishes JSON telemetry with X-API-Key header over WiFi HTTP POST.

#include <WiFi.h>
#include <HTTPClient.h>

#if __has_include("secrets.h")
  #include "secrets.h"
#else
  // Non-sensitive public Wokwi sandbox defaults when secrets.h is not present
  #define WIFI_SSID  "Wokwi-GUEST"
  #define WIFI_PASS  ""
  #define INGEST_URL "http://httpbin.org/post"
  #define DEVICE_ID  "esp32-node-01"
  #define API_KEY    "demo-wokwi-key"
#endif

// Set to true for battery-powered field deployment (sleeps between samples)
#define USE_DEEP_SLEEP false
const uint64_t DEEP_SLEEP_US = 10ULL * 1000000ULL; // 10 seconds

const int POT_PIN = 34;      // ADC1 (safe with WiFi)
const int STATUS_LED = 13;   // Green LED indicates connected & healthy
const int ALERT_LED = 12;    // Red LED indicates voltage > threshold

const float ALERT_THRESHOLD_V = 2.50;
const unsigned long SAMPLE_INTERVAL_MS = 3000;
const unsigned long RECONNECT_INTERVAL_MS = 4000;
const int BUFFER_CAP = 16;

struct Telemetry {
  unsigned long seq;
  unsigned long uptimeMs;
  int raw;
  float voltage;
  int rssi;
  bool alert;
};

Telemetry buffer[BUFFER_CAP];
int head = 0, tail = 0, count = 0;
unsigned long seqCounter = 1;
unsigned long lastSampleMs = 0;
unsigned long lastReconnectMs = 0;

void enqueue(const Telemetry& t) {
  if (count == BUFFER_CAP) {
    tail = (tail + 1) % BUFFER_CAP;
    count--;
  }
  buffer[head] = t;
  head = (head + 1) % BUFFER_CAP;
  count++;
}

bool publishTelemetry(const Telemetry& t) {
  HTTPClient http;
  http.begin(INGEST_URL);
  http.addHeader("Content-Type", "application/json");
  http.addHeader("X-API-Key", API_KEY);
  http.setTimeout(4000);

  String json = String("{\"device_id\":\"") + DEVICE_ID +
                "\",\"seq\":" + t.seq +
                ",\"uptime_ms\":" + t.uptimeMs +
                ",\"raw\":" + t.raw +
                ",\"voltage\":" + String(t.voltage, 2) +
                ",\"rssi\":" + t.rssi +
                ",\"alert\":" + (t.alert ? "true" : "false") + "}";

  int code = http.POST(json);
  http.end();

  if (code > 0 && code < 300) {
    Serial.print("[TELEMETRY HTTP ");
    Serial.print(code);
    Serial.print("] ");
    Serial.println(json);
    return true;
  }
  Serial.print("[TELEMETRY ERR] code=");
  Serial.println(code);
  return false;
}

void ensureWiFi() {
  if (WiFi.status() == WL_CONNECTED) {
    digitalWrite(STATUS_LED, HIGH);
    return;
  }
  digitalWrite(STATUS_LED, LOW);
  unsigned long now = millis();
  if (now - lastReconnectMs >= RECONNECT_INTERVAL_MS) {
    lastReconnectMs = now;
    Serial.println("[NET] Reconnecting WiFi...");
    WiFi.begin(WIFI_SSID, WIFI_PASS);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(STATUS_LED, OUTPUT);
  pinMode(ALERT_LED, OUTPUT);
  digitalWrite(STATUS_LED, LOW);
  digitalWrite(ALERT_LED, LOW);

  WiFi.mode(WIFI_STA);
  WiFi.setSleep(true); // Enable WiFi modem sleep for power efficiency
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.println("Task 04 Capstone started: Device -> Transport -> Dashboard");
}

void loop() {
  ensureWiFi();
  unsigned long now = millis();

  if (now - lastSampleMs >= SAMPLE_INTERVAL_MS) {
    lastSampleMs = now;
    int raw = analogRead(POT_PIN);
    float voltage = (raw / 4095.0f) * 3.3f;
    bool alert = voltage >= ALERT_THRESHOLD_V;
    digitalWrite(ALERT_LED, alert ? HIGH : LOW);

    int rssi = (WiFi.status() == WL_CONNECTED) ? WiFi.RSSI() : -100;
    Telemetry t = { seqCounter++, now, raw, voltage, rssi, alert };
    enqueue(t);

    Serial.print("[SAMPLE] seq=");
    Serial.print(t.seq);
    Serial.print(" voltage=");
    Serial.print(t.voltage, 2);
    Serial.print("V alert=");
    Serial.print(alert ? "YES" : "NO");
    Serial.print(" buffered=");
    Serial.println(count);
  }

  if (WiFi.status() == WL_CONNECTED && count > 0) {
    if (publishTelemetry(buffer[tail])) {
      tail = (tail + 1) % BUFFER_CAP;
      count--;
      if (USE_DEEP_SLEEP && count == 0) {
        Serial.println("[POWER] Entering deep sleep...");
        esp_sleep_enable_timer_wakeup(DEEP_SLEEP_US);
        esp_deep_sleep_start();
      }
    }
  }
}
