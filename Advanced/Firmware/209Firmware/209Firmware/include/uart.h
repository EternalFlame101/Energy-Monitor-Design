/*
 * uart.h
 *
 * Created: 21/08/2025 5:12:08 pm
 *  Author: Team 21
 */ 


#ifndef UART_H_
#define UART_H_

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

#endif /* UART_H_ */