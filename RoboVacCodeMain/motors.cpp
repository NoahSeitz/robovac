#include <Arduino.h>
#include "motors.h"
#include "config.h"

const int pwmFreq = 20000;
const int pwmBits = 8;

void motorConfig(){
  //Fan Motor 
  pinMode(pinSTBYTwo, OUTPUT);
  pinMode(pinBIN1Two, OUTPUT);
  pinMode(pinBIN2Two, OUTPUT);

  ledcAttach(pinPWMBTwo, pwmFreq, pwmBits);

  digitalWrite(pinSTBYTwo,HIGH);

  digitalWrite(pinBIN1Two, HIGH);
  digitalWrite(pinBIN2Two, LOW);


  //Drive Motors
  pinMode(pinSTBYOne, OUTPUT);
  pinMode(pinAIN1One, OUTPUT);
  pinMode(pinAIN2One, OUTPUT);
  pinMode(pinBIN1One, OUTPUT);
  pinMode(pinBIN2One, OUTPUT);

  ledcAttach(pinPWMAOne, pwmFreq, pwmBits);
  ledcAttach(pinPWMBOne, pwmFreq, pwmBits);

  digitalWrite(pinSTBYOne,HIGH);

  digitalWrite(pinAIN1One, HIGH);
  digitalWrite(pinAIN2One, LOW);
  digitalWrite(pinBIN1One, HIGH);
  digitalWrite(pinBIN2One, LOW);
  
}

void startFan(){
  ledcWrite(pinPWMBTwo,255);
}

void driveMotorA(int speed, int direction){
  ledcWrite(pinPWMAOne, constrain(speed,0,255));
  if (direction == 0){
    digitalWrite(pinAIN1One, HIGH);
    digitalWrite(pinAIN2One, LOW);
  }
  else{
    digitalWrite(pinAIN1One, LOW);
    digitalWrite(pinAIN2One, HIGH);
  }
}

void driveMotorB(int speed,int direction){
  ledcWrite(pinPWMBOne, constrain(speed,0,255));
  if (direction == 0){
    digitalWrite(pinBIN1One, HIGH);
    digitalWrite(pinBIN2One, LOW);
  }
  else{
    digitalWrite(pinBIN1One, LOW);
    digitalWrite(pinBIN2One, HIGH);
  }
}