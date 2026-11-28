#include <Arduino.h>
#include "odom.h"
#include "encoders.h"
#include "pid.h"
#include "config.h"

double averageTicks(){
  return (encoderLeft() + encoderRight())/2;
}

double getHeadingRadians() {
  return convertHeading() * PI / 180.0;
}

double xPos = 0;
double yPos = 0;
double lastDistance = 0;

void updateOdom() {
  double distance = tickToInch(averageTicks());
  double deltaDistance = distance - lastDistance;

  double heading = getHeadingRadians();

  xPos += deltaDistance * sin(heading);
  yPos += deltaDistance * cos(heading);

  lastDistance = distance;
}
