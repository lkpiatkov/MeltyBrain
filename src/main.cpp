#include <Arduino.h>

// Phase 2 - H3LIS331 accelerometer bench test
// Board: Arduino Micro
// Wiring: Breakout VIN -> 5V (or 3.3V for testing), GND -> GND, SDA -> pin 2, SCL -> pin 3

#include <Wire.h>
#include <Adafruit_H3LIS331.h>
#include <Adafruit_Sensor.h>

Adafruit_H3LIS331 lis;

const float G = 9.80665;

// Lists every I2C device that answers. H3LIS331 should be 0x18 (or 0x19).
void scanI2C() {
  Serial.print(F("I2C scan: "));
  uint8_t found = 0;
  for (uint8_t addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.print(F("0x"));
      if (addr < 16) Serial.print('0');
      Serial.print(addr, HEX);
      Serial.print(' ');
      found++;
    }
  }
  if (!found) Serial.print(F("nothing found - check wiring/power"));
  Serial.println();
}

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 4000) {}  // Micro: wait for USB serial monitor
  Wire.begin();

  // Keep retrying so the message is never missed
  while (!lis.begin_I2C()) {
    Serial.println(F("H3LIS331 not found - check SDA=pin 2, SCL=pin 3, VIN, GND"));
    scanI2C();
    delay(1000);
  }
  Serial.println(F("H3LIS331 found"));

  // Bench: smallest range for best resolution.
  // In the bot we'll pick 200 G or 400 G based on max RPM and mounting radius.
  lis.setRange(H3LIS331_RANGE_100_G);
  lis.setDataRate(LIS331_DATARATE_1000_HZ);
}

void loop() {
  float sx = 0, sy = 0, sz = 0;
  const int N = 50;
  for (int i = 0; i < N; i++) {
    sensors_event_t e;
    lis.getEvent(&e);
    sx += e.acceleration.x; sy += e.acceleration.y; sz += e.acceleration.z;
    delay(2);
  }
  Serial.print(F("avg  X: "));  Serial.print(sx / N / G, 2);
  Serial.print(F(" g\tY: "));   Serial.print(sy / N / G, 2);
  Serial.print(F(" g\tZ: "));   Serial.print(sz / N / G, 2);
  Serial.println(F(" g"));
}