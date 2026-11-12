#ifndef MOTOR_RECEIVER_H
#define MOTOR_RECEIVER_H

#include <stdint.h>
#include <stddef.h>
#include "protocol/motor_packet.h"

class MotorReceiver
{
public:
    MotorReceiver();

    bool process_byte(uint8_t byte, uint32_t now_ms,
                      MotorCommand_t& command);

    void update(uint32_t now_ms);

private:
    uint8_t rx_buffer[sizeof(MotorCommand_t)];
    size_t rx_count;

    uint32_t last_byte_ms;
    static constexpr uint32_t INTER_BYTE_TIMEOUT_MS = 50;
};

#endif // MOTOR_RECEIVER_H