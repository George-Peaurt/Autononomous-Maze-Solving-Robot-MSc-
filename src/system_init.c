#include "system_init.h"
#include "YEEP144.h"
#include "YEEP144_DebugUART.h"
#include "irsensor.h"
#include "ultrasonic.h"
#include "motorController.h"

// Clean initalisation, will break it down into each seperate file
// to make it even cleaner and keep all the header files into their own seperate spaces.
void Initalisation(void) {
    // For inialising the actual YEEP board.
    YEEP144_Init();
    YEEP144_DebugUART_Init();

    IrInitalisation();

    UltrasonicInitalisation();
    InitalisationMotors();

    // For any other initalisations that are required by the YEEP section.
}