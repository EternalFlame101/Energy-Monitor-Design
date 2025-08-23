/*
 * 209Firmware.c
 *
 * Created: 21/08/2025 1:47:42 pm
 * Author : Team 21
 */ 

#include <util/delay.h>
#include "include/common.h"
#include "include/uart.h"

#define DELAY_1S		_delay_ms(1000)
#define PeakVoltage   14.5
#define PeakCurrent   125
#define Power         1.60

int main(void)
{
    /* Replace with your application code */
	uart_init(F_CPU, BAUD);
	
	uint8_t scaled_peak_volatge = PeakVoltage * 10;
	uint8_t scaled_power = Power * 100;
	
	uint8_t voltage_digits[3] = {0};
	uint8_t current_digits[3] = {0};
	uint8_t power_digits[3] = {0};
	
    while (1) 
    {
		// Voltage XY.Z
		extract_digits(scaled_peak_volatge, voltage_digits);
		convert_digits_to_ascii(voltage_digits);
		
		uart_transmit('R');
		uart_transmit('M');
		uart_transmit('S');
		uart_transmit(' ');
		uart_transmit('V');
		uart_transmit('o');
		uart_transmit('l');
		uart_transmit('t');
		uart_transmit('a');
		uart_transmit('g');
		uart_transmit('e');
		uart_transmit(' ');
		uart_transmit('i');
		uart_transmit('s');
		uart_transmit(':');
		uart_transmit(' ');
		uart_transmit(voltage_digits[0]);
		uart_transmit(voltage_digits[1]);
		uart_transmit('.');
		uart_transmit(voltage_digits[2]);
		uart_transmit('\r');
		uart_transmit('\n');
		
		// Current XYZ
		extract_digits(PeakCurrent, current_digits);
		convert_digits_to_ascii(current_digits);
		
		uart_transmit('P');
		uart_transmit('e');
		uart_transmit('a');
		uart_transmit('k');
		uart_transmit(' ');
		uart_transmit('C');
		uart_transmit('u');
		uart_transmit('r');
		uart_transmit('r');
		uart_transmit('e');
		uart_transmit('n');
		uart_transmit('t');
		uart_transmit(' ');
		uart_transmit('i');
		uart_transmit('s');
		uart_transmit(':');
		uart_transmit(' ');
		uart_transmit(current_digits[0]);
		uart_transmit(current_digits[1]);
		uart_transmit(current_digits[2]);
		uart_transmit('\r');
		uart_transmit('\n');
		
		// Power X.YZ
		extract_digits(scaled_power, power_digits);
		convert_digits_to_ascii(power_digits);
		
		uart_transmit('P');
		uart_transmit('o');
		uart_transmit('w');
		uart_transmit('e');
		uart_transmit('r');
		uart_transmit(' ');
		uart_transmit('i');
		uart_transmit('s');
		uart_transmit(':');
		uart_transmit(' ');
		uart_transmit(power_digits[0]);
		uart_transmit('.');
		uart_transmit(power_digits[1]);
		uart_transmit(power_digits[2]);
		uart_transmit('\r');
		uart_transmit('\n');
		
		DELAY_1S;
    }
}

