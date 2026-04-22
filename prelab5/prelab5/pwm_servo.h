#ifndef PWM_SERVO_H_
#define PWM_SERVO_H_

#include <avr/io.h>
#include <stdint.h>

void PWM1_Init(void);
uint16_t PWM1_MapADCToServo(uint16_t adc_value);
void PWM1_SetPulse(uint16_t pulse_ticks);

#endif
