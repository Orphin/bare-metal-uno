#include "pwm.h"

void pwm_init()
{

    TCCR0A = 0x00; // Clear Timer/Counter Control Register A

    TCCR0B = 0x00; // Clear Timer/Counter Control Register B

    TCCR0B &= ~(1 << WGM02); // Set CTC mode (Clear Timer on Compare Match)

    

    
}