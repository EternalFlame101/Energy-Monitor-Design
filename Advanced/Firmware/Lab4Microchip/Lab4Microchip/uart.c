/*
 * uart.c
 *
 * Created: 22/08/2025 6:47:47 pm
 *  Author: Johnny Vu
 */

#include "common.h"
#include "uart.h"
#include <stdio.h>
#include <string.h> // for memcpy

/* ------------------------------- Macros -------------------------------- */
#define ENABLE_TXEN0                (UCSR0B = (1 << TXEN0))
#define SETUP_UART_FRAME            (UCSR0C = (1 << UCSZ01) | (1 << UCSZ00))
#define CHECK_IF_UDRE0_IS_LOW       (!(UCSR0A & (1 << UDRE0)))
#define ASCII_ZERO_DECIMAL_VALUE    48
#define MAX_BUFFER_SIZE             256
#define NUMBER_OF_SAMPLES			40

/* ------------------------------ Public API ----------------------------- */

void usart_init(uint16_t ubrr)
{
    /* Set baud rate */
    UBRR0H = (uint8_t)(ubrr >> 8);
    UBRR0L = (uint8_t)(ubrr & 0xFF);

    /* Enable transmitter */
    ENABLE_TXEN0;

    /* Frame format: 8 data bits, 1 stop bit, no parity */
    SETUP_UART_FRAME;
}

void usart_transmit(uint8_t data)
{
    /* Wait for empty transmit buffer */
    while (CHECK_IF_UDRE0_IS_LOW) {
        /* spin */
    }
    UDR0 = data;
}

void usart_transmit_string(const char *str)
{
    uint8_t i = 0;
    while (str[i] != '\0') {
        usart_transmit(str[i]);
        i++;
    }
}

/* Helper function to send an array of numbers (comma separated) */
void usart_transmit_array(int32_t *data_array, int8_t length)
{
	for (int8_t i = 0; i < length; i++) {
		usart_extract_and_transmit_number(data_array[i]);
		if (i < length - 1) {
			usart_transmit_delimiter();
		}
	}
}

/* ------------------------- Send Full Data (Array) ------------------- */
void uart_transmit_array_json(int32_t *samples)
{
	// Transmit the array as a comma-separated list
	usart_transmit_array(samples, NUMBER_OF_SAMPLES);
	usart_transmit_newline();  // To separate each transmission
}

/* ------------------------- Send RMS and Average Single Value ------------------- */
void uart_transmit_value_json(int64_t value)
{
	usart_extract_and_transmit_number(value); // Send the number as ASCII
	usart_transmit_newline();    // Add newline after each value transmission
}

void usart_extract_and_transmit_number(int64_t value)
{
	char buffer[20]; // Sufficient buffer for 64-bit numbers (18 digits max)
	int i = 0;

	// Handle negative numbers
	if (value < 0) {
		usart_transmit('-');
		value = -value; // Make value positive for digit extraction
	}

	// Handle zero case
	if (value == 0) {
		usart_transmit('0');
		return;
	}

	// Convert number to ASCII
	while (value > 0) {
		buffer[i++] = (char)('0' + (value % 10)); // Extract least significant digit
		value /= 10;
	}

	// Send the digits in reverse order
	for (int j = i - 1; j >= 0; j--) {
		usart_transmit(buffer[j]);
	}
}

void usart_transmit_delimiter(void)
{
	usart_transmit(',');
	usart_transmit(' ');
}

void usart_transmit_newline(void)
{
	usart_transmit('\r');
	usart_transmit('\n');
}