#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>
#include "hal/gpio_types.h"


GpioStatus gpio_set_high(GpioPort port, uint8_t pin);

GpioStatus gpio_set_low(GpioPort port, uint8_t pin);

GpioStatus gpio_set_output(GpioPort port, uint8_t pin);

GpioStatus gpio_toggle(GpioPort port, uint8_t pin);

GpioStatus gpio_read(GpioPort port, uint8_t pin, bool &value);

#endif // GPIO_H