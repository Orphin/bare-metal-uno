#define F_CPU 16000000UL // Tell the delay header we are running at 16MHz

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

#include "gpio.h"
#include "timer1.h"

void hardware_init()
{
   // Set the direction of the pin connected to the LED to output
  gpio_set_output(GpioPort::B, PB5);

  timer1_init(); // Initialize Timer1 for millis() functionality

  sei(); // Enable global interrupts
  /*

   sei() must be called after timer1_init() 

   Because enabling global interrupts before configuring Timer1 
   could allow the CPU to service an interrupt while its peripheral configuration
   or application state is incomplete.
  */
   
}

void loop()
{
   uint32_t previous_ms = 0;
   uint32_t current_ms = timer1_millis();

   while (1)
   {
      current_ms = timer1_millis();
      if (current_ms - previous_ms >= 500)
      {
         previous_ms = current_ms;
         // Do something every second
         gpio_toggle(GpioPort::B, PB5); // Toggle the LED
      }
   }
}

int main(void)
{
   hardware_init();
   loop();

   return 0; // Required for C++ compliance, though a microcontroller never returns
}
