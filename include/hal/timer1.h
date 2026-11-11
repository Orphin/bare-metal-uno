#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

// <util/atomic.h>
// Avoid torn reads by ensuring that the return value is read atomically.

void timer1_init();

uint32_t timer1_millis();

#endif // TIMER_H