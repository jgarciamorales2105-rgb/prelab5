#ifndef PWM2_SERVO_H_
#define PWM2_SERVO_H_

#include <avr/io.h>
#include <stdint.h>

void PWM2_Init(void);
uint8_t PWM2_MapADCToServo(uint16_t adc_value);
void PWM2_SetPulse(uint8_t pulse_ticks);

#endif
