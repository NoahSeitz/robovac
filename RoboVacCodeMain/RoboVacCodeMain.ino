#include "config.h"
#include "limitSwitches.h"
#include "gyro.h"
#include "motors.h"
#include "encoders.h" 
#include "ir.h"
#include "driveFunctions.h"
#include "pid.h"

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
  Serial.println(getGyroHeading());
  //pDrive(8,120,0);
  //pTurn(90);
  //Serial.println(encoderLeft());
  //driveStraight(120,0);
  //if (readIR() == 0){
  //  driveForward(100);
  //}
  //else{
  //driveMotorA(-100,0);
  //  driveMotorB(0,0);
  //}

  delay(200);
}