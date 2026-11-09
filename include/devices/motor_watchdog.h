#ifndef MOTOR_WATCHDOG_H
#define MOTOR_WATCHDOG_H

#include <stdint.h>

enum class MotorWatchdogState
{
    Idle = 0,
    Active,
    TimedOut
};

class MotorWatchdog
{
private:
    MotorWatchdogState m_state;
    uint32_t m_timeout_ms;
    uint32_t m_last_command_ms;

public:
    MotorWatchdog(uint32_t timeout_ms);

    void on_valid_command(uint32_t current_ms);
    
    void update(uint32_t current_ms);

    bool is_command_valid() const;
};

#endif // MOTOR_WATCHDOG_H