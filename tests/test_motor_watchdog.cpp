#include "devices/motor_watchdog.h"

#include <assert.h>


int main() {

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
 
    return 0;
}

