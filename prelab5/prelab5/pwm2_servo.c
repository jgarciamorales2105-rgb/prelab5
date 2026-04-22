#include "pwm2_servo.h"

enum
{
    PWM2_SERVO_MIN = 16,
    PWM2_SERVO_MAX = 31,
    PWM2_SERVO_CENTER = 23
};

void PWM2_Init(void)
{
    DDRB |= (1 << DDB3);

    TCCR2A = (1 << WGM20) | (1 << WGM21) | (1 << COM2A1);
    TCCR2B = (1 << CS22) | (1 << CS21) | (1 << CS20);

    OCR2A = PWM2_SERVO_CENTER;
}

uint8_t PWM2_MapADCToServo(uint16_t adc_value)
{
    return PWM2_SERVO_MIN +
           ((uint32_t)adc_value * (PWM2_SERVO_MAX - PWM2_SERVO_MIN)) / 1023;
}

void PWM2_SetPulse(uint8_t pulse_ticks)
{
    OCR2A = pulse_ticks;
}
