/*
 *   File:   pwm.c
 *   Author: Matt
 *
 *   Created on 12 November 2022, 05:43
 * 
 *   This is free software: you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation, either version 2 of the License, or
 *   (at your option) any later version.
 *   This software is distributed in the hope that it will be useful,
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *   GNU General Public License for more details.
 *   You should have received a copy of the GNU General Public License
 *   along with this software.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "project.h"

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <util/delay.h>
#include <avr/pgmspace.h>
#include <avr/io.h>
#include <avr/interrupt.h>

#include "pwm.h"
#include "iopins.h"
#include "util.h"

ISR(TIMER0_OVF_vect)
{
    IO_TOGGLE(DIR0);
}

ISR(TIMER1_OVF_vect)
{
    IO_TOGGLE(DIR1);
}

ISR(TIMER2_OVF_vect)
{
    IO_TOGGLE(DIR2);
}

void pwm_init(void)
{
    // Timer 0 setup
    TCCR0A = _BV(WGM00) | _BV(WGM01);
    TCCR0B = _BV(CS00) | _BV(CS01); // 64 prescaler

    // Timer 1 setup
    // 8-Bit mode
    // 64 prescaler
    TCCR1A = _BV(WGM10); 
    TCCR1B = _BV(WGM12) | _BV(CS10) | _BV(CS11);

    // Timer 2 setup
    ASSR &= ~_BV(AS2); // Clock Timer2 from CLK I/O

    TCCR2A = _BV(WGM20) | _BV(WGM21);
    TCCR2B = _BV(CS22); // 64 prescaler
}

void pwm_enable(void)
{
    TIMSK0 = _BV(TOIE0); // Interrupt on overflow
    TIMSK1 = _BV(TOIE1); // Interrupt on overflow
    TIMSK2 = _BV(TOIE2); // Interrupt on overflow

    TCCR0A |= _BV(COM0A1) | _BV(COM0B1); // Enable PWM output on OC0A/OC0B
    TCCR1A |= _BV(COM1A1) | _BV(COM1B1); // Enable PWM output on OC1A/OC1B
    TCCR2A |= _BV(COM2A1) | _BV(COM2B1); // Enable PWM output on OC2A/OC2B
}

void pwm_disable(void)
{
    TIMSK0 = 0; // Interrupt on overflow
    TIMSK1 = 0; // Interrupt on overflow
    TIMSK2 = 0; // Interrupt on overflow

    TCCR0A &= ~(_BV(COM0A1) | _BV(COM0B1)); // Enable PWM output on OC0A/OC0B
    TCCR1A &= ~(_BV(COM1A1) | _BV(COM1B1)); // Enable PWM output on OC1A/OC1B
    TCCR2A &= ~(_BV(COM2A1) | _BV(COM2B1)); // Enable PWM output on OC2A/OC2B
}

void pwm_set_duty(uint8_t channel, uint8_t duty)
{
    switch (channel)
    {
        case 0:
            OCR0A = duty;
            break;
        case 1:
            OCR0B = duty;
            break;
        case 2:
            OCR1A = duty;
            break;
        case 3:
            OCR1B = duty;
            break;
        case 4:
            OCR2A = duty;
            break;
        case 5:
            OCR2B = duty;
            break;
    }
}
