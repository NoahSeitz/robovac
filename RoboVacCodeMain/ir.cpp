#include <Arduino.h>
#include "ir.h"
#include "config.h"

void irConfig(){
  pinMode(pinIRDORight, INPUT);
  pinMode(pinIRDOLeft, INPUT);
}

//0 means no issue
//1 mean left cliff
//2 mean both cliff
//3 mean right cliff
int readIR(){
  if (digitalRead(pinIRDORight)==0 && digitalRead(pinIRDOLeft)==0){
    return 0;
  }
  else if(digitalRead(pinIRDORight)==0 && digitalRead(pinIRDOLeft)==1){
    return 1; 
  }
  else if(digitalRead(pinIRDORight)==1 && digitalRead(pinIRDOLeft)==1){
    return 2;
  }
  else{
    return 3; 
  }
}