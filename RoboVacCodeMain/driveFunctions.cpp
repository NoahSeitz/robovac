#include <Arduino.h>
#include "driveFunctions.h"
#include "motors.h"
#include "config.h"

void driveForward(int x){
  driveMotorA(x, 1);
  driveMotorB(x,0);
}

void driveBackwards(int x){
  driveMotorA(x, 0);
  driveMotorB(x,1);
}