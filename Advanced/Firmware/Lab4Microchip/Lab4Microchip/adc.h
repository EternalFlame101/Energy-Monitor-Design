/*
 * adc.h
 *
 * Created: 22/08/2025 3:19:50 pm
 *  Author: Johnny Vu
 */

#ifndef _ADC_H
#define _ADC_H

#include <stdint.h>
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

/**
 * @brief Initializes the ADC peripheral (polling mode).
 *
 * Sets reference voltage to AVCC and configures the ADC prescaler.
 * Use with adc_read().
 *
 * @return void
 */
void adc_init(void);

/**
 * @brief Initializes the ADC in free-running dual-channel mode (ADC0 ? ADC1) with ISR.
 *
 * - Reference: AVcc
 * - Auto trigger: Free-running
 * - Prescaler: /16
 * - Digital input on ADC0/1 disabled
 * - Alternates channels every conversion inside ISR(ADC_vect)
 *
 * NOTE: Call sei() in main after this to enable global interrupts.
 *
 * @return void
 */
void adc_init_freerun_dual(void);

/**
 * @brief Latest sampled values for ADC0 and ADC1 (10-bit).
 * Updated by the ADC ISR when running free-running mode.
 */
extern volatile uint16_t adc_ch0_last;
extern volatile uint16_t adc_ch1_last;

/**
 * @brief Flag set to 1 by the ISR when a (ADC0, ADC1) pair completes.
 * Clear it in main after consuming the pair.
 */
extern volatile uint8_t  adc_pair_ready;

/**
 * @brief Converts an ADC array element to millivolts and stores result.
 *
 * @param adc_values Array of raw ADC values.
 * @param values Output array for millivolt values.
 * @param index Index of sample to convert.
 * @return void
 */
void adc_convert_mv(uint16_t adc_values[], int32_t values[], int8_t index);

/**
 * @brief Removes the DC offset from an ADC sample.
 *
 * @param values Array of millivolt values.
 * @param index Index of sample to adjust.
 * @return void
 */
void remove_offset(int32_t values[], int8_t index);

/**
 * @brief Converts a voltage sample to peak value.
 *
 * @param voltage_values Array of instantaneous voltage values (after offset removal).
 * @param voltage_ac_values Array to store AC voltage.
 * @param index Index of sample to process.
 * @return void
 */
void voltage_convert_to_peak(int32_t voltage_values[], int32_t voltage_ac_values[], int8_t index);

/**
 * @brief Converts a current sample to peak value.
 *
 * @param current_values Array of instantaneous current values (after offset removal).
 * @param current_load_values Array to store load current.
 * @param index Index of sample to process.
 * @return void
 */
void current_convert_to_peak(int32_t current_values[], int32_t current_load_values[], int8_t index);

/**
 * @brief Calculates half-sample voltages by averaging adjacent samples.
 */
void get_voltage_half_samples(int32_t voltage_ac_values[], int32_t voltage_half_values[], int8_t index);

/**
 * @brief Calculates half-sample currents by averaging adjacent samples.
 */
void get_current_half_samples(int32_t current_load_values[], int32_t current_half_values[], int8_t index);

/**
 * @brief Computes one element of the squared voltage term for RMS (Riemann sum).
 */
void get_voltage_ac_riemann_sum(int32_t voltage_ac_values[],
                                int32_t voltage_ac_riemann_sum_values[], int8_t index);

/**
 * @brief Computes one element of the squared current term for RMS (Riemann sum).
 */
void get_current_load_riemann_sum(int32_t current_load_value[],
                                  int32_t current_load_riemann_sum_values[], int8_t index);

/**
 * @brief Computes one element of instantaneous power using trapezoidal rule.
 */
void get_instantaneous_power_riemann_sum(int32_t voltage_load_value[], int32_t voltage_half_values[],
                                         int32_t current_load_value[], int32_t current_half_values[],
                                         int32_t instantaneous_power_riemann_sum_values[], int8_t index);

/**
 * @brief Computes the RMS voltage.
 */
int64_t get_rms_voltage(int32_t voltage_ac_riemann_sum_values[]);

/**
 * @brief Computes the RMS current.
 */
int32_t get_rms_current(int32_t current_load_riemann_sum_values[]);

/**
 * @brief Computes the average power.
 */
int64_t get_average_power(int32_t instantaneous_power_riemann_sum_values[]);

#endif /* _ADC_H */