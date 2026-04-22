/*
 * POTYTIMER.c
 *
 * Created: 4/14/2026 8:49:49 PM
 *  Author: contr
 */
#include "potytime.h"

enum
{
	ADC_MASK = 0x07,
	SERVO_PERIOD_TOP = 39999,
	SERVO_CENTER_TICKS = 3000,
	SERVO_TIMER2_MIN = 16,
	SERVO_TIMER2_MAX = 31,
	SERVO_TIMER2_CENTER = 23
};

static void PWM1_SetServoTicks(volatile uint16_t *registro, uint16_t valor)
{
	*registro = valor;
}

// ADC

void ADC_Init(void)
{
	ADMUX = _BV(REFS0);
	ADCSRA = _BV(ADEN) | _BV(ADPS2) | _BV(ADPS1) | _BV(ADPS0);
}

uint16_t ADC_Read(uint8_t channel)
{
	uint8_t admux_base = ADMUX & 0xF8;
	ADMUX = admux_base | (channel & ADC_MASK);

	ADCSRA |= _BV(ADSC);

	while (ADCSRA & _BV(ADSC))
	{
	}

	return ADC;
}


// PWM servo A (Timer1)

void PWM1_Init(void)
{
	DDRB |= _BV(DDB1);

	TCCR1A = _BV(COM1A1) | _BV(WGM11);
	TCCR1B = _BV(WGM13) | _BV(WGM12) | _BV(CS11);

	ICR1 = SERVO_PERIOD_TOP;
	OCR1A = SERVO_CENTER_TICKS;
}

void PWM1_SetServoA(uint16_t ticks)
{
	PWM1_SetServoTicks(&OCR1A, ticks);
}

// PWM servo B (Timer2)

void PWM2_Init(void)
{
	DDRB |= _BV(DDB3);

	TCCR2A = _BV(WGM20) | _BV(WGM21) | _BV(COM2A1);
	TCCR2B = _BV(CS22) | _BV(CS21) | _BV(CS20);

	OCR2A = SERVO_TIMER2_CENTER;
}

void PWM2_SetServoB(uint16_t ticks)
{
	uint8_t pulse;

	pulse = SERVO_TIMER2_MIN + (uint8_t)(((uint32_t)(ticks - 2000) * (SERVO_TIMER2_MAX - SERVO_TIMER2_MIN)) / 2000);
	OCR2A = pulse;
}


// PWM LED (Timer0)

void PWM0_Init(void)
{
	DDRD |= _BV(DDD6);
	TCCR0A = _BV(WGM00) | _BV(WGM01) | _BV(COM0A1);
	TCCR0B = _BV(CS01) | _BV(CS00);
}

void PWM0_SetDuty(uint8_t level)
{
	OCR0A = level;
}
