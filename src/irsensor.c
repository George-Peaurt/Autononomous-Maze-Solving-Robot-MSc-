#include "irsensor.h"
#include "YEEP144_GP2Y0E02B.h"

float IrSensorReadings() {
    float distIR0;

    distIR0 = YEEP144_GP2Y0E02B_Read();
    return(distIR0);
}
