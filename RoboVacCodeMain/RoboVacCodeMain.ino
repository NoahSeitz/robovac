#include "config.h"
#include "limitSwitches.h"
#include "gyro.h"
#include "motors.h"
#include "encoders.h" 
#include "ir.h"

double lastPrint = 0;
double printInterval = 250; // ms

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("Starting ESP32");

  encodersBegin();

  Serial.println("Encoders initialized");

  limitConfig();

  Serial.println("Limits initialized");

  gyroConfig();

  Serial.println("Gyro initialized");

  motorConfig();

  Serial.println("Motors initialized");

  irConfig();

  Serial.println("IR initialized");
}

void loop() {
  if (readLimit(pinLimitOne) == 0){
    Serial.print("BetterMessage");
  }

  if (readLimit(pinLimitTwo) == 0){
    Serial.print("BetterMessage2");
  }

  Serial.print(readIR());

  startFan();
  driveMotorA(100, 1);
  driveMotorB(100, 0);

  if (millis() - lastPrint >= printInterval) {
    lastPrint = millis();
    
    Serial.print("Heading: ");
    Serial.print(getGyroHeading());
    Serial.print(" | Left Encoder: ");
    Serial.print(encoderLeft());
    Serial.print(" | Right Encoder: ");
    Serial.println(encoderRight());
  }

  delay(250);
}