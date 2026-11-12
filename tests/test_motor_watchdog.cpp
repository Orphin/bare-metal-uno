#include "devices/motor_watchdog.h"
#include "protocol/motor_packet.h"

#include <assert.h>

int main()
{

    MotorWatchdog watchdog(250); // 250 ms timeout

    assert(watchdog.is_command_valid() == false);
    // Initially, no command is valid

    watchdog.on_valid_command(1000);

    // After a valid command is received, the command should be valid
    assert(watchdog.is_command_valid() == true);

    watchdog.update(1249); // 249 ms later
    // The command should still be valid after 249 ms
    assert(watchdog.is_command_valid() == true);

    watchdog.update(1250); /// 250 ms later
    // The command should now be invalid after 250 ms
    assert(watchdog.is_command_valid() == false);

    MotorWatchdog refresh_watchdog(250);

    // First valid command at 1000 ms
    refresh_watchdog.on_valid_command(1000);
    assert(refresh_watchdog.is_command_valid());

    // 200 ms later, another valid command arrives
    refresh_watchdog.on_valid_command(1200);

    // The original deadline was 1250 ms,
    // but the new deadline is now 1450 ms.
    refresh_watchdog.update(1250);
    assert(refresh_watchdog.is_command_valid());

    // 249 ms after the most recent command
    refresh_watchdog.update(1449);
    assert(refresh_watchdog.is_command_valid());

    // Exactly 250 ms after the most recent command
    refresh_watchdog.update(1450);
    assert(!refresh_watchdog.is_command_valid());

    MotorWatchdog rollover_watchdog(250);

    // Valid command arrives shortly before rollover
    rollover_watchdog.on_valid_command(4294967200UL);
    assert(rollover_watchdog.is_command_valid());

    // 95 ms elapsed, immediately before rollover
    rollover_watchdog.update(4294967295UL);
    assert(rollover_watchdog.is_command_valid());

    // Timer wraps to zero: 96 ms elapsed
    rollover_watchdog.update(0);
    assert(rollover_watchdog.is_command_valid());

    // 249 ms elapsed across rollover
    rollover_watchdog.update(153);
    assert(rollover_watchdog.is_command_valid());

    // Exactly 250 ms elapsed: watchdog must expire
    rollover_watchdog.update(154);
    assert(!rollover_watchdog.is_command_valid());

    return 0;
}
