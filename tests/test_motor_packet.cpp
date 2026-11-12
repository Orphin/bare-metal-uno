
#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "protocol/motor_packet.h"

static void test_valid_checksum()
{
    const uint8_t packet[10] = {
        0xAA, 0x01, 0x01,
        0x00, 0x64,
        0x00, 0x64,
        0x00, 0xFA,
        0x6E
    };

    assert(verify_packet_checksum(packet, sizeof(packet)));
    printf("[PASS] Valid checksum\n");
}

static void test_invalid_checksum()
{
    const uint8_t packet[10] = {
        0xAA, 0x01, 0x01,
        0x00, 0x65, // Corrupted byte
        0x00, 0x64,
        0x00, 0xFA,
        0x6E
    };

    assert(!verify_packet_checksum(packet, sizeof(packet)));
    printf("[PASS] Corrupted checksum rejected\n");
}

static void test_checksum_invalid_inputs()
{
    const uint8_t packet[10] = {};

    assert(!verify_packet_checksum(nullptr, 10));
    assert(!verify_packet_checksum(packet, 9));
    assert(!verify_packet_checksum(packet, 11));

    printf("[PASS] Invalid checksum inputs rejected\n");
}

static void test_decode_signed_speeds()
{
    const uint8_t packet[10] = {
        0xAA, 0x01, 0x01,
        0xFF, 0x9C, // Left: -100
        0x00, 0x64, // Right: +100
        0x00, 0xFA, // Duration: 250 ms
        0xA5
    };

    MotorCommand_t command{};

    assert(decode_motor_command(
        packet, sizeof(packet), command
    ));

    assert(command.start_marker == 0xAA);
    assert(command.packet_type == 0x01);
    assert(command.source_id == 0x01);
    assert(command.left_speed == -100);
    assert(command.right_speed == 100);
    assert(command.duration_ms == 250);
    assert(command.checksum == 0xA5);

    printf("[PASS] Signed motor speed decoding\n");
}

static void test_signed_boundaries()
{
    const uint8_t packet[10] = {
        0xAA, 0x01, 0x01,
        0x80, 0x00, // INT16_MIN: -32768
        0x7F, 0xFF, // INT16_MAX: +32767
        0x00, 0x01,
        0x00
    };

    MotorCommand_t command{};

    assert(decode_motor_command(
        packet, sizeof(packet), command
    ));

    assert(command.left_speed == INT16_MIN);
    assert(command.right_speed == INT16_MAX);
    assert(command.duration_ms == 1);

    printf("[PASS] Signed 16-bit boundaries\n");
}

static void test_decode_invalid_inputs()
{
    const uint8_t packet[10] = {};
    MotorCommand_t command{};

    assert(!decode_motor_command(nullptr, 10, command));
    assert(!decode_motor_command(packet, 9, command));
    assert(!decode_motor_command(packet, 11, command));

    printf("[PASS] Invalid decoder inputs rejected\n");
}

int main()
{
    printf("\n=== Motor Packet Tests ===\n");

    test_valid_checksum();
    test_invalid_checksum();
    test_checksum_invalid_inputs();
    test_decode_signed_speeds();
    test_signed_boundaries();
    test_decode_invalid_inputs();

    printf("All motor packet tests passed!\n");
    return 0;
}
