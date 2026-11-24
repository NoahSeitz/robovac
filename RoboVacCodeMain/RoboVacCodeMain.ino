#include "config.h"
#include "limitSwitches.h"
#include "gyro.h"
#include "motors.h"

void setup() {
  Serial.begin(9600);
  limitConfig();
  gyroConfig();
  motorConfig();
}

void loop() {

  if (readLimit(pinLimitOne) == 0){
    Serial.print("BetterMessage");
  }

  if (readLimit(pinLimitTwo) == 0){
    Serial.print("BetterMessage2");
  }

  startFan();

  Serial.println(getGyroHeading());

  delay(250);

}
