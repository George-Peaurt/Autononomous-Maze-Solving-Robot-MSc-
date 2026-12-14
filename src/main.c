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
#include <stdio.h>
#include <string.h>

#include "YEEP144_PiSPI.h"
#include <stdbool.h>
#include "YEEP144_PushButton.h"

// user made header files
#include "ultrasonic.h"
#include "irsensor.h"
#include "system_init.h"
#include "motorController.h"


uint32_t timeStartms = 0;
volatile bool spiNew = false, greenPressed = false;
void YEEP144_PiSPI_RxCallBack(void){ spiNew = true; }
void YEEP144_PushButton_GreenCallback(void){ greenPressed = true; }
int main(void){
    timeStartms = HAL_GetTick(); // Get the initial start time
    // Initalisation statements
    Initalisation();

    YEEP144_PiSPI_Init();

    YEEP144_Encoder3_Init();
    YEEP144_Encoder1_Init();

    uint8_t RxData[32] = {0};

    // Initalise current speed and set speed
    uint16_t currentSpeed = 0;
    uint16_t setSpeed = 0;

    // Initalise 2 different conditions for encoders.
    int16_t currCounts3 = 0;
    int16_t prevCounts3 = 0;

    int16_t currCounts1 = 0;
    int16_t prevCounts1 = 0;

    YEEP144_PushButton_GreenInit();
    YEEP144_PiSPI_LoadTx();
    uint32_t lastSpi = 0;

    printf("time,IR0,US1,US2\r\n");
    while(1) {
        float distanceIR0 = IrSensorReadings();
        float US1dist = UltrasonicReadings(0);
        
        HAL_Delay(10);

        float US2dist = UltrasonicReadings(1);

        if (spiNew) {
            spiNew = false;
            lastSpi = HAL_GetTick();
            RxData[0] = PiSPIRxBuf[0];
            memcpy(&PiSPITxBuf[0], &distanceIR0, 4);
            memcpy(&PiSPITxBuf[4], &US1dist, 4);
            memcpy(&PiSPITxBuf[8], &US2dist, 4);
            PiSPITxBuf[12] = greenPressed;
            greenPressed = false;
            YEEP144_PiSPI_LoadTx();
        }
        if (lastSpi && HAL_GetTick() - lastSpi > 500) RxData[0] = ' '; // Pi lost: stop
        
        // RecieveToIdle() function requires a variable to which it can place 
        // the resize of the received data
        uint16_t RxLen = 0;

        // last value acts as a 1 second buffer, so dont need to do a delay
        uint8_t err = HAL_UARTEx_ReceiveToIdle(&huart3, RxData, 32, &RxLen, 10);

        // Smooth out the movement for the robot. 
        // Change the speed dynamically, then add feedback from sensors, say if the sensor is getting closer within a range slow donw
        switch(RxData[0]) {
            case ' ': // Stop with space
                YEEP144_DCMotor_SetSpeed(DCMOTOR3, 0);
                YEEP144_DCMotor_SetSpeed(DCMOTOR1, 0);
                YEEP144_DCMotor_SetDirection(DCMOTOR3, DCMOTOR_STOP);
                YEEP144_DCMotor_SetDirection(DCMOTOR1, DCMOTOR_STOP);
                break;
            case 's': // Reverse with 's'
                YEEP144_DCMotor_SetSpeed(DCMOTOR3, DCMOTOR_MAX_SPEED/2);
                YEEP144_DCMotor_SetSpeed(DCMOTOR1, DCMOTOR_MAX_SPEED/2);
                YEEP144_DCMotor_SetDirection(DCMOTOR3, DCMOTOR_CW);
                YEEP144_DCMotor_SetDirection(DCMOTOR1, DCMOTOR_CCW);
                break;
            case 'w': // Forward with 'w'
                YEEP144_DCMotor_SetSpeed(DCMOTOR3, DCMOTOR_MAX_SPEED/2);
                YEEP144_DCMotor_SetSpeed(DCMOTOR1, DCMOTOR_MAX_SPEED/2);
                YEEP144_DCMotor_SetDirection(DCMOTOR3, DCMOTOR_CCW);
                YEEP144_DCMotor_SetDirection(DCMOTOR1, DCMOTOR_CW);
                break;
            case 'a': // Left with 'a'
                YEEP144_DCMotor_SetSpeed(DCMOTOR3, DCMOTOR_MAX_SPEED/2);
                YEEP144_DCMotor_SetSpeed(DCMOTOR1, DCMOTOR_MAX_SPEED/2);
                YEEP144_DCMotor_SetDirection(DCMOTOR3, DCMOTOR_CW);
                YEEP144_DCMotor_SetDirection(DCMOTOR1, DCMOTOR_CW);
                break;
            case 'd': // Right with 'd'
                YEEP144_DCMotor_SetSpeed(DCMOTOR3, DCMOTOR_MAX_SPEED/2);
                YEEP144_DCMotor_SetSpeed(DCMOTOR1, DCMOTOR_MAX_SPEED/2);
                YEEP144_DCMotor_SetDirection(DCMOTOR3, DCMOTOR_CCW);
                YEEP144_DCMotor_SetDirection(DCMOTOR1, DCMOTOR_CCW);
                break;
        }
        // Move this section to the top. So that the reading for anyone but my ass can understand it.
        
        uint32_t timeCurrentms = HAL_GetTick();
        // Find the elapsed time since the last iteration
        uint32_t timeElapsedms = (timeCurrentms - timeStartms);
        if (timeElapsedms > 1000) {
            timeStartms = HAL_GetTick(); // Reset start time
            // Low-rate statements, printing, communications, etc.
            uint16_t enc3 = YEEP144_Encoder3_Get();
            uint16_t enc1 = YEEP144_Encoder1_Get();

            currCounts3 = enc3;
            currCounts1 = enc1;

            int16_t delta3 = (int16_t)(currCounts3 - prevCounts3);
            int16_t delta4 = (int16_t)(currCounts1 - prevCounts1);
            
            prevCounts3 = currCounts3;
            prevCounts1 = currCounts1;
            
            printf("Encoder 3: %d\tEncoder 4:%d\r\n", delta3, delta4);

            float timeRun = (float)HAL_GetTick() / 1000.0;
            printf("%f,%f,%f,%f\r\n", 
            timeRun, distanceIR0, US1dist, US2dist);
        
            // Lab 6 has lots of interesting things on communication, add more functionality when required to do so.

        }

        
        HAL_Delay(10); // Short delay for multithreadings
    }

}