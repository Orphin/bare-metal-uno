#include "protocol/motor_receiver.h"

#include "protocol/motor_protocol.h"

MotorReceiver::MotorReceiver()
    : rx_buffer{}, rx_count(0), last_byte_ms(0) {}

bool MotorReceiver::process_byte(uint8_t byte, uint32_t now_ms, MotorCommand_t &command)
{
    update(now_ms); // Check for inter-byte timeout

    if (rx_count == 0 && byte != 0xAA)
    {
        return false;
    }

    last_byte_ms = now_ms;
    rx_buffer[rx_count++] = byte;

    if (rx_count == sizeof(MotorCommand_t))
    {
        MotorCommand_t candidate{};
        // SHORT-CIRCUIT: Verify checksum, decode, and validate in one step. Hot.
        bool valid = verify_packet_checksum(rx_buffer, sizeof(MotorCommand_t)) &&
                     decode_motor_command(rx_buffer, sizeof(MotorCommand_t), candidate) &&
                     validate_motor_command(candidate);

        if (valid)
        {
            command = candidate; // Copy the valid command to the output parameter
        }

        rx_count = 0; // Reset for the next packet
        return valid;
    }

    return false;
}

void MotorReceiver::update(uint32_t now_ms)
{
    // TODO: Check whether a partial packet exists.
    if (rx_count == 0)
    {
        return; // No partial packet to check
    }

    // TODO: Calculate elapsed time since the last byte.
    uint32_t elapsed = now_ms - last_byte_ms;

    if (elapsed >= INTER_BYTE_TIMEOUT_MS)
    {
        rx_count = 0; // Reset the buffer if timeout exceeded
    }
}

bool validate_motor_command(const MotorCommand_t &cmd)
{
    // Check start marker
    if (cmd.start_marker != 0xAA)
    {
        return false;
    }

    // Check packet type
    if (cmd.packet_type != PACKET_TYPE_MOTOR_CMD)
    {
        return false;
    }

    // Check source ID
    if (cmd.source_id != SOURCE_ID_MANUAL_XBOX && cmd.source_id != SOURCE_ID_AUTO_SERVER)
    {
        return false;
    }

    if (cmd.left_speed < -MAX_POWER || cmd.left_speed > MAX_POWER)
    {
        return false;
    }

    if (cmd.right_speed < -MAX_POWER || cmd.right_speed > MAX_POWER)
    {
        return false;
    }

    if (cmd.duration_ms > MAX_DURATION)
    {
        return false;
    }

    // If every check passes return true
    return true;
}