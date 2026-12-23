// Task 01: Sensor and Actuator (HC-SR04 Ultrasonic Sensor + LED)
// Reads distance at a 200 ms interval and turns on an LED when an object is within 20 cm.

const int TRIG_PIN = 9;
const int ECHO_PIN = 10;
const int LED_PIN = 13;

const unsigned long READ_INTERVAL_MS = 200;
const float DISTANCE_THRESHOLD_CM = 20.0;

unsigned long lastReadTime = 0;

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
}

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Timeout after 30 ms (~5 meters max range) so pulseIn doesn't stall the loop
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) {
    return -1.0; // Out of range
  }
  return (duration * 0.0343f) / 2.0f;
}

void loop() {
  unsigned long now = millis();
  if (now - lastReadTime < READ_INTERVAL_MS) {
    return;
  }
  lastReadTime = now;

  float distanceCm = readDistanceCm();

  if (distanceCm < 0) {
    Serial.println("Distance: Out of range | LED: OFF");
    digitalWrite(LED_PIN, LOW);
    return;
  }

  bool objectNear = distanceCm <= DISTANCE_THRESHOLD_CM;
  digitalWrite(LED_PIN, objectNear ? HIGH : LOW);

  Serial.print("Distance: ");
  Serial.print(distanceCm, 1);
  Serial.print(" cm | LED: ");
  Serial.println(objectNear ? "ON" : "OFF");
}
