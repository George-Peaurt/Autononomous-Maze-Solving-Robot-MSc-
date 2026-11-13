#include "ultrasonic.h"
#include "YEEP144_HCSR04.h"
#include <stdint.h>

float UltrasonicReadings(int UltrasonicToRead) {
    uint16_t USmicroseconds;
    float USdist;

    if (UltrasonicToRead == 0) {
        YEEP144_Ultrasonic1_Ping(); // Ping the ultrasonic sensor 1
        USmicroseconds = ultrasonicTickLen[0];
        USdist = YEEP144_Ultrasonic_TickTocm(USmicroseconds);
        return USdist;
    }

    if (UltrasonicToRead == 1) {
        YEEP144_Ultrasonic2_Ping();
        USmicroseconds = ultrasonicTickLen[1];
        USdist = YEEP144_Ultrasonic_TickTocm(USmicroseconds);
        return USdist;
    }

    else {
        return (0.0);
    }

}

float UltrasonicInitalisation() {
    // Initalising the Ultrasonic sensors.
    YEEP144_Ultrasonic1_Init();
    YEEP144_Ultrasonic2_Init();

}