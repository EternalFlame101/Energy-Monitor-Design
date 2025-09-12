/*
 * Lab4Microchip.c
 *
 * Created: 22/08/2025 3:18:12 pm
 *  Author: Johnny Vu
 */

#include "common.h"
#include "adc.h"
#include "uart.h"
#include <stdio.h>
#include <string.h> // for memcpy

/* ------------------------------- Delays -------------------------------- */
#define DELAY_1S                    _delay_ms(1000)

/* --------------------------- UART/ADC Config --------------------------- */
#define UBRR_VALUE                  ((F_CPU / (16UL * BAUD)) - 1)
#define NUMBER_OF_SAMPLES           40

int main(void)
{
    // adc_init();
    usart_init(UBRR_VALUE);
    adc_init_freerun_dual();
    sei();

    /* ----------------------------- Buffers ----------------------------- */
    int16_t adc0_values[NUMBER_OF_SAMPLES];
    int16_t adc1_values[NUMBER_OF_SAMPLES];

    int32_t voltage_values[NUMBER_OF_SAMPLES];
    int32_t current_values[NUMBER_OF_SAMPLES];

    int32_t voltage_half_values[NUMBER_OF_SAMPLES];
    int32_t current_half_values[NUMBER_OF_SAMPLES];

    int32_t voltage_ac_values[NUMBER_OF_SAMPLES];
    int32_t current_load_values[NUMBER_OF_SAMPLES];

    int32_t voltage_ac_riemann_sum_values[NUMBER_OF_SAMPLES];
    int32_t current_load_riemann_sum_values[NUMBER_OF_SAMPLES];
    int32_t instantaneous_power_riemann_sum_values[NUMBER_OF_SAMPLES];

    int64_t rms_voltage = 0;
    int32_t rms_current = 0;
    int64_t average_power = 0;

    while (1) {        
        uint8_t i = 0;
        while (i < NUMBER_OF_SAMPLES)
        {
	        if (adc_pair_ready)
	        {
		        adc_pair_ready = 0;

		        adc0_values[i] = adc_ch1_last;
		        adc1_values[i] = adc_ch0_last;

		        i++;
	        }
        }
        
        // --- Calculate results ---
        for (uint8_t i = 0; i < NUMBER_OF_SAMPLES; i++)
        {
	        adc_convert_mv(adc0_values, voltage_values, i);
	        adc_convert_mv(adc1_values, current_values, i);
	        
	        remove_offset(voltage_values, i);
	        remove_offset(current_values, i);
	         
	        voltage_convert_to_peak(voltage_values, voltage_ac_values, i);
	        current_convert_to_peak(current_values, current_load_values, i);
	        
	        get_voltage_half_samples(voltage_ac_values, voltage_half_values, i);
	        get_current_half_samples(current_load_values, current_half_values, i);
	        
	        get_voltage_ac_riemann_sum(voltage_ac_values, voltage_ac_riemann_sum_values, i);
	        get_current_load_riemann_sum(current_load_values, current_load_riemann_sum_values, i);
	        get_instantaneous_power_riemann_sum(voltage_ac_values, voltage_half_values,
	        current_load_values, current_half_values,
	        instantaneous_power_riemann_sum_values, i);
        }
		
        rms_voltage = get_rms_voltage(voltage_ac_riemann_sum_values);
        rms_current = get_rms_current(current_load_riemann_sum_values);
        average_power = get_average_power(instantaneous_power_riemann_sum_values);
		
        // Send RMS and Average values (single values) in the same format
        uart_transmit_value_json(rms_voltage);
        uart_transmit_value_json(rms_current);
        uart_transmit_value_json(average_power);
		
        // Send voltage, current, power arrays as comma-separated lists
        uart_transmit_array_json(voltage_ac_values);
        uart_transmit_array_json(current_load_values);
        uart_transmit_array_json(instantaneous_power_riemann_sum_values);
        
        DELAY_1S;
    }
}