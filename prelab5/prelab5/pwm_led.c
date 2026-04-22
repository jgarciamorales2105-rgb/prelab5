#include "pwm_led.h"

void PWM0_Init(void)
{
    DDRD |= (1 << DDD6);

    TCCR0A = (1 << WGM00) | (1 << WGM01) | (1 << COM0A1);
    TCCR0B = (1 << CS01) | (1 << CS00);
}

uint8_t PWM0_MapADCToDuty(uint16_t adc_value)
{
    return (uint8_t)(adc_value >> 2);
}

void PWM0_SetDuty(uint8_t duty_cycle)
{
    OCR0A = duty_cycle;
}
