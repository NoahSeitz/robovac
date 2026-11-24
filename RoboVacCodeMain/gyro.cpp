#include <Arduino.h>
#include <Wire.h>
#include "gyro.h"
#include "config.h"

const int MPU = 0x68;
static float gzBias = 0;        // gyro offset (deg/s)
static float heading = 0;       // degrees, 0 at startup
static unsigned long lastTime = 0;

// Helper to combine high and low bytes
int16_t read16() {
  int16_t hi = Wire.read();
  int16_t lo = Wire.read();
  return (hi << 8) | lo;
}

// Reads raw Z-axis rotation speed in deg/s
float readGyroZ() {
  Wire.beginTransmission(MPU);
  Wire.write(0x47);                    // gyro Z high byte register
  Wire.endTransmission(false);
  Wire.requestFrom(MPU, 2);
  return read16() / 131.0;             // convert to deg/s
}

void gyroConfig() {
  Wire.begin(pinGyroSDA, pinGyroSCL);
  Wire.beginTransmission(MPU);
  Wire.write(0x6B);                    // wake up register
  Wire.write(0);
  Wire.endTransmission();
  delay(100);

  Serial.println("Keep still, calibrating...");
  const int N = 500;
  float sum = 0;
  for (int i = 0; i < N; i++) {
    sum += readGyroZ();
    delay(4);
  }
  gzBias = sum / N;
  heading = 0;
  lastTime = micros();
  Serial.println("Ready");
}

float getGyroHeading() {
  float gz = readGyroZ() - gzBias;

  // DEADZONE: If rotation speed is tiny, treat it as absolute zero
  if (abs(gz) < 0.4) {  // Adjust 0.4 up or down if it's too sensitive or sluggish
    gz = 0;
  }

  unsigned long now = micros();
  float dt = (now - lastTime) / 1000000.0;
  lastTime = now;

  heading += gz * dt;
  return heading;
}