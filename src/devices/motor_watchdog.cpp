#include "devices/motor_watchdog.h"

MotorWatchdog::MotorWatchdog(uint32_t timeout_ms) : m_state(MotorWatchdogState::Idle),
                                         m_timeout_ms(timeout_ms),
                                         m_last_command_ms(0) {}

void MotorWatchdog::on_valid_command(uint32_t current_ms) {
    m_last_command_ms = current_ms;
    m_state = MotorWatchdogState::Active;
}


void MotorWatchdog::update(uint32_t current_ms) {
    if (m_state == MotorWatchdogState::Active) {
        //Roll over safe subtraction to check if the watchdog has timed out
        if ((current_ms - m_last_command_ms) >= m_timeout_ms) {
            m_state = MotorWatchdogState::TimedOut;
        }
    }
}

bool MotorWatchdog::is_command_valid() const {
    return m_state == MotorWatchdogState::Active;
}