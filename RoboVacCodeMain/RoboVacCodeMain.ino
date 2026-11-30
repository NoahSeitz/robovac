#include "config.h"
#include "limitSwitches.h"
#include "gyro.h"
#include "motors.h"
#include "encoders.h"
#include "ir.h"
#include "driveFunctions.h"
#include "pid.h"

double lastPrint = 0;
double printInterval = 250;  // ms

void setup() {
  Serial.begin(115200);
  delay(1000);

  randomSeed(esp_random());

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

double normalizeAngle(double angle) {
  while (angle < 0) angle += 360;
  while (angle >= 360) angle -= 360;
  return angle;
}

bool turning = false;
double turnTo = 0;
double currentHeading = 0;
bool startingDrive = true;

void loop() {
  Serial.println(readLimitLeft());
  startFan();
  if (startingDrive == true) {
  currentHeading = convertHeading();
  }
  if (readIR() == 3 || (readLimitLeft() == 0 && readLimitRight())) {
   while (true) {
      driveBackwards(120);
      delay(500);
      break;
    }
    turnTo = normalizeAngle(currentHeading - random(45, 315));
    turnToHeading(turnTo);
    currentHeading = convertHeading();
    startingDrive = true;
  }
  else if (readIR() == 1 || readLimitLeft() == 0) {
    while (true) {
      driveBackwards(120);
      delay(500);
      break;
    }
    turnTo = normalizeAngle(currentHeading - random(60, 130));
    turnToHeading(turnTo);
    currentHeading = convertHeading();
    startingDrive = true;
  } 
  else if (readIR() == 2 || readLimitRight() == 0) {
    while (true) {
      driveBackwards(120);
      delay(500);
      break;
    }
    turnTo = normalizeAngle(currentHeading + random(60, 130));
    turnToHeading(turnTo);
    currentHeading = convertHeading();
    startingDrive = true;
  } 
  else if (readIR() == 0) {
    driveStraight(255, currentHeading);
    startingDrive = false;
  } 
  delay(100);
}