#ifndef PWM_H
#define PWM_H

#include <avr/io.h>

#include <stdint.h>
#include "hal/gpio_types.h"

void pwm_init();

void pwm_set_duty_cycle(PwmChannel channel, uint8_t duty);

void pwm_enable(PwmChannel channel);

void pwm_disable(PwmChannel channel);

#endif // PWM_H