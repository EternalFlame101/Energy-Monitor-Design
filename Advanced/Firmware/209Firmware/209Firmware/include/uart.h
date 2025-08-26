/*
 * uart.h
 *
 * Created: 21/08/2025 5:12:08 pm
 *  Author: Team 21
 */ 


#ifndef _UART_H_
#define _UART_H_

#define BAUD						9600UL
#define ASCII_ZERO_DECIMAL_VALUE	48

#include <avr/io.h>

/* 
 * Initialize UART
 * Inputs: unsigned long oscillator: CPU frequency
 *         unsigned long baud: baud rate
 * Outputs: void
 */
void uart_init(unsigned long oscillator, unsigned long baud);

/* 
 * Transmit data via UART
 * Inputs: uint8_t data: 8-bit data to send
 * Outputs: void
 */
void uart_transmit(uint8_t data);

/* 
 * Extracts the individual digits
 * Inputs: uint16_t value: 16-bit number to extract
 *         uint8_t digits[3]: output buffer for hundreds, tens, ones
 * Outputs: void (digits written into array)
 */
void extract_digits(uint16_t value, uint8_t digits[3]);

/* 
 * Convert digits to ASCII
 * Inputs: uint8_t digits[3] : array containing digits [hundreds, tens, ones]
 * Outputs: void (digits written into array)
 * Notes: Example: digits = {2, 5, 3} ? ascii = {50, 53, 51} 
 *		  (corresponding to characters '2', '5', '3')
 */
void convert_digits_to_ascii(uint8_t digits[3]);

/* 
 * Copy a label string into a buffer
 * Inputs: const char *label : source string (null-terminated)
 *         char *buffer      : destination buffer
 * Outputs: void (buffer is populated with label and null-terminated)
 */
void make_format_string(const char *label, char *buffer);

/* 
 * Convert digits into a formatted string
 * Inputs: uint8_t digits[3] : array of ASCII digits [hundreds, tens, ones]
 *         char *buffer      : destination buffer
 *         uint8_t format    : format selector
 *                            0 = XY.Z, 1 = XYZ, 2 = X.YZ
 * Outputs: void (buffer is populated with formatted string, a carriage return, 
			a newline character, and null-terminated)
 */
void make_digits_string(uint8_t digits[3], char *buffer, uint8_t format);

/* 
 * Transmit a null-terminated string via UART
 * Inputs: const char *str : string to transmit
 * Outputs: void
 */
void uart_transmit_string(const char *str);

#endif /* UART_H_ */