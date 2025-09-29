#ifndef ADC_H_
#define ADC_H_

#include <stdint.h>
#include <inc/tm4c123gh6pm.h>
#include <stdbool.h>
#include "driverlib/interrupt.h"

void adc_init(void);

uint16_t adc_read(void);

double adc_getDistance(void);

#endif /* ADC_H_ */
