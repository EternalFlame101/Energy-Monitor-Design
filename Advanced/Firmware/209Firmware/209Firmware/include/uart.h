/*
 * uart.h
 *
 * Created: 21/08/2025 5:12:08 pm
 *  Author: Team 21
 */ 


#ifndef _UART_H_
#define _UART_H_

#define BAUD 9600UL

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


#endif /* UART_H_ */