#include "config.h"
#include "limitSwitches.h"

void setup() {
  Serial.begin(9600);
  limitConfig();

}

void loop() {
  if (readLimit(pinLimitOne) == 0){
    Serial.print("BetterMessage");
  }

  if (readLimit(pinLimitTwo) == 0){
    Serial.print("BetterMessage2");
  }

  delay(100);

}
