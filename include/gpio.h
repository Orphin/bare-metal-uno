#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>

enum class GpioPort : uint8_t {
    B = 0,
    C = 1,
    D = 2
};

enum class GpioStatus : uint8_t {
    Ok = 0,
    InvalidPort = 1,
    InvalidPin = 2
};

// Add implementation for gpio_init() function
void gpio_init();

GpioStatus gpio_set_high(GpioPort port, uint8_t pin);

GpioStatus gpio_set_low(GpioPort port, uint8_t pin);

GpioStatus gpio_set_output(GpioPort port, uint8_t pin);

GpioStatus gpio_toggle(GpioPort port, uint8_t pin);

GpioStatus gpio_read(GpioPort port, uint8_t pin, bool &value);



#endif // GPIO_H