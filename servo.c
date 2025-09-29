#include "servo.h"
#include "Timer.h"
#include <stdbool.h>
#include <inc/tm4c123gh6pm.h>

int pulse_width;

void servo_init(void) {
    SYSCTL_RCGCGPIO_R |= 0x02;

    GPIO_PORTB_AFSEL_R |= 0x20;
    GPIO_PORTB_PCTL_R |= 0x700000;
    GPIO_PORTB_DIR_R |= 0x20;
    GPIO_PORTB_DEN_R |= 0x20;

    SYSCTL_RCGCTIMER_R |= 0x02;

    TIMER1_CTL_R &= ~0x100;
    TIMER1_CFG_R |= 0x04;
    TIMER1_TBMR_R = 0b1010;
    TIMER1_TBMR_R &= ~0x04;
    TIMER1_CTL_R &= ~0x4000;
    TIMER1_TBILR_R |= (320000 & 0xFFFF);
    TIMER1_TBPR_R |= (320000 >> 16);

    pulse_width = 0;
    servo_move(pulse_width);

    TIMER1_TBMATCHR_R |= ((320000 - pulse_width) & 0xFFFF);
    TIMER1_TBPMR_R |= ((320000 - pulse_width) >> 16);
    TIMER1_CTL_R |= 0x100;
}

void servo_move(uint16_t degrees) {
    pulse_width = ((28992 * (degrees / 180.0))) + 1;

    TIMER1_TBMATCHR_R = ((320000 - pulse_width) & 0xFFFF);
    TIMER1_TBPMR_R = ((320000 - pulse_width) >> 16);

    timer_waitMillis(50);
}

float servo_getDegrees(void) {
    return (pulse_width / 28992.0) * 180;
}
