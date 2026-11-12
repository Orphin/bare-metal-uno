#include <avr/io.h>
#include "hal/uart.h"

void uart_init(uint32_t baud_rate)
{

    UCSR0A &= ~(1 << U2X0); // Disable double speed mode for standard baud rate calculation
    if (baud_rate == 0)
    {
        // Change later to an error handling mechanism

        // Handle invalid baud rate (e.g., set to a default value or return an error)
        baud_rate = 9600; // Default to 9600 if invalid
    }


    // Calculate the UBRR (USART Baud Rate Register) value
    uint16_t ubrr_value = (F_CPU / (16UL * baud_rate)) - 1;

    // Set the baud rate
    UBRR0H = static_cast<uint8_t>(ubrr_value >> 8);
    UBRR0L = static_cast<uint8_t>(ubrr_value);

    // Enable transmitter and receiver
    UCSR0B = (1 << RXEN0) | (1 << TXEN0);

    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00); // Set frame format: 8 data bits, 1 stop bit
}

void uart_write_byte(uint8_t data)
{
    while (!(UCSR0A & (1 << UDRE0)))
    {
        // Wait until the transmit buffer is empty
    }

    UDR0 = data; // Write the byte
}


// Function to read a byte from UART (blocking)
uint8_t uart_read_byte()
{
    while (!(UCSR0A & (1 << RXC0)))
    {
        // Wait until data is received
    }

    return UDR0; // Read the received byte
}

// Function to try reading a byte from UART (non-blocking)
bool uart_try_read_byte(uint8_t* received_byte)
{
    if (received_byte == nullptr)
    {
        return false; // Invalid pointer
    }
    if (UCSR0A & (1 << RXC0))
    {
        *received_byte = UDR0;  // Read the received byte
        return true;            // Data was available
    }
    else
    {
        return false; // No data available
    }
}