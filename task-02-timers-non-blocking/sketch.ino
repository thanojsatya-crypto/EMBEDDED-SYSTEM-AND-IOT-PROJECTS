// Task 02: Timers and Non-Blocking Code
// - Hardware Timer1 CTC interrupt (500 ms / 2 Hz) toggles the Red LED on D13.
// - Non-blocking millis() task (150 ms) reads a potentiometer on A0 and updates
//   the Green LED PWM brightness on D11.
// - Zero delay() calls anywhere in the program.

const int RED_LED_PIN = 13;
const int GREEN_LED_PIN = 11; // PWM-capable pin
const int POT_PIN = A0;

const unsigned long SENSOR_INTERVAL_MS = 150;

volatile bool timerTickFlag = false;
volatile bool redLedState = false;

unsigned long lastSensorReadMs = 0;

void setupTimer1_500ms() {
  cli(); // Disable global interrupts during timer setup
  TCCR1A = 0;
  TCCR1B = 0;
  TCNT1 = 0;

  // 16 MHz / 1024 prescaler = 15,625 ticks/sec
  // 500 ms = 0.5 s * 15,625 = 7,812.5 -> OCR1A = 7812 (0-indexed)
  OCR1A = 7812;
  TCCR1B |= (1 << WGM12);              // CTC mode
  TCCR1B |= (1 << CS12) | (1 << CS10); // 1024 prescaler
  TIMSK1 |= (1 << OCIE1A);             // Enable Timer1 Compare Match A interrupt
  sei(); // Re-enable global interrupts
}

ISR(TIMER1_COMPA_vect) {
  redLedState = !redLedState;
  digitalWrite(RED_LED_PIN, redLedState ? HIGH : LOW);
  timerTickFlag = true;
}

void setup() {
  Serial.begin(9600);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  digitalWrite(RED_LED_PIN, LOW);
  analogWrite(GREEN_LED_PIN, 0);

  setupTimer1_500ms();
  Serial.println("Task 02 started: Timer1 (500 ms) + millis() sensor loop (150 ms)");
}

void loop() {
  // Task 1: Handle Timer1 interrupt flag (500 ms hardware-timed heartbeat)
  if (timerTickFlag) {
    timerTickFlag = false;
    Serial.print("[Timer1 ISR @ 500ms] Red LED: ");
    Serial.println(redLedState ? "ON" : "OFF");
  }

  // Task 2: Non-blocking sensor read & PWM output update (150 ms)
  unsigned long now = millis();
  if (now - lastSensorReadMs >= SENSOR_INTERVAL_MS) {
    lastSensorReadMs = now;

    int rawValue = analogRead(POT_PIN);
    int pwmValue = map(rawValue, 0, 1023, 0, 255);
    analogWrite(GREEN_LED_PIN, pwmValue);

    Serial.print("[millis() @ 150ms] Pot: ");
    Serial.print(rawValue);
    Serial.print(" | Green LED PWM: ");
    Serial.println(pwmValue);
  }
}
