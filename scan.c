#include "servo.h"
#include "ping.h"
#include "adc.h"
#include "Timer.h"

//double scan_getDistance(void) {
//    return adc_getDistance();
//}

double scan(int angle) {
    servo_move(angle);
    double dist = adc_getDistance();
    if(dist > 75) {
        return 75;
    }
    else {
        return dist;
    }
}
