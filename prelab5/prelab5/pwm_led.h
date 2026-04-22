#ifndef PWM_LED_H_
#define PWM_LED_H_

#include <avr/io.h>
#include <stdint.h>

void PWM0_Init(void);
uint8_t PWM0_MapADCToDuty(uint16_t adc_value);
void PWM0_SetDuty(uint8_t duty_cycle);

#endif
