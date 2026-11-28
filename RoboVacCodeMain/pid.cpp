#include <Arduino.h>
#include "pid.h"
#include "motors.h"
#include "gyro.h"
#include "encoders.h"
#include "config.h"

//For now only P will be used, if not accurate enough i & d will be added


double convertHeading(){
  
  double heading = getGyroHeading();
  if (heading < 0) {
    return heading + 360;
  } 
  else if (heading > 360) {
    return heading - 360;
  } 
  else {
    return heading;
  }
}

bool pTurn(double desiredHeading){
  double pK = 1;
  double minSpeed = 140;
  double currentHeading = convertHeading();

  double error = desiredHeading - currentHeading;
  if (error > 180)  error -= 360;
  if (error < -180) error += 360;

  if (fabs(error) < 3) {
    driveMotorA(0, 0);
    driveMotorB(0, 0);
    return true;            // arrived
  }

  double speed = fabs(error) * pK;
  if (speed < minSpeed) speed = minSpeed;
  if (speed > 255)      speed = 255;

  if (error > 0) {
    driveMotorA((int)speed, 1);
    driveMotorB((int)speed, 1);
  } else {
    driveMotorA((int)speed, 0);
    driveMotorB((int)speed, 0);
  }
  return false;             // still turning
}

void turnToHeading(double target) {
  unsigned long start = millis();
  while (!pTurn(target) && millis() - start < 4000) {
    delay(5);
  }
  driveMotorA(0, 0);
  driveMotorB(0, 0);
}

void driveStraight(int baseSpeed, double targetHeading) {
    double currentHeading = convertHeading();

    double error = targetHeading - currentHeading;
    if (error > 180) error -= 360;
    if (error < -180) error += 360;

    const double kP = 2.0;
    const int minSpeed = 50;
    const int maxCorrection = baseSpeed - minSpeed;

    double correction = error * kP;
    correction = constrain(correction, -maxCorrection, maxCorrection);

    int leftSpeed = constrain(baseSpeed + correction, minSpeed, 255);
    int rightSpeed = constrain(baseSpeed - correction, minSpeed, 255);

    driveMotorA(leftSpeed, 1);
    driveMotorB(rightSpeed, 0);
}

void pDrive(double targetDistanceInches, int baseSpeed, double targetHeading) {
  static long startLeftTicks = 0;
  static long startRightTicks = 0;
  static double lastTarget = -999.0;

  if (targetDistanceInches != lastTarget) {
    startLeftTicks = encoderLeft();
    startRightTicks = encoderRight();
    lastTarget = targetDistanceInches;
  }

  long relativeLeft = encoderLeft() - startLeftTicks;
  long relativeRight = encoderRight() - startRightTicks;
  long avgTicks = (relativeLeft + relativeRight) / 2;

  double currentDistance = tickToInch(avgTicks);
  double distanceError = targetDistanceInches - currentDistance;

  if (abs(distanceError) < 0.5) {
    driveMotorA(0, 0);
    driveMotorB(0, 0);
    lastTarget = -999.0;
    return;
  }

  double currentHeading = convertHeading();
  double headingError = targetHeading - currentHeading;

  if (headingError > 180) headingError -= 360;
  if (headingError < -180) headingError += 360;

  double kP_gyro = 2;
  double correction = headingError * kP_gyro;

  double kP_dist = 5;
  double speed = abs(distanceError) * kP_dist;

  const int minSpeed = 120;
  if (speed < minSpeed) speed = minSpeed;
  if (speed > baseSpeed) speed = baseSpeed;

  // Limit correction so neither motor stops.
  double maxCorrection = speed - minSpeed;
  correction = constrain(correction, -maxCorrection, maxCorrection);

  int leftSpeed = constrain((int)(speed + correction), minSpeed, 255);
  int rightSpeed = constrain((int)(speed - correction), minSpeed, 255);

  // Forward or backward based on distance error.
  if (distanceError > 0) {
    driveMotorA(leftSpeed, 1);
    driveMotorB(rightSpeed, 0);
  } else {
    driveMotorA(leftSpeed, 0);
    driveMotorB(rightSpeed, 1);
  }
}