/*
 * 209Firmware.c
 *
 * Created: 21/08/2025 1:47:42 pm
 * Author : Team 21
 */ 

#include <util/delay.h>
#include "include/common.h"
#include "include/uart.h"

#define DELAY_1S				_delay_ms(1000)

#define RMS_VOLTAGE				14.5
#define PEAK_CURRENT			125
#define POWER					1.60

#define RMS_VOLTAGE_FORMAT		"RMS Voltage is: "
#define PEAK_CURRENT_FORMAT		"Peak Current is: "
#define POWER_PRE_FORMAT		"Power is: "

#define VALUE_TYPE_VOLTAGE		0
#define VALUE_TYPE_CURRENT		1
#define VALUE_TYPE_POWER		2


int main(void)
{
	// Setup UART and other variables to run the display code
	
	uart_init(F_CPU, BAUD);
	
	uint8_t scaled_rms_voltage = RMS_VOLTAGE * 10;
	uint8_t scaled_power = POWER * 100;
	
	uint8_t rms_voltage_digits[3] = {0};
	uint8_t peak_current_digits[3] = {0};
	uint8_t power_digits[3] = {0};
		
    char pre_text_buffer[18];
    char value_buffer[7];
	
    while (1) 
    {
		// Displays RMS Voltage, Peak Current and Power readings every 1 second
		
        // ---- Voltage XY.Z ----
        extract_digits(scaled_rms_voltage, rms_voltage_digits);
        convert_digits_to_ascii(rms_voltage_digits);
        make_format_string(RMS_VOLTAGE_FORMAT, pre_text_buffer);
        make_digits_string(rms_voltage_digits, value_buffer, VALUE_TYPE_VOLTAGE);

        uart_transmit_string(pre_text_buffer);
        uart_transmit_string(value_buffer);
		
        // ---- Current XYZ ----
		extract_digits(PEAK_CURRENT, peak_current_digits);
		convert_digits_to_ascii(peak_current_digits);
        make_format_string(PEAK_CURRENT_FORMAT, pre_text_buffer);
        make_digits_string(peak_current_digits, value_buffer, VALUE_TYPE_CURRENT);
		
		uart_transmit_string(pre_text_buffer);
		uart_transmit_string(value_buffer);
		
        // ---- Power X.YZ ----
		extract_digits(scaled_power, power_digits);
		convert_digits_to_ascii(power_digits);
        make_format_string(POWER_PRE_FORMAT, pre_text_buffer);
        make_digits_string(power_digits, value_buffer, VALUE_TYPE_POWER);
        
        uart_transmit_string(pre_text_buffer);
        uart_transmit_string(value_buffer);
		
		DELAY_1S;
    }
}

