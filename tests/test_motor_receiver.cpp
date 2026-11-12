#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "protocol/motor_receiver.h"
#include "protocol/motor_packet.h"
#include "protocol/motor_protocol.h"

static constexpr size_t PACKET_SIZE = sizeof(MotorCommand_t);

// Calculate the checksum for a synthetic test packet.
static void update_checksum(uint8_t* packet)
{
    uint8_t sum = 0;

    for (size_t i = 0; i < PACKET_SIZE - 1; ++i)
    {
        sum += packet[i];
    }

    packet[PACKET_SIZE - 1] = sum;
}

// Create a valid motor command packet.
static void make_packet(uint8_t* packet,
                        int16_t left,
                        int16_t right,
                        uint16_t duration)
{
    packet[0] = 0xAA;
    packet[1] = PACKET_TYPE_MOTOR_CMD;
    packet[2] = SOURCE_ID_MANUAL_XBOX;

    packet[3] = static_cast<uint8_t>(
        static_cast<uint16_t>(left) >> 8
    );
    packet[4] = static_cast<uint8_t>(left);

    packet[5] = static_cast<uint8_t>(
        static_cast<uint16_t>(right) >> 8
    );
    packet[6] = static_cast<uint8_t>(right);

    packet[7] = static_cast<uint8_t>(duration >> 8);
    packet[8] = static_cast<uint8_t>(duration);

    update_checksum(packet);
}

static void test_ignores_noise()
{
    MotorReceiver receiver;
    MotorCommand_t command{};

    assert(!receiver.process_byte(0x12, command));
    assert(!receiver.process_byte(0x55, command));
    assert(!receiver.process_byte(0x00, command));

    printf("[PASS] Noise ignored before start marker\n");
}

static void test_complete_packet()
{
    MotorReceiver receiver;
    MotorCommand_t command{};

    uint8_t packet[PACKET_SIZE];
    make_packet(packet, -100, 100, 250);

    for (size_t i = 0; i < PACKET_SIZE - 1; ++i)
    {
        assert(!receiver.process_byte(packet[i], command));
    }

    assert(receiver.process_byte(packet[PACKET_SIZE - 1], command));

    assert(command.left_speed == -100);
    assert(command.right_speed == 100);
    assert(command.duration_ms == 250);

    printf("[PASS] Packet accepted on byte 10\n");
}

static void test_corrupted_checksum()
{
    MotorReceiver receiver;
    MotorCommand_t command{};

    uint8_t packet[PACKET_SIZE];
    make_packet(packet, 100, 100, 250);

    packet[4] ^= 0x01; // Corrupt payload after checksum generation.

    for (size_t i = 0; i < PACKET_SIZE; ++i)
    {
        assert(!receiver.process_byte(packet[i], command));
    }

    printf("[PASS] Corrupted checksum rejected\n");
}

static void test_invalid_speed()
{
    MotorReceiver receiver;
    MotorCommand_t command{};

    uint8_t packet[PACKET_SIZE];
    make_packet(packet, 1000, 100, 250);

    for (size_t i = 0; i < PACKET_SIZE; ++i)
    {
        assert(!receiver.process_byte(packet[i], command));
    }

    printf("[PASS] Out-of-range motor speed rejected\n");
}

static void test_invalid_duration()
{
    MotorReceiver receiver;
    MotorCommand_t command{};

    uint8_t packet[PACKET_SIZE];
    make_packet(packet, 100, 100, 5000);

    for (size_t i = 0; i < PACKET_SIZE; ++i)
    {
        assert(!receiver.process_byte(packet[i], command));
    }

    printf("[PASS] Excessive duration rejected\n");
}

static void test_consecutive_packets()
{
    MotorReceiver receiver;
    MotorCommand_t command{};

    uint8_t first[PACKET_SIZE];
    uint8_t second[PACKET_SIZE];

    make_packet(first, 100, 100, 250);
    make_packet(second, -150, 150, 250);

    bool first_accepted = false;
    bool second_accepted = false;

    for (size_t i = 0; i < PACKET_SIZE; ++i)
    {
        first_accepted = receiver.process_byte(first[i], command);
    }

    assert(first_accepted);
    assert(command.left_speed == 100);

    for (size_t i = 0; i < PACKET_SIZE; ++i)
    {
        second_accepted = receiver.process_byte(second[i], command);
    }

    assert(second_accepted);
    assert(command.left_speed == -150);
    assert(command.right_speed == 150);

    printf("[PASS] Consecutive packets accepted\n");
}

static void test_preserve_last_valid_command()
{
    MotorReceiver receiver;
    MotorCommand_t command{};

    uint8_t valid[PACKET_SIZE];
    uint8_t invalid[PACKET_SIZE];

    make_packet(valid, 120, -120, 250);
    make_packet(invalid, 1000, 100, 250);

    for (size_t i = 0; i < PACKET_SIZE; ++i)
    {
        receiver.process_byte(valid[i], command);
    }

    assert(command.left_speed == 120);
    assert(command.right_speed == -120);

    for (size_t i = 0; i < PACKET_SIZE; ++i)
    {
        assert(!receiver.process_byte(invalid[i], command));
    }

    assert(command.left_speed == 120);
    assert(command.right_speed == -120);
    assert(command.duration_ms == 250);

    printf("[PASS] Last valid command preserved\n");
}

static void test_payload_contains_start_marker()
{
    MotorReceiver receiver;
    MotorCommand_t command{};

    uint8_t packet[PACKET_SIZE];

    // 0x00AA = 170, a valid motor speed.
    make_packet(packet, 170, -170, 250);

    bool accepted = false;

    for (size_t i = 0; i < PACKET_SIZE; ++i)
    {
        accepted = receiver.process_byte(packet[i], command);
    }

    assert(accepted);
    assert(command.left_speed == 170);
    assert(command.right_speed == -170);

    printf("[PASS] Start marker inside payload handled\n");
}

int main()
{
    printf("\n=== Motor Receiver Tests ===\n");

    test_ignores_noise();
    test_complete_packet();
    test_corrupted_checksum();
    test_invalid_speed();
    test_invalid_duration();
    test_consecutive_packets();
    test_preserve_last_valid_command();
    test_payload_contains_start_marker();

    printf("All motor receiver tests passed!\n");

    return 0;
}
