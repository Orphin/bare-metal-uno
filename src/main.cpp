// #define F_CPU 16000000UL // Tell the delay header we are running at 16MHz

#include <avr/io.h>
#include <avr/interrupt.h>

#include "gpio.h"
#include "timer1.h"
#include "devices/motor_watchdog.h"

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
   // uint32_t previous_ms = 0;
   uint32_t current_ms = timer1_millis();

   MotorWatchdog motor_watchdog(250);

   // Start the watchdog with a valid command
   motor_watchdog.on_valid_command(timer1_millis());

   while (1)
   {
      current_ms = timer1_millis();

      motor_watchdog.update(current_ms);

      /*
      if (current_ms - previous_ms >= 500)
      {
         previous_ms = current_ms;
         // Do something every second
         gpio_toggle(GpioPort::B, PB5); // Toggle the LED
      }
      */

      if (motor_watchdog.is_command_valid())
      {
         gpio_set_high(GpioPort::B, PB5);
      }
      else
      {
         gpio_set_low(GpioPort::B, PB5);
      }
   }
}

int main(void)
{
   hardware_init();
   loop();

   return 0; // Required for C++ compliance, though a microcontroller never returns
}
