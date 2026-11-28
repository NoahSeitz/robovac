#pragma once

bool pTurn(double desiredHeading);
void turnToHeading(double target);
void driveStraight(int baseSpeed, double targetHeading);
void pDrive(double targetDistanceInches, int baseSpeed, double targetHeading);
double convertHeading();