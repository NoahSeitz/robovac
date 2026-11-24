#include <Arduino.h>
#include "motors.h"
#include "config.h"

const int pwmFreq = 20000;
const int pwmBits = 8;

void motorConfig(){
  pinMode(pinSTBYTwo, OUTPUT);
  pinMode(pinBIN1Two, OUTPUT);
  pinMode(pinBIN2Two, OUTPUT);

  ledcAttach(pinPWMBTwo, pwmFreq, pwmBits);

  digitalWrite(pinSTBYTwo,HIGH);

  digitalWrite(pinBIN1Two, HIGH);
  digitalWrite(pinBIN2Two, LOW);
}

void startFan(){
  ledcWrite(pinPWMBTwo,0);
}