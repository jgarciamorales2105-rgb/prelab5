/*
 * potytime.h
 *
 * Created: 4/14/2026 8:47:09 PM
 *  Author: contr
 */


#ifndef potytime_H_
#define potytime_H_

#include <avr/io.h>

// ADC
void ADC_Init(void);
uint16_t ADC_Read(uint8_t channel);

// PWM servo A (Timer1)
void PWM1_Init(void);
void PWM1_SetServoA(uint16_t ticks);

// PWM servo B (Timer2)
void PWM2_Init(void);
void PWM2_SetServoB(uint16_t ticks);

// PWM LED (Timer0)
void PWM0_Init(void);
void PWM0_SetDuty(uint8_t level);

#endif
