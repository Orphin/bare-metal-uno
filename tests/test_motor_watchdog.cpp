#include "devices/motor_watchdog.h"

#include <assert.h>


int main() {

    MotorWatchdog watchdog(250); // 250 ms timeout

    assert(watchdog.is_command_valid() == false);
    // Initially, no command is valid

    watchdog.on_valid_command(1000);
    
    // After a valid command is received, the command should be valid
    assert(watchdog.is_command_valid() == true);
 
    return 0;
}

