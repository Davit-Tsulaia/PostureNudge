// Posture reminder - XIAO MG24 Sense (Silicon Labs Arduino core)
// UNTESTED first draft: flash, open Serial Plotter (115200) and tune the constants.
// Idea: measure the angle between "gravity now" and "gravity at good posture".
// If it stays above BAD_ANGLE for BAD_HOLD_MS -> vibrate once for BUZZ_MS (reminder only).
// Pins match the add-on PCB: D10 = motor driver, D9 = calibrate button (to GND).

#include <Wire.h>
#include <LSM6DS3.h>

LSM6DS3 imu(I2C_MODE, 0x6A);

constexpr uint8_t PIN_MOTOR  = D10;   // D10_MOSI on the add-on (motor driver)
constexpr uint8_t PIN_BUTTON = D9;    // D9_MISO on the add-on (button to GND)

constexpr float BAD_ANGLE_DEG  = 20.0f;   // placeholder: tune
constexpr float GOOD_ANGLE_DEG = 12.0f;   // hysteresis: back to "good" below this
constexpr unsigned long BAD_HOLD_MS = 8000;    // 5-10 s before reminding
constexpr unsigned long BUZZ_MS     = 1500;    // 1-2 s vibration
constexpr unsigned long COOLDOWN_MS = 30000;   // minimum time between reminders
constexpr unsigned long SAMPLE_MS   = 50;
constexpr float ALPHA = 0.1f;                  // low-pass filter strength

float fx, fy, fz;          // filtered acceleration (g)
float rx, ry, rz;          // reference = good posture
bool isBad = false;
bool hasBuzzed = false;
bool motorOn = false;
unsigned long badSince = 0, lastBuzz = 0, motorOffAt = 0, lastSample = 0;

void readAccel(float &x, float &y, float &z) {
  x = imu.readFloatAccelX();
  y = imu.readFloatAccelY();
  z = imu.readFloatAccelZ();
}

void calibrate() {
  // average 20 samples while the user sits/stands straight
  float sx = 0, sy = 0, sz = 0;
  for (int i = 0; i < 20; i++) {
    float x, y, z;
    readAccel(x, y, z);
    sx += x; sy += y; sz += z;
    delay(20);
  }
  rx = fx = sx / 20; ry = fy = sy / 20; rz = fz = sz / 20;
  isBad = false;
  hasBuzzed = false;
  // short confirmation buzz
  digitalWrite(PIN_MOTOR, HIGH); delay(150); digitalWrite(PIN_MOTOR, LOW);
}

float angleToReferenceDeg() {
  float dot = fx * rx + fy * ry + fz * rz;
  float n1 = sqrtf(fx * fx + fy * fy + fz * fz);
  float n2 = sqrtf(rx * rx + ry * ry + rz * rz);
  if (n1 < 0.01f || n2 < 0.01f) return 0;
  float c = dot / (n1 * n2);
  if (c > 1) c = 1;
  if (c < -1) c = -1;
  return acosf(c) * 180.0f / PI;
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_MOTOR, OUTPUT);
  digitalWrite(PIN_MOTOR, LOW);
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH);   // active-low: off

  pinMode(PD5, OUTPUT);
  digitalWrite(PD5, HIGH);           // IMU power on
  delay(100);
  if (imu.begin() != 0) {
    Serial.println("IMU error");
    while (true) { digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN)); delay(100); }
  }

  // 5 s to sit straight, LED on during countdown, then calibrate
  digitalWrite(LED_BUILTIN, LOW);
  delay(5000);
  digitalWrite(LED_BUILTIN, HIGH);
  calibrate();
}

void loop() {
  unsigned long now = millis();

  // stop the motor when time is up (non-blocking)
  if (motorOn && (long)(now - motorOffAt) >= 0) {
    digitalWrite(PIN_MOTOR, LOW);
    motorOn = false;
  }

  if (now - lastSample < SAMPLE_MS) return;
  lastSample = now;

  float x, y, z;
  readAccel(x, y, z);
  fx += ALPHA * (x - fx);
  fy += ALPHA * (y - fy);
  fz += ALPHA * (z - fz);

  if (digitalRead(PIN_BUTTON) == LOW) {   // press = "this is my good posture"
    calibrate();
    return;
  }

  float angle = angleToReferenceDeg();

  if (!isBad && angle > BAD_ANGLE_DEG) {
    isBad = true;
    badSince = now;
  } else if (isBad && angle < GOOD_ANGLE_DEG) {
    isBad = false;
  }

  if (isBad && !motorOn && (now - badSince >= BAD_HOLD_MS) &&
      (!hasBuzzed || now - lastBuzz >= COOLDOWN_MS)) {
    digitalWrite(PIN_MOTOR, HIGH);
    motorOn = true;
    motorOffAt = now + BUZZ_MS;
    lastBuzz = now;
    hasBuzzed = true;
  }

  Serial.print("angle_deg:"); Serial.print(angle, 1);
  Serial.print("\tbad:"); Serial.print(isBad ? 30 : 0);
  Serial.print("\tmotor:"); Serial.println(motorOn ? 40 : 0);
}
