#include <Arduino.h>
#include "limitSwitches.h"
#include "config.h"

void limitConfig(){
  pinMode(pinLimitOne, INPUT_PULLUP);
  pinMode(pinLimitTwo, INPUT_PULLUP);
}

int readLimitRight(){
  return digitalRead(pinLimitOne);
}


int readLimitLeft(){
  return digitalRead(pinLimitTwo);
}
