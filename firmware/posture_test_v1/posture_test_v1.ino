#include <LSM6DS3.h>
#include <Wire.h>
#include <math.h>

LSM6DS3 imu(I2C_MODE, 0x6A);

const float LIMIT_DEG = 20.0;
const unsigned long HOLD_MS = 5000;

float baseX, baseY, baseZ;
unsigned long badSince = 0;

void readAccel(float &x, float &y, float &z) {
  x = imu.readFloatAccelX();
  y = imu.readFloatAccelY();
  z = imu.readFloatAccelZ();
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(PD5, OUTPUT);
  digitalWrite(PD5, HIGH);
  delay(300);

  if (imu.begin() != 0) {
    while (true) { Serial.println("IMU not found!"); delay(1000); }
  }

  Serial.println("Hold good posture for 3 seconds...");
  float sx = 0, sy = 0, sz = 0;
  for (int i = 0; i < 60; i++) {  // average 60 samples over 3 s
    float x, y, z; readAccel(x, y, z);
    sx += x; sy += y; sz += z;
    delay(50);
  }
  float n = sqrt(sx*sx + sy*sy + sz*sz);
  baseX = sx / n; baseY = sy / n; baseZ = sz / n;
  Serial.println("Calibrated. Go!");
}

void loop() {
  float x, y, z; readAccel(x, y, z);
  float n = sqrt(x*x + y*y + z*z);
  float dot = (x*baseX + y*baseY + z*baseZ) / n;
  dot = constrain(dot, -1.0, 1.0);
  float angle = acos(dot) * 180.0 / PI;   // degrees away from good posture

  bool bad = angle > LIMIT_DEG;
  if (!bad) badSince = 0;
  else if (badSince == 0) badSince = millis();
  bool remind = bad && millis() - badSince > HOLD_MS;

  // reminder: fast blink, otherwise LED off
  digitalWrite(LED_BUILTIN, remind && (millis() / 100) % 2 ? LOW : HIGH);

  // format for the Serial Plotter
  Serial.print("angle:"); Serial.print(angle, 1);
  Serial.print(",limit:"); Serial.print(LIMIT_DEG, 0);
  Serial.print(",remind:"); Serial.println(remind ? 40 : 0);
  delay(50);
}
