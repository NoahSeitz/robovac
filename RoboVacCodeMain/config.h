#pragma once 
#include <Arduino.h>

//Config for pins for ESP32

//Limit switches
const int pinLimitOne = 13;
const int pinLimitTwo = 20;

//Gyro 
const int pinGyroSCL = 8;
const int pinGyroSDA = 18;

//Motor controllers 
const int pinSTBYOne = 35;
const int pinPWMAOne = 38;
const int pinAIN1One = 36;
const int pinAIN2One = 37;
const int pinPWMBOne = 48;
const int pinBIN1One = 0;
const int pinBIN2One = 45;

const int pinSTBYTwo = 10;
const int pinPWMBTwo = 3;
const int pinBIN1Two = 9;
const int pinBIN2Two = 46;

//Motor encoders
const int pinEncoder1One = 21;
const int pinEncoder2One = 47;
const int pinEncoder1Two = 11;
const int pinEncoder2Two = 12;

//IR Sensors
const int pinIRDOLeft = 19;
const int pinIRDORight = 14; 
