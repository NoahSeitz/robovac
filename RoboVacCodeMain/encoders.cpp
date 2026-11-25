
#include <Arduino.h>
#include "encoders.h"
#include "config.h"

static volatile long leftCount = 0;
static volatile long rightCount = 0;

// Interrupt Service Routine for the left encoder
void IRAM_ATTR isrLeft() {
  if (digitalRead(pinEncoder1One) == digitalRead(pinEncoder2One)) {
    leftCount++;
  } else {
    leftCount--;
  }
}

// Interrupt Service Routine for the right encoder
void IRAM_ATTR isrRight() {
  if (digitalRead(pinEncoder1Two) == digitalRead(pinEncoder2Two)) {
    rightCount++;
  } else {
    rightCount--;
  }
}

void encodersBegin() {
  // Configure encoder pins
  pinMode(pinEncoder1One, INPUT_PULLUP);
  pinMode(pinEncoder2One, INPUT_PULLUP);
  pinMode(pinEncoder1Two, INPUT_PULLUP);
  pinMode(pinEncoder2Two, INPUT_PULLUP);

  // Attach interrupts
  attachInterrupt(
    digitalPinToInterrupt(pinEncoder1One),
    isrLeft,
    CHANGE
  );

  attachInterrupt(
    digitalPinToInterrupt(pinEncoder1Two),
    isrRight,
    CHANGE
  );
}

long encoderLeft() {
  return leftCount;
}

long encoderRight() {
  return rightCount;
}

void encodersReset() {
  noInterrupts();
  leftCount = 0;
  rightCount = 0;
  interrupts();
}

double tickToInch(double ticks){
  return ticks*((1*PI)/730);
}