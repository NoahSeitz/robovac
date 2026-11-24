#include <Arduino.h>
#include "limitSwitches.h"
#include "config.h"

void limitConfig(){
  pinMode(pinLimitOne, INPUT_PULLUP);
  pinMode(pinLimitTwo, INPUT_PULLUP);
}

int readLimit(int pin){
  return digitalRead(pin);
}

