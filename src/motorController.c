#include "motorController.h"
#include "YEEP144_DCMotor.h"
#include "stdint.h"

// declaring hidden global to be used in getters and setters
static volatile uint16_t currentSpeed = 0;
static volatile uint16_t settingSpeed = 0;

void setSpeed(uint16_t desiredSpeed) {
    settingSpeed = desiredSpeed;
}

void setCurrentSpeed(uint16_t desiredSpeed) {
    currentSpeed = desiredSpeed;
}

uint16_t getSetSpeed() {
    return settingSpeed;
}

uint16_t getCurrentSpeed() {
    return currentSpeed;
}

void InitalisationMotors() {
    YEEP144_DCMotor_Init();
    // Initialization  starts here (before the while loop)
    // 0 - 4095 is the range of values 0 being 0 and 4095 being 100%
    // This is also represented by the DCMOTOR_MIN_SPEED & DCMOTOR_MAX_SPEED
    // also there is values for min and max speed. if required to do so, go from min to max to have fluid motion
    
    // Start the motors at 0 -> make this an individual function
    // Always good principal to start the robot at speed 0 -> make this in the initalisation function.
    YEEP144_DCMotor_SetSpeed(DCMOTOR3, DCMOTOR_MIN_SPEED);
    YEEP144_DCMotor_SetSpeed(DCMOTOR4, DCMOTOR_MIN_SPEED);

    // DCMOTOR_CCW on left side is forward
    // DCMOTOR_CW on right side is forward (opposite will do the opposite)
    YEEP144_DCMotor_SetDirection(DCMOTOR3, DCMOTOR_STOP);
    YEEP144_DCMotor_SetDirection(DCMOTOR4, DCMOTOR_STOP);

}
