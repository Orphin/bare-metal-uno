#ifndef MOTOR_PROTOCOL_HPP
#define MOTOR_PROTOCOL_HPP

#include <stdint.h>
#include <stddef.h>


#define MAX_DURATION 1000 // Maximum duration in milliseconds
#define MIN_DURATION 50   // Minimum duration in milliseconds

#define MAX_POWER 255 // Maximum PWM value for motor speed

constexpr size_t MOTOR_CMD_PAYLOAD_SIZE = 10;
constexpr uint8_t START_MARKER = 0xAA;

// 1. Packets Identifiers: Defines WHAT the payload represents
typedef enum : uint8_t {
    PACKET_TYPE_HEARTBEAT = 0x00, // Minimal connectivity check
    PACKET_TYPE_MOTOR_CMD = 0x01, // Velocity vectors & duration
    PACKET_TYPE_SYS_CONFIG = 0x02, // Safety metrics / calibration limits
    PACKET_TYPE_ESTOP = 0xFF  // Absolute emergency override shutdown
} PacketType_t;

// 2. Control Source Identifiers: Defines WHO generated the current control state
typedef enum : uint8_t {
    SOURCE_ID_DISCONNECTED = 0x00, // Failsafe / Idle State
    SOURCE_ID_MANUAL_XBOX = 0x01, // Driver driving via BLE Gamepad
    SOURCE_ID_AUTO_SERVER = 0x02  // Autonomous brain calculation driving
} ControlSource_t;

#endif // ROBOT_PROTOCOL_HPP