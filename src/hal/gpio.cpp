#include "hal/gpio.h"

#include <avr/io.h>

// Internal structure representing a GPIO port's registers.
struct GpioRegisters
{
    volatile uint8_t *ddr;
    volatile uint8_t *port;
    volatile uint8_t *pin;
};

// Internal helper: not exposed through gpio.h
static GpioStatus validate_port_and_pin(GpioPort port, uint8_t pin, GpioRegisters &registers)
{
    // Validate the pin and resolve its registers.
    GpioRegisters result{};

    switch (port)
    {
    case GpioPort::B:
        if (pin > 5)
            return GpioStatus::InvalidPin;

        result = {&DDRB, &PORTB, &PINB};
        break;

    case GpioPort::C:
        if (pin > 5)
            return GpioStatus::InvalidPin;

        result = {&DDRC, &PORTC, &PINC};
        break;

    case GpioPort::D:
        if (pin > 7)
            return GpioStatus::InvalidPin;

        result = {&DDRD, &PORTD, &PIND};
        break;

    default:
        return GpioStatus::InvalidPort;
    }

    // Only update caller's data after successful validation.
    registers = result;

    return GpioStatus::Ok;
}

// ---------------------------------------------------------------

GpioStatus gpio_set_high(GpioPort port, uint8_t pin)
{

    GpioRegisters registers;

    GpioStatus status = validate_port_and_pin(port, pin, registers);

    if (status != GpioStatus::Ok)
    {
        return status;
    }

    *registers.port |= static_cast<uint8_t>(1U << pin); // Set the specified pin HIGH

    return GpioStatus::Ok;
}

GpioStatus gpio_set_low(GpioPort port, uint8_t pin)
{

    GpioRegisters registers;

    GpioStatus status = validate_port_and_pin(port, pin, registers);

    if (status != GpioStatus::Ok)
    {
        return status;
    }

    *registers.port &= ~(static_cast<uint8_t>(1U << pin)); // Set the specified pin LOW

    return GpioStatus::Ok;
}

GpioStatus gpio_toggle(GpioPort port, uint8_t pin)
{

    GpioRegisters registers;

    GpioStatus status = validate_port_and_pin(port, pin, registers);

    if (status != GpioStatus::Ok)
    {
        return status;
    }

    *registers.port ^= static_cast<uint8_t>(1U << pin); // Toggle the specified pin

    return GpioStatus::Ok;
}

GpioStatus gpio_set_output(GpioPort port, uint8_t pin)
{

    GpioRegisters registers;

    GpioStatus status = validate_port_and_pin(port, pin, registers);

    if (status != GpioStatus::Ok)
    {
        return status;
    }

    *registers.ddr |= static_cast<uint8_t>(1U << pin); // Set the specified pin as OUTPUT

    return GpioStatus::Ok;
}

GpioStatus gpio_read(GpioPort port, uint8_t pin, bool &value)
{

    GpioRegisters registers;

    GpioStatus status = validate_port_and_pin(port, pin, registers);

    if (status != GpioStatus::Ok)
    {
        return status;
    }

    value = (*registers.pin & static_cast<uint8_t>(1U << pin)) != 0; // Read the specified pin

    return GpioStatus::Ok;
}