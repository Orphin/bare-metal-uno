
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include "protocol/motor_receiver.h"
#include "protocol/motor_packet.h"
#include "protocol/motor_protocol.h"

static constexpr size_t PACKET_SIZE = sizeof(MotorCommand_t);

// --------------------------------------------------
// Test packet construction
// --------------------------------------------------

static void update_checksum(uint8_t* packet)
{
    uint8_t sum = 0;

    for (size_t i = 0; i < PACKET_SIZE - 1; ++i)
    {
        sum += packet[i];
    }

    packet[PACKET_SIZE - 1] = sum;
}

static void make_packet(
    uint8_t* packet,
    int16_t left,
    int16_t right,
    uint16_t duration)
{
    packet[0] = 0xAA;
    packet[1] = PACKET_TYPE_MOTOR_CMD;
    packet[2] = SOURCE_ID_MANUAL_XBOX;

    packet[3] = static_cast<uint8_t>(
        static_cast<uint16_t>(left) >> 8);
    packet[4] = static_cast<uint8_t>(left);

    packet[5] = static_cast<uint8_t>(
        static_cast<uint16_t>(right) >> 8);
    packet[6] = static_cast<uint8_t>(right);

    packet[7] = static_cast<uint8_t>(duration >> 8);
    packet[8] = static_cast<uint8_t>(duration);

    update_checksum(packet);
}

// Feed a complete packet at 1 ms intervals.
// Returns true only if the final byte is accepted.
static bool feed_packet(
    MotorReceiver& receiver,
    const uint8_t* packet,
    MotorCommand_t& command,
    uint32_t start_ms = 0)
{
    bool accepted = false;

    for (size_t i = 0; i < PACKET_SIZE; ++i)
    {
        accepted = receiver.process_byte(
            packet[i],
            start_ms + static_cast<uint32_t>(i),
            command
        );

        if (i < PACKET_SIZE - 1)
        {
            assert(!accepted);
        }
    }

    return accepted;
}

// --------------------------------------------------
// Basic receiver tests
// --------------------------------------------------

static void test_ignores_noise()
{
    MotorReceiver receiver;
    MotorCommand_t command{};

    assert(!receiver.process_byte(0x12, 0, command));
    assert(!receiver.process_byte(0x55, 1, command));
    assert(!receiver.process_byte(0x00, 2, command));

    printf("[PASS] Noise ignored before start marker\n");
}

static void test_complete_packet()
{
    MotorReceiver receiver;
    MotorCommand_t command{};

    uint8_t packet[PACKET_SIZE];
    make_packet(packet, -100, 100, 250);

    assert(feed_packet(receiver, packet, command));

    assert(command.start_marker == 0xAA);
    assert(command.packet_type == PACKET_TYPE_MOTOR_CMD);
    assert(command.source_id == SOURCE_ID_MANUAL_XBOX);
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

    // Corrupt payload without updating checksum.
    packet[4] ^= 0x01;

    assert(!feed_packet(receiver, packet, command));

    printf("[PASS] Corrupted checksum rejected\n");
}

static void test_invalid_speed()
{
    MotorReceiver receiver;
    MotorCommand_t command{};

    uint8_t packet[PACKET_SIZE];
    make_packet(packet, 1000, 100, 250);

    assert(!feed_packet(receiver, packet, command));

    printf("[PASS] Out-of-range motor speed rejected\n");
}

static void test_invalid_duration()
{
    MotorReceiver receiver;
    MotorCommand_t command{};

    uint8_t packet[PACKET_SIZE];
    make_packet(packet, 100, 100, 5000);

    assert(!feed_packet(receiver, packet, command));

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

    assert(feed_packet(receiver, first, command, 100));
    assert(command.left_speed == 100);

    assert(feed_packet(receiver, second, command, 110));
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

    assert(feed_packet(receiver, valid, command, 100));

    assert(command.left_speed == 120);
    assert(command.right_speed == -120);

    assert(!feed_packet(receiver, invalid, command, 110));

    // Invalid command must not overwrite accepted data.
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

    assert(feed_packet(receiver, packet, command));

    assert(command.left_speed == 170);
    assert(command.right_speed == -170);

    printf("[PASS] Start marker inside payload handled\n");
}

// --------------------------------------------------
// Inter-byte timeout tests
// --------------------------------------------------

static void test_no_timeout_at_49ms()
{
    MotorReceiver receiver;
    MotorCommand_t command{};

    uint8_t packet[PACKET_SIZE];
    make_packet(packet, 100, -100, 250);

    bool accepted = false;

    for (size_t i = 0; i < PACKET_SIZE; ++i)
    {
        uint32_t now_ms =
            100 + static_cast<uint32_t>(i * 49);

        accepted = receiver.process_byte(
            packet[i], now_ms, command
        );

        if (i < PACKET_SIZE - 1)
        {
            assert(!accepted);
        }
    }

    assert(accepted);
    assert(command.left_speed == 100);
    assert(command.right_speed == -100);

    printf("[PASS] 49 ms gaps accepted\n");
}

static void test_exact_timeout_boundary()
{
    MotorReceiver receiver;
    MotorCommand_t command{};

    uint8_t packet[PACKET_SIZE];
    make_packet(packet, 100, 100, 250);

    // Start a partial packet.
    assert(!receiver.process_byte(packet[0], 100, command));

    // Exactly 50 ms later, packet must expire.
    assert(!receiver.process_byte(packet[1], 150, command));

    // Fresh packet should be accepted.
    assert(feed_packet(receiver, packet, command, 151));

    assert(command.left_speed == 100);
    assert(command.right_speed == 100);

    printf("[PASS] Exact 50 ms timeout boundary\n");
}

static void test_timeout_recovery()
{
    MotorReceiver receiver;
    MotorCommand_t command{};

    uint8_t packet[PACKET_SIZE];
    make_packet(packet, -150, 150, 250);

    // Receive only three bytes.
    assert(!receiver.process_byte(packet[0], 100, command));
    assert(!receiver.process_byte(packet[1], 105, command));
    assert(!receiver.process_byte(packet[2], 110, command));

    // Simulate UART inactivity.
    receiver.update(200);

    // A new complete packet should succeed.
    assert(feed_packet(receiver, packet, command, 201));

    assert(command.left_speed == -150);
    assert(command.right_speed == 150);

    printf("[PASS] Receiver recovers after timeout\n");
}

static void test_timer_rollover()
{
    MotorReceiver receiver;
    MotorCommand_t command{};

    uint8_t packet[PACKET_SIZE];
    make_packet(packet, 200, -200, 250);

    // Begin shortly before uint32_t rollover.
    const uint32_t start = UINT32_MAX - 9;

    bool accepted = false;

    for (size_t i = 0; i < PACKET_SIZE; ++i)
    {
        uint32_t now_ms =
            start + static_cast<uint32_t>(i * 5);

        accepted = receiver.process_byte(
            packet[i], now_ms, command
        );

        if (i < PACKET_SIZE - 1)
        {
            assert(!accepted);
        }
    }

    assert(accepted);
    assert(command.left_speed == 200);
    assert(command.right_speed == -200);

    printf("[PASS] Packet crosses timer rollover\n");
}

static void test_timeout_across_rollover()
{
    MotorReceiver receiver;
    MotorCommand_t command{};

    uint8_t packet[PACKET_SIZE];
    make_packet(packet, 100, 100, 250);

    // Start partial packet near timer rollover.
    const uint32_t start = UINT32_MAX - 20;

    assert(!receiver.process_byte(packet[0], start, command));

    // Elapsed time after rollover:
    // 40 - (UINT32_MAX - 20) modulo 2^32 = 61 ms.
    receiver.update(40);

    // The old packet should have expired.
    // A new complete packet must now be accepted.
    assert(feed_packet(receiver, packet, command, 41));

    assert(command.left_speed == 100);
    assert(command.right_speed == 100);

    printf("[PASS] Timeout expires across timer rollover\n");
}

// --------------------------------------------------
// Test runner
// --------------------------------------------------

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

    test_no_timeout_at_49ms();
    test_exact_timeout_boundary();
    test_timeout_recovery();
    test_timer_rollover();
    test_timeout_across_rollover();

    printf("\nAll 13 motor receiver tests passed!\n");

    return 0;
}
