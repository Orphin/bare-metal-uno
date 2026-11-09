#define F_CPU 16000000UL // Tell the delay header we are running at 16MHz

#include <avr/io.h>
#include <util/delay.h>

#include "gpio.h"

void init()
{

   DDRD |= (1 << PD7); // Set PD7 as output

   DDRB |= (1 << PB0); // Set PB0 as output

   PORTD |= (1 << PD7); // Set PD7 HIGH

   PORTB &= ~(1 << PB0); // Set PB0 LOW
}

void loop()
{
   /*
       Without Arduino.h handling things in the background, your code has
       absolute and total control over every clock cycle of the CPU.
   */
   while (1)
   {

      /*
         - _delay_ms() is an inline assembly spin-loop from util/delay.h.
         - It uses F_CPU to calculate the exact number of assembly NOP
           (No-Operation) cycles needed to wait for 500 milliseconds.
      */
      _delay_ms(500);
   }
}

int main(void)
{
   init();
   loop();

   return 0; // Required for C++ compliance, though a microcontroller never returns
}
