#ifndef MOTOR_PACKET_HPP
#define MOTOR_PACKET_HPP

#include <stdint.h>
#include <stddef.h>

// Architecture-specific packing directive
#if defined(__GNUC__) || defined(__clang__)
#define PACKED_STRUCT __attribute__((packed))
#else
#define PACKED_STRUCT
#pragma pack(push, 1)
#endif

typedef struct PACKED_STRUCT {
    uint8_t  start_marker; // 1 byte (e.g., 0xAA)
    uint8_t  packet_type;  // 1 byte (e.g., 0x01)
    uint8_t  source_id;    // 1 byte (e.g., 0x02)
    int16_t  left_speed;   // 2 bytes
    int16_t  right_speed;  // 2 bytes
    uint16_t duration_ms;  // 2 bytes
    uint8_t  checksum;     // 1 byte
} MotorCommand_t;

#if !defined(__GNUC__) && !defined(__clang__)
#pragma pack(pop)
#endif

bool validate_motor_command(const MotorCommand_t& cmd);

bool decode_motor_command(const uint8_t* packet, size_t length, MotorCommand_t& command);

bool verify_packet_checksum(const uint8_t* packet, size_t length);

#endif // MOTOR_PACKET_HPP