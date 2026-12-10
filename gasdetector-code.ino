/*
  Industrial Gas Leak Detection & Automated Emergency Shutdown (ESD) System
  Board : Arduino UNO
  Author: Golda Stephe G S
*/

#include <Servo.h>

// PINS
const int GAS_PIN    = A0;
const int VIB_PIN    = A3;
const int BUZZER_PIN = 9;
const int LED_PIN    = 5;
const int SERVO_PIN  = 13;
const int RELAY_PIN  = 7;

// SETTINGS
const int GAS_DANGER = 400;   // gas value that triggers shutdown (0-1023)
const int VIB_LIMIT  = 300;   // vibration swing that triggers a warning
const int VALVE_OPEN_ANGLE   = 0;
const int VALVE_CLOSED_ANGLE = 90;
const unsigned long WARMUP_MS = 20000; // MQ-2 needs warm-up

Servo valve;
bool shutdownActive = false;

// average 10 readings to reduce noise
int readGas() {
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(GAS_PIN);
    delay(5);
  }
  return sum / 10;
}

// vibration = difference between highest and lowest reading
int readVibration() {
  int hi = 0, lo = 1023;
  for (int i = 0; i < 30; i++) {
    int v = analogRead(VIB_PIN);
    if (v > hi) hi = v;
    if (v < lo) lo = v;
    delay(2);
  }
  return hi - lo;
}

void setup() {
  Serial.begin(9600);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH);   // most relay modules are active-LOW: HIGH = off

  valve.attach(SERVO_PIN);
  valve.write(VALVE_OPEN_ANGLE);

  Serial.println("Warming up MQ-2 sensor (20 s)...");
  unsigned long start = millis();
  while (millis() - start < WARMUP_MS) {
    digitalWrite(LED_PIN, !digitalRead(LED_PIN)); // blink while warming up
    delay(500);
  }
  digitalWrite(LED_PIN, LOW);
  Serial.println("System ready. Monitoring...");
}

void triggerShutdown() {
  shutdownActive = true;
  valve.write(VALVE_CLOSED_ANGLE);     // close gas valve
  digitalWrite(RELAY_PIN, LOW);        // energise relay (external valve)
  Serial.println("!!! GAS LEAK - VALVE CLOSED !!!");
}

void loop() {
  int gas = readGas();
  int vib = readVibration();

  Serial.print("Gas: ");
  Serial.print(gas);
  Serial.print("  Vibration: ");
  Serial.println(vib);

  // 1) Gas leak -> emergency shutdown (stays latched for safety)
  if (gas >= GAS_DANGER && !shutdownActive) {
    triggerShutdown();
  }

  if (shutdownActive) {
    // continuous alarm
    tone(BUZZER_PIN, 2000);
    digitalWrite(LED_PIN, HIGH);
    delay(300);
    noTone(BUZZER_PIN);
    digitalWrite(LED_PIN, LOW);
    delay(300);
    // To reopen the valve: fix the leak, then press the Arduino RESET button.
    return;
  }

  // 2) Vibration warning (does not close the valve)
  if (vib >= VIB_LIMIT) {
    Serial.println("Warning: abnormal vibration detected");
    tone(BUZZER_PIN, 1000, 150);
    digitalWrite(LED_PIN, HIGH);
    delay(150);
    digitalWrite(LED_PIN, LOW);
  }
  delay(200);
}
