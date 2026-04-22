/*
 * Lab5.c
 */
#define F_CPU 16000000UL

#include <avr/io.h>
#include <stdint.h>
#include "adc.h"
#include "pwm_servo.h"
#include "pwm2_servo.h"
#include "pwm_led.h"

int main(void)
{
    uint16_t adc_value_servo1;
    uint16_t adc_value_servo2;
    uint16_t adc_value_led;
    uint16_t servo1_pulse;
    uint8_t servo2_pulse;
    uint8_t led_duty;

    ADC_Init();
    PWM1_Init();
    PWM2_Init();
    PWM0_Init();

    while (1)
    {
        adc_value_servo1 = ADC_Read(0);
        adc_value_servo2 = ADC_Read(1);
        adc_value_led = ADC_Read(2);

        servo1_pulse = PWM1_MapADCToServo(adc_value_servo1);
        servo2_pulse = PWM2_MapADCToServo(adc_value_servo2);
        led_duty = PWM0_MapADCToDuty(adc_value_led);

        PWM1_SetPulse(servo1_pulse);
        PWM2_SetPulse(servo2_pulse);
        PWM0_SetDuty(led_duty);
    }
}
