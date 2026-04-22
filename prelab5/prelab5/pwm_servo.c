#include "pwm_servo.h"

enum
{
    PWM1_SERVO_MIN = 2000,
    PWM1_SERVO_MAX = 4000,
    PWM1_SERVO_CENTER = 3000,
    PWM1_TOP_VALUE = 39999
};

void PWM1_Init(void)
{
    DDRB |= (1 << DDB1);

    TCCR1A = (1 << COM1A1) | (1 << WGM11);
    TCCR1B = (1 << WGM13) | (1 << WGM12) | (1 << CS11);

    ICR1 = PWM1_TOP_VALUE;
    OCR1A = PWM1_SERVO_CENTER;
}

uint16_t PWM1_MapADCToServo(uint16_t adc_value)
{
    return PWM1_SERVO_MIN +
           ((uint32_t)adc_value * (PWM1_SERVO_MAX - PWM1_SERVO_MIN)) / 1023;
}

void PWM1_SetPulse(uint16_t pulse_ticks)
{
    OCR1A = pulse_ticks;
}
