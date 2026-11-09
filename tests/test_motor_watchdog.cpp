#include "devices/motor_watchdog.h"

#include <assert.h>

MotorWatchdog watchdog(250); // 250 ms timeout


int main() {

    assert(watchdog.is_command_valid() == false);
    // Initially, no command is valid
 
    return 0;
}

