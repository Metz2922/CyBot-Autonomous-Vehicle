#define BIT0 0x01
#define BIT1 0x02
#define BIT2 0x04
#define BIT3 0x08
#define BIT4 0x10
#define BIT5 0x20
#define BIT6 0x40
#define BIT7 0x80

#include "adc.h"
#include <math.h>

void adc_init(void) {
    SYSCTL_RCGCGPIO_R = SYSCTL_RCGCGPIO_R | 0b000010;

    GPIO_PORTB_DIR_R &= 0b11101111;
    GPIO_PORTB_DEN_R &= 0b11101111;
    GPIO_PORTB_AMSEL_R |= 0b00010000;

    GPIO_PORTB_ADCCTL_R = 0x0;

    SYSCTL_RCGCADC_R |= 0x1;

    GPIO_PORTB_ADCCTL_R |= 0b00010000;

    ADC0_ACTSS_R &= 0xFFFE;

    ADC0_EMUX_R &= 0xFFF0;
    ADC0_SSMUX0_R |= 0x0000000A;

    ADC0_SSCTL0_R = 0x00000000;
    ADC0_SSCTL0_R |= 0x00000006;

    ADC0_SAC_R = 0x6;

    ADC0_ACTSS_R |= 0x1;

}


uint16_t adc_read(void) {
    ADC0_PSSI_R = 0x1;
    while((ADC0_RIS_R & 0x1) == 0){}

    ADC0_ISC_R = 0x01;

    return ADC0_SSFIFO0_R;
}

double adc_getDistance(void) {
    int irDistance[16];
    double sum = 0;
    double average;

    int i;

    for(i = 0; i < 16; i++) {
        irDistance[i] = adc_read();
        sum += irDistance[i];
    }

    average = 41030.71493 * pow((sum / 16.0), -1.034278199);

    return average;
}
