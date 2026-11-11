#ifndef GPIO_TYPES_H
#define GPIO_TYPES_H

#include <stdint.h>

enum class GpioPort : uint8_t
{
    B = 0,
    C,
    D
};

enum class GpioStatus : uint8_t
{
    Ok = 0,
    InvalidPort,
    InvalidPin
};

// Refactor into new directory structure for better organization
// Possibly a gpio types header file for better organization

// PwmChannel::A corresponds to OC0A / Arduino D6.
// PwmChannel::B corresponds to OC0B / Arduino D5.
enum class PwmChannel : uint8_t {
    A,
    B
};

struct GpioPin
{
    GpioPort port; // 1 byte
    uint8_t pin; // 1 byte
};


#endif // GPIO_TYPES_H