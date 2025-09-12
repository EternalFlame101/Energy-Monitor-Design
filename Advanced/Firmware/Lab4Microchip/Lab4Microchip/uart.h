/*
 * uart.h
 *
 * Created: 22/08/2025 6:48:03 pm
 *  Author: Johnny Vu
 */

#ifndef _UART_H
#define _UART_H

#define BAUD 9600
#define NUMBER_OF_SAMPLES           40

#include <stdint.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

/**
 * @brief Initialize USART0.
 *
 * Sets baud rate, enables transmitter, 8 data bits, 1 stop bit, no parity.
 *
 * @param ubrr Precomputed UBRR value from F_CPU and BAUD.
 */
void usart_init(uint16_t ubrr);

/**
 * @brief Transmit one byte via USART0 (blocking).
 *
 * @param data Byte to transmit.
 */
void usart_transmit(uint8_t data);

/**
 * @brief Transmit a C string via USART0.
 *
 * @param str Null-terminated string.
 */
void usart_transmit_string(const char *str);

/**
 * @brief Extract and transmit a non-negative decimal value (0–9999) as ASCII.
 *
 * @param value signed integer to transmit.
 */
void usart_extract_and_transmit_number(int64_t value);

/**
 * @brief Transmit a comma and space as delimiter.
 */
void usart_transmit_delimiter(void);

/**
 * @brief Transmit newline (CRLF).
 */
void usart_transmit_newline(void);

/**
 * @brief Send an array of voltage samples (comma-separated).
 *
 * @param voltage_samples Array of voltage samples (40 points).
 */
void usart_transmit_array(int64_t *data_array, int8_t length);

/**
 * @brief Send full array of data (voltage, current, or power) as comma-separated values.
 *
 * @param samples Array of voltage, current, or power samples.
 */
void uart_transmit_array_json(int64_t *samples);

/**
 * @brief Send a single value (e.g., RMS or average) as a comma-separated value.
 *
 * @param value Single value (e.g., RMS voltage).
 */
void uart_transmit_value_json(int64_t value);

#endif /* _UART_H */