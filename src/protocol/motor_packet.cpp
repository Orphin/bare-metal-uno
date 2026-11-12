#include "protocol/motor_packet.h"

static uint16_t read_u16_be(const uint8_t* bytes)
{
    return (static_cast<uint16_t>(bytes[0]) << 8) | static_cast<uint16_t>(bytes[1]);
}

// One AVR detail: use a 32-bit signed intermediate for the subtraction, since 65536 (2^16 -1) can be
// larger than a 16-bit integer can represent.
static int16_t read_i16_be(const uint8_t* bytes)
{
    uint16_t raw = read_u16_be(bytes);

    if(raw > INT16_MAX)
    {
        return static_cast<int16_t>(static_cast<int32_t>(raw) - UINT16_MAX - 1);
    }
    else
    {
        return static_cast<int16_t>(raw);
    }
}

bool decode_motor_command(const uint8_t* packet, size_t length, MotorCommand_t& command)
{
    if (packet == nullptr)
    {
        return false; // Invalid pointer
    }
    if (length != sizeof(MotorCommand_t))
    {
        return false; // Invalid packet length
    }
    command.start_marker = packet[0]; // 1 byte
    command.packet_type  = packet[1]; // 1 byte
    command.source_id    = packet[2]; // 1 byte
    command.left_speed   = read_i16_be(&packet[3]); // 2 bytes
    command.right_speed  = read_i16_be(&packet[5]); // 2 bytes
    command.duration_ms  = read_u16_be(&packet[7]); // 2 bytes
    // Total bytes read: 1 + 1 + 1 + 2 + 2 + 2 = 9 bytes

    // The checksum is the last byte of the packet
    command.checksum = packet[9]; // 1 byte
    // Total bytes read: 9 + 1 = 10 bytes
    return true;
}

bool verify_packet_checksum(const uint8_t* packet, size_t length)
{
    if (packet == nullptr || length != sizeof(MotorCommand_t))
    {
        return false;
    }

    uint8_t calculated_checksum = 0;

    for (size_t i = 0; i < (length - 1); ++i) // Exclude the last byte (checksum)
    {
        calculated_checksum += packet[i];
    }

    return calculated_checksum == packet[length - 1]; // Compare with the last byte (checksum)
}