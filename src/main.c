#include "YEEP144.h"
#include "YEEP144_DCMotor.h"
#include "YEEP144_GP2Y0E02B.h"
#include "YEEP144_I2C.h"
#include "YEEP144_HCSR04.h"

#include "stm32h563xx.h"
#include "stm32h5xx_hal.h"

#include "YEEP144_DebugUART.h"
#include "stm32h5xx_hal_uart_ex.h"
#include <stdint.h>

// user made header files
#include "ultrasonic.h"
#include "irsensor.h"
#include "system_init.h"


uint32_t timeStartms = HAL_GetTick(); // Get the initial start time

int main(void){
    // I MUST REFACTORISE! cause this is layed out like shit.

    initalisation();

    YEEP144_DCMotor_Init();

    // Store character data sent to program from UART
    uint8_t RxData[32] = {0};


    // Initialization  starts here (before the while loop)
    // 0 - 4095 is the range of values 0 being 0 and 4095 being 100%
    // This is also represented by the DCMOTOR_MIN_SPEED & DCMOTOR_MAX_SPEED
    // also there is values for min and max speed. if required to do so, go from min to max to have fluid motion
    
    // Always good principal to start the robot at speed 0 -> make this in the initalisation function.
    YEEP144_DCMotor_SetSpeed(DCMOTOR3, DCMOTOR_MIN_SPEED);
    YEEP144_DCMotor_SetSpeed(DCMOTOR4, DCMOTOR_MIN_SPEED);

    // DCMOTOR_CCW on left side is forward
    // DCMOTOR_CW on right side is forward (opposite will do the opposite)
    YEEP144_DCMotor_SetDirection(DCMOTOR3, DCMOTOR_STOP);
    YEEP144_DCMotor_SetDirection(DCMOTOR4, DCMOTOR_STOP);

    YEEP144_DebugUART_printf("time,IR0,US1,US2\r\n");
    while(1) {

        // RecieveToIdle() function requires a variable to which it can place 
        // the resize of the received data
        uint16_t RxLen = 0;

        // last value acts as a 1 second buffer, so dont need to do a delay
        uint8_t err = HAL_UARTEx_ReceiveToIdle(&huart3, RxData, 32, &RxLen, 1000);

        // Smooth out the movement for the robot. 
        // Change the speed dynamically, then add feedback from sensors, say if the sensor is getting closer within a range slow donw
        switch(RxData[0]) {
            case ' ': // Stop with space
                YEEP144_DCMotor_SetSpeed(DCMOTOR3, 0);
                YEEP144_DCMotor_SetSpeed(DCMOTOR4, 0);
                YEEP144_DCMotor_SetDirection(DCMOTOR3, DCMOTOR_STOP);
                YEEP144_DCMotor_SetDirection(DCMOTOR3, DCMOTOR_STOP);
                break;
            case 's': // Reverse with 's'
                YEEP144_DCMotor_SetSpeed(DCMOTOR3, DCMOTOR_MAX_SPEED/2);
                YEEP144_DCMotor_SetSpeed(DCMOTOR4, DCMOTOR_MAX_SPEED/2);
                YEEP144_DCMotor_SetDirection(DCMOTOR3, DCMOTOR_CW);
                YEEP144_DCMotor_SetDirection(DCMOTOR4, DCMOTOR_CCW);
                break;
            case 'w': // Forward with 'w'
                YEEP144_DCMotor_SetSpeed(DCMOTOR3, DCMOTOR_MAX_SPEED/2);
                YEEP144_DCMotor_SetSpeed(DCMOTOR4, DCMOTOR_MAX_SPEED/2);
                YEEP144_DCMotor_SetDirection(DCMOTOR3, DCMOTOR_CCW);
                YEEP144_DCMotor_SetDirection(DCMOTOR4, DCMOTOR_CW);
                break;
            case 'a': // Left with 'a'
                YEEP144_DCMotor_SetSpeed(DCMOTOR3, DCMOTOR_MAX_SPEED/2);
                YEEP144_DCMotor_SetSpeed(DCMOTOR4, DCMOTOR_MAX_SPEED/2);
                YEEP144_DCMotor_SetDirection(DCMOTOR3, DCMOTOR_CW);
                YEEP144_DCMotor_SetDirection(DCMOTOR4, DCMOTOR_CW);
                break;
            case 'd': // Right with 'd'
                YEEP144_DCMotor_SetSpeed(DCMOTOR3, DCMOTOR_MAX_SPEED/2);
                YEEP144_DCMotor_SetSpeed(DCMOTOR4, DCMOTOR_MAX_SPEED/2);
                YEEP144_DCMotor_SetDirection(DCMOTOR3, DCMOTOR_CCW);
                YEEP144_DCMotor_SetDirection(DCMOTOR4, DCMOTOR_CCW);
                break;
        }
        // Move this section to the top. So that the reading for anyone but my ass can understand it.
        
        float distanceIR0 = IrSensorReadings();

        float US1dist = UltrasonicReadings(0);
        
        HAL_Delay(10);

        float US2dist = UltrasonicReadings(1);
        
        // adds a time measurement to the program
        float timeRun = (float)HAL_GetTick() / 1000.0;

        //YEEP144_DebugUART_printf("%f,%f,%f,%f\r\n", 
        //    timeRun, distanceIR0, US1dist, US2dist);

    }

}