#include "hal/pwm.h"

void pwm_init()
{

    TCCR0A = 0x00; // Clear Timer/Counter Control Register A

    TCCR0B = 0x00; // Clear Timer/Counter Control Register B

    TCCR0A |= (1 << WGM01) | (1 << WGM00); // Set Fast PWM mode
    
    PORTD &= ~((1 << PD5) | (1 << PD6)); // Set PD5 and PD6 output latches LOW

    DDRD |= (1 << PD5) | (1 << PD6); // Set PD5 and PD6 as output for PWM signals

    OCR0A = 0x00; // Set Output Compare Register A to 0 (initial duty cycle for PD6)
    OCR0B = 0x00; // Set Output Compare Register B to 0 (initial duty cycle for PD5)

    TCNT0 = 0x00; // Clear Timer/Counter Register

    TCCR0B |= (1 << CS01) | (1 << CS00); // Set prescaler to 64, starting the timer
}

void pwm_set_duty_cycle(PwmChannel channel, uint8_t duty)
{
    if (duty == 0)
    {
        pwm_disable(channel);
        switch (channel)
        {
            case PwmChannel::A:
                OCR0A = 0x00; // Set Output Compare Register A to 0 (for PD6)
                break;
            case PwmChannel::B:
                OCR0B = 0x00; // Set Output Compare Register B to 0 (for PD5)
                break;
        }
        return;
    }
    switch (channel)
    {
        case PwmChannel::A:
            // Set channel A duty cycle
            OCR0A = duty; // Set Output Compare Register A for PD6
            break;
        case PwmChannel::B:
            // Set channel B duty cycle
            OCR0B = duty; // Set Output Compare Register B for PD5
            break;
    }
}

void pwm_enable(PwmChannel channel)
{
    switch (channel)
    {
        case PwmChannel::A:
            TCCR0A &= ~(1 << COM0A0); 
            TCCR0A |= (1 << COM0A1); // Enable PWM output on PD6 (OC0A)
            break;

        case PwmChannel::B:
            TCCR0A &= ~(1 << COM0B0); 
            TCCR0A |= (1 << COM0B1); // Enable PWM output on PD5 (OC0B)
            break;
    }
}

void pwm_disable(PwmChannel channel)
{
    switch (channel)
    {
        case PwmChannel::A:
            PORTD &= ~(1 << PD6); // PD6 output latches LOW
            TCCR0A &= ~((1 << COM0A1) | (1 << COM0A0)); // Disable PWM output on PD6 (OC0A)
            break;

        case PwmChannel::B:
            PORTD &= ~(1 << PD5); // Set PD5 output latches LOW
            TCCR0A &= ~((1 << COM0B1) | (1 << COM0B0)); // Disable PWM output on PD5 (OC0B)
            break;
    }
}