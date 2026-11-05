#define F_CPU 16000000UL // Tell the delay header we are running at 16MHz

#include <avr/io.h>
#include <util/delay.h>

int main(void) {
    /* 
       Step 1: Set Port B, Pin 5 (PB5) as an OUTPUT.
       - DDRB is the Data Direction Register for Port B.
       - Writing a 1 to a bit in DDRB makes that hardware pin an output.
       - Using bitwise OR (|=) leaves all other pins on Port B untouched.
    */
    DDRB |= (1 << PB5);

    /* 
       Step 2: Enter the infinite bare-metal execution loop.
       Without Arduino.h handling things in the background, your code has
       absolute and total control over every clock cycle of the CPU.
    */
    while (1) {
        /*
           Step 3: Toggle the state of PB5 using bitwise XOR (^=).
           - If the pin bit is 0, XORing with 1 makes it 1 (LED turns ON).
           - If the pin bit is 1, XORing with 1 makes it 0 (LED turns OFF).
           - PORTB is the Data Register used to drive the pins HIGH or LOW.
        */
        PORTB ^= (1 << PB5);

        /*
           Step 4: Delay execution.
           - _delay_ms() is an inline assembly spin-loop from util/delay.h.
           - It uses F_CPU to calculate the exact number of assembly NOP 
             (No-Operation) cycles needed to wait for 500 milliseconds.
        */
        _delay_ms(500);
    }

    return 0; // Required for C++ compliance, though a microcontroller never returns
}
