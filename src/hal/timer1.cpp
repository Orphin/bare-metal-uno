#include "hal/timer1.h"

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/atomic.h>

static volatile uint32_t elapsed_ms = 0;

ISR(TIMER1_COMPA_vect)
{
    elapsed_ms++;
}

void timer1_init()
{

    TCCR1A = 0x00; // Clear Timer/Counter Control Register A

    TCCR1B = 0x00; // Clear Timer/Counter Control Register B

    TCCR1B |= (1 << WGM12); // Set CTC mode (Clear Timer on Compare Match)

    // OCR1A = 16MHZ / 64 (prescaler) / 1000 (1ms) - 1 = 249
    OCR1A = 249; // Set Output Compare Register A for 1ms at 16MHz with prescaler 64

    TCNT1 = 0x00; // Clear Timer/Counter Register

    // This uses direct assignment, so only the OCF1A bit receives a 1. Other interrupt flags receive 0, leaving them unchanged.
    TIFR1 = (1 << OCF1A); // Clear the Output Compare A Match Flag

    TIMSK1 |= (1 << OCIE1A); // Enable Timer/Counter1 Output Compare A Match Interrupt

    // A nonzero prescaler starts the timer. Here we use a prescaler of 64.
    TCCR1B |= (1 << CS11) | (1 << CS10); // Set prescaler to 64
}

uint32_t timer1_millis()
{

    uint32_t ms_snapshot;

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        ms_snapshot = elapsed_ms;
    }

    return ms_snapshot;
}