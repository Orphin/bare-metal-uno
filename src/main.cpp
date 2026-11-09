#define F_CPU 16000000UL // Tell the delay header we are running at 16MHz

#include <avr/io.h>
#include <util/delay.h>

#include "gpio.h"

void init()
{
   // Set the direction of the pin connected to the LED to output
  gpio_set_output(GpioPort::B, PB5);
   
}

void loop()
{
   /*
       Without Arduino.h handling things in the background, your code has
       absolute and total control over every clock cycle of the CPU.
   */
   while (1)
   {

      gpio_toggle(GpioPort::B, PB5);
      
      _delay_ms(2000);
   }
}

int main(void)
{
   init();
   loop();

   return 0; // Required for C++ compliance, though a microcontroller never returns
}
