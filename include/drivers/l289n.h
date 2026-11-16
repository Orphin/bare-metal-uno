#ifndef L298N_H
#define L298N_H

#include <stdint.h>

#include "hal/gpio.h"
#include "hal/gpio_types.h"
#include "hal/pwm.h"

#define L298N_MAX_POWER 255

class L298NDriver
{
    public :
        explicit L298NDriver(PwmChannel enable, GpioPin in1, GpioPin in2);

        void init();

        void set_power(int16_t power); // Power range: -255 to 255

        void coast(); // Stop the motor without active braking

        void brake(); // Stop the motor with active braking

    private:
        PwmChannel m_enable;
        GpioPin m_in1;
        GpioPin m_in2;
};

#endif // L298N_H