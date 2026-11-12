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

void initalisation();

int main(void){

    initalisation();

    YEEP144_DCMotor_Init();

    // Useful functions to read about
    // HAL_I2C_Master_Transmit(&hi2c1, 0xEE, (uint8_t*)"Hello", 5, HAL_MAX_DELAY); // Transmit "Hello" to the I2C device at address 0x50
    // I2C_MUX_ADDR

    // Initialization  starts here (before the while loop)
    // 0 - 4095 is the range of values 0 being 0 and 4095 being 100%
    // also there is values for min and max speed. if required to do so, go from min to max to have fluid motion
    YEEP144_DCMotor_SetSpeed(DCMOTOR3, DCMOTOR_MIN_SPEED);
    YEEP144_DCMotor_SetSpeed(DCMOTOR4, DCMOTOR_MIN_SPEED);

    YEEP144_DCMotor_SetDirection(DCMOTOR3, 1);
    YEEP144_DCMotor_SetDirection(DCMOTOR4, 2);

    YEEP144_DebugUART_printf("time,IR0,US1,US2\r\n");
    while(1) {

        // Program loop
        float distanceIR0 = IrSensorReadings();

        float US1dist = UltrasonicReadings(0);
        
        HAL_Delay(50);

        float US2dist = UltrasonicReadings(1);
        
        // adds a time measurement to the program
        float timeRun = (float)HAL_GetTick() / 1000.0;

        YEEP144_DebugUART_printf("%f,%f,%f,%f\r\n", 
            timeRun, distanceIR0, US1dist, US2dist);

        HAL_Delay(1000); // wait 1 second
    }

}

void initalisation() {

    YEEP144_Init();
    YEEP144_DebugUART_Init(); // connects and allows debugging

    YEEP144_I2C_Init(); // Allows for I2C communication with the YEEP144 (standard 100kHz operation)
    YEEP144_I2C_MuxSelect(0); // Selects the I2C MUX channel 0 (default) (goes  through values 0 - 4)

    YEEP144_Ultrasonic1_Init();
    YEEP144_Ultrasonic2_Init();
    
}