#ifndef MOTORCONTROLLER_H_
#define MOTORCONTROLLER_H_
#include "stdint.h"

// Setters
void setSpeed(uint16_t desiredSpeed);
void setCurrentSpeed(uint16_t desiredSpeed);

// Getters
uint16_t getSetSpeed();
uint16_t getCurrentSpeed();

// Initalising
void InitalisationMotors();

#endif