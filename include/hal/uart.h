#ifndef UART_H
#define UART_H

#include <stdint.h>

#define F_CPU 16000000UL // 16MHz

// Function to initialize UART with a specified baud rate
void uart_init(uint32_t baud_rate);

void uart_write_byte(uint8_t data);

uint8_t uart_read_byte();

bool uart_try_read_byte(uint8_t* received_byte);

#endif // UART_H