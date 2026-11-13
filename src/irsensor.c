#include "irsensor.h"
#include "YEEP144_GP2Y0E02B.h"
#include "YEEP144_I2C.h"


float IrSensorReadings() {
    float distIR0;

    distIR0 = YEEP144_GP2Y0E02B_Read();
    return(distIR0);
}

float IrInitalisation() {
    // Initalising the I2C.
    YEEP144_I2C_Init();
    YEEP144_I2C_MuxSelect(0);

}
