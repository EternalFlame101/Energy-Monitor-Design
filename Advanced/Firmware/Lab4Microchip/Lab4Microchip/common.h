/*
 * common.h
 *
 * Created: 22/08/2025 3:27:29 pm
 *  Author: Johnny Vu
 */

#ifndef _COMMON_H
#define _COMMON_H

#define F_CPU 2000000UL

#include <stdint.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

/**
 * @brief Integer square root (floor) of a 64-bit unsigned integer.
 *
 * Efficient bitwise algorithm; avoids floating point, suitable for MCUs.
 *
 * @param value Unsigned 64-bit input.
 * @return int64_t floor(sqrt(value)).
 */
int64_t integer_square_root(uint64_t value);

#endif /* _COMMON_H */
