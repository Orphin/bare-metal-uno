#include <avr/io.h>
#include <avr/interrupt.h>

#include "hal/gpio.h"
#include "hal/pwm.h"
#include "hal/timer1.h"
#include "hal/uart.h"

#include "devices/motor_watchdog.h"
#include "drivers/l289n.h"

#include "protocol/motor_receiver.h"
#include "protocol/motor_packet.h"


void hardware_init()
{
   pwm_init(); // Initialize PWM functionality

   timer1_init(); // Initialize Timer1 for millis() functionality

   uart_init(9600); // Initialize UART with a baud rate of 9600

   uart_write_byte('K'); // Send a test byte over UART to verify initialization
   // Set the direction of the pin connected to the LED to output
   gpio_set_output(GpioPort::B, PB5);
   gpio_set_low(GpioPort::B, PB5); // Turn off the LED initially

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

   MotorWatchdog motor_watchdog(250);
   MotorReceiver motor_receiver;
   MotorCommand_t command{};

   uint32_t current_ms = timer1_millis();

   L298NDriver left_motor_driver(PwmChannel::B, {GpioPort::D, PD7}, {GpioPort::B, PB0});
   L298NDriver right_motor_driver(PwmChannel::A, {GpioPort::B, PB1}, {GpioPort::B, PB2});

   left_motor_driver.init();
   right_motor_driver.init();

   left_motor_driver.coast(); // Start with motors in a safe state
   right_motor_driver.coast();

   uint8_t received_byte = 0;

   while (1)
   {
      current_ms = timer1_millis();

      while(uart_try_read_byte(&received_byte))
      {
         current_ms = timer1_millis();

         if(motor_receiver.process_byte(received_byte, current_ms, command))
         {
            motor_watchdog.on_valid_command(current_ms);

            // Set motor speeds based on the received command
            
            // left_motor_driver.set_power(command.left_speed);
            // right_motor_driver.set_power(command.right_speed);
         }
      }

      current_ms = timer1_millis();
      motor_watchdog.update(current_ms);

      if (motor_watchdog.is_command_valid())
      {
         gpio_set_high(GpioPort::B, PB5);
      }
      else
      {
         // left_motor_driver.coast();
         // right_motor_driver.coast();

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
