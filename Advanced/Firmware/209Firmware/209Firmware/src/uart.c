/*
 * uart.c
 *
 * Created: 21/08/2025 4:31:13 pm
 *  Author: Team 21
 */ 

#include "../include/uart.h"

void uart_init(unsigned long oscillator, unsigned long baud)
{
	UCSR0A = 0;
	UCSR0B = (1 << TXEN0);	// Transmit only
	UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);	// 8N1 async, no parity
	UBRR0 = (uint16_t) (oscillator / (16UL * baud) - 1UL);
}

void uart_transmit(uint8_t data)
{
	while (!(UCSR0A & (1 << UDRE0)))
	{
		; // Wait for empty UART data register
	}
	UDR0 = data;
}

