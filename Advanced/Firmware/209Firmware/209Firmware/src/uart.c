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
	digits[0] = digits[0] + ASCII_ZERO_DECIMAL_VALUE;			// Convert hundreds digit
	digits[1] = digits[1] + ASCII_ZERO_DECIMAL_VALUE;			// Convert tens digit
	digits[2] = digits[2] + ASCII_ZERO_DECIMAL_VALUE;			// Convert ones digit
}

void make_format_string(const char *label, char *buffer)
{
	uint8_t i = 0;
	while (label[i] != '\0') {
		buffer[i] = label[i];
		i++;
	}
	buffer[i] = '\0'; // Null terminate
}

void make_digits_string(uint8_t digits[3], char *buffer, uint8_t value_type)
{
	// Format: 0 = XY.Z, 1 = XYZ, 2 = X.YZ
	uint8_t i = 0;
	
	buffer[i++] = digits[0];
	if (value_type == 2) buffer[i++] = '.';		// If the value type belongs to power
	buffer[i++] = digits[1];
	if (value_type == 0) buffer[i++] = '.';		// If the value type belongs to voltage
	buffer[i++] = digits[2];
		
	buffer[i++] = '\r';
	buffer[i++] = '\n';
	buffer[i++] = '\0'; // Null terminate
}

void uart_transmit_string(const char *str)
{
	uint8_t i = 0;
	while (str[i] != '\0') {	// Print all characters in the array of strings
		uart_transmit(str[i]);
		i++;
	}
}