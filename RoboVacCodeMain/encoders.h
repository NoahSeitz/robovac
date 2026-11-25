#pragma once
#include <Arduino.h>

void encodersBegin();
long encoderLeft();
long encoderRight();
void encodersReset();
double tickToInch(double ticks);