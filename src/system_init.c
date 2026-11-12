#include "system_init.h"
#include "YEEP144.h"
#include "YEEP144_I2C.h"
#include "YEEP144_DebugUART.h"
#include "YEEP144_HCSR04.h"

// Clean initalisation, will break it down into each seperate file
// to make it even cleaner and keep all the header files into their own seperate spaces.
void initalisation(void) {
    // For inialising the actual YEEP board.
    YEEP144_Init();
    YEEP144_DebugUART_Init();

    // Initalising the I2C.
    YEEP144_I2C_Init();
    YEEP144_I2C_MuxSelect(0);

    // Initalising the Ultrasonic sensors.
    YEEP144_Ultrasonic1_Init();
    YEEP144_Ultrasonic2_Init();

    // For any other initalisations that are required by the YEEP section.
}