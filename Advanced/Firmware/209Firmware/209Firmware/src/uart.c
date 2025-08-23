/*
 * uart.c
 *
 * Created: 21/08/2025 4:31:13 pm
 *  Author: Team 21
 */ 

#include "../include/common.h"
#include "../include/uart.h"

void uart_init(unsigned long cpu_frequency, unsigned long baud)
{
	UCSR0A = 0;
	UCSR0B = (1 << TXEN0);	// Transmit only
	UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);	// 8 data bits, one stop bit, asynchronous, no parity
	UBRR0 = (uint16_t) (cpu_frequency / (16UL * baud) - 1UL);
}

void uart_transmit(uint8_t data)
{
	while (!(UCSR0A & (1 << UDRE0)))
	{
		; // Wait for empty UART data register
	}
	
	UDR0 = data;
}

void extract_digits(uint16_t value, uint8_t digits[3])
{
	digits[0] = (value / 100) % 10;		// Extract hundreds digit
	digits[1] = (value / 10) % 10;		// Extract tens digit
	digits[2] = value % 10;				// Extract ones digit
}

void convert_digits_to_ascii(uint8_t digits[3])
{
	digits[0] = digits[0] + 48;			// Convert hundreds digit
	digits[1] = digits[1] + 48;			// Convert tens digit
	digits[2] = digits[2] + 48;			// Convert ones digit
}
