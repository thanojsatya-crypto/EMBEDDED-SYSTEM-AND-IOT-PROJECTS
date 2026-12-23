// Task 03: Network-Connected Device (ESP32 + WiFi + Offline Ring Buffer)
// - Reads a potentiometer on GPIO 34 (ADC1) every 2 seconds (non-blocking).
// - Publishes JSON readings over WiFi (HTTP POST to httpbin.org/post).
// - Includes automatic WiFi reconnect logic with retry backoff.
// - Buffers readings in a circular queue when offline (or when the
//   simulated-offline slide switch on GPIO 14 is active) and flushes them
//   in order once reconnected.

#include <WiFi.h>
#include <HTTPClient.h>

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASS = "";
const char* SERVER_URL = "http://httpbin.org/post";

const int POT_PIN = 34;       // ADC1 pin (safe to use alongside WiFi)
const int WIFI_LED_PIN = 13;  // Green LED indicates WiFi connected
const int OFFLINE_SW_PIN = 14; // Slide switch to GND simulates network drop

const unsigned long SAMPLE_INTERVAL_MS = 2000;
const unsigned long RECONNECT_INTERVAL_MS = 3000;
const int BUFFER_CAPACITY = 20;

struct Reading {
  unsigned long seq;
  unsigned long uptimeMs;
  int rawValue;
  float voltage;
};

Reading ringBuffer[BUFFER_CAPACITY];
int bufHead = 0;
int bufTail = 0;
int bufCount = 0;

unsigned long nextSeq = 1;
unsigned long lastSampleMs = 0;
unsigned long lastReconnectAttemptMs = 0;

bool enqueueReading(const Reading& r) {
  if (bufCount == BUFFER_CAPACITY) {
    // Overwrite oldest reading when full
    bufTail = (bufTail + 1) % BUFFER_CAPACITY;
    bufCount--;
  }
  ringBuffer[bufHead] = r;
  bufHead = (bufHead + 1) % BUFFER_CAPACITY;
  bufCount++;
  return true;
}

bool peekReading(Reading& out) {
  if (bufCount == 0) return false;
  out = ringBuffer[bufTail];
  return true;
}

void popReading() {
  if (bufCount == 0) return;
  bufTail = (bufTail + 1) % BUFFER_CAPACITY;
  bufCount--;
}

bool publishReading(const Reading& r) {
  HTTPClient http;
  http.begin(SERVER_URL);
  http.addHeader("Content-Type", "application/json");
  http.setTimeout(4000);

  String payload = "{\"seq\":" + String(r.seq) +
                   ",\"uptime_ms\":" + String(r.uptimeMs) +
                   ",\"pot_raw\":" + String(r.rawValue) +
                   ",\"voltage\":" + String(r.voltage, 2) + "}";

  int httpCode = http.POST(payload);
  if (httpCode > 0 && httpCode < 300) {
    Serial.print("[HTTP ");
    Serial.print(httpCode);
    Serial.print("] Delivered seq=");
    Serial.print(r.seq);
    Serial.print(" payload=");
    Serial.println(payload);
    http.end();
    return true;
  } else {
    Serial.print("[HTTP ERROR] code=");
    Serial.print(httpCode);
    Serial.print(" for seq=");
    Serial.println(r.seq);
    http.end();
    return false;
  }
}

void ensureWiFi(bool simulatedOffline) {
  if (simulatedOffline) {
    if (WiFi.status() == WL_CONNECTED) {
      WiFi.disconnect();
      Serial.println("[NET] Simulated offline switch ON -> WiFi disconnected");
    }
    digitalWrite(WIFI_LED_PIN, LOW);
    return;
  }

  if (WiFi.status() == WL_CONNECTED) {
    digitalWrite(WIFI_LED_PIN, HIGH);
    return;
  }

  digitalWrite(WIFI_LED_PIN, LOW);
  unsigned long now = millis();
  if (now - lastReconnectAttemptMs >= RECONNECT_INTERVAL_MS) {
    lastReconnectAttemptMs = now;
    Serial.println("[NET] WiFi disconnected, attempting reconnect...");
    WiFi.begin(WIFI_SSID, WIFI_PASS);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(WIFI_LED_PIN, OUTPUT);
  pinMode(OFFLINE_SW_PIN, INPUT_PULLUP);
  digitalWrite(WIFI_LED_PIN, LOW);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.println("Task 03 started: ESP32 WiFi + Offline Ring Buffer");
}

void loop() {
  bool simulatedOffline = (digitalRead(OFFLINE_SW_PIN) == LOW);
  ensureWiFi(simulatedOffline);

  unsigned long now = millis();

  // 1. Sample sensor at a steady interval and buffer it
  if (now - lastSampleMs >= SAMPLE_INTERVAL_MS) {
    lastSampleMs = now;

    int raw = analogRead(POT_PIN);
    float voltage = (raw / 4095.0f) * 3.3f;
    Reading r = { nextSeq++, now, raw, voltage };
    enqueueReading(r);

    Serial.print("[SAMPLE] seq=");
    Serial.print(r.seq);
    Serial.print(" raw=");
    Serial.print(r.rawValue);
    Serial.print(" (");
    Serial.print(r.voltage, 2);
    Serial.print("V) | buffered=");
    Serial.println(bufCount);
  }

  // 2. If online and buffer has data, flush oldest reading first
  if (!simulatedOffline && WiFi.status() == WL_CONNECTED && bufCount > 0) {
    Reading nextToSend;
    if (peekReading(nextToSend)) {
      if (publishReading(nextToSend)) {
        popReading();
      }
    }
  }
}
