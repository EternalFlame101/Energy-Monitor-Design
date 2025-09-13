/*
 * adc.c
 *
 * Created: 22/08/2025 3:19:06 pm
 *  Author: Johnny Vu
 */

#include "common.h"
#include "adc.h"

/* ---------------------------- Polling Macros ---------------------------- */
#define SETUP_ADMUX                         ADMUX |= (1 << REFS0) | (1 << MUX1)
#define SETUP_ADCSRA                        ADCSRA |= (1 << ADEN) | (1 << ADPS2)

#define CLEAR_CHANNEL                       ADMUX &= 0xF0
#define SET_CHANNEL_TO_CONVERT              ADMUX |= channel
#define ENABLE_ADSC                         ADCSRA |= (1 << ADSC)
#define CHECK_IF_ADIF_IS_LOW                (!(ADCSRA & (1 << ADIF)))

/* ------------------------- Free-Run/ISR Macros -------------------------- */
#define SETUP_ADMUX_FREERUN                 ADMUX  = (1 << REFS0) | 0x00    /* AVcc, ADC0 */
#define SETUP_ADCSRB_FREERUN				ADCSRB = 0x00 /* Free-running */
#define DISABLE_DIGITAL_INPUT_ADC0_ADC1     DIDR0  = (1 << ADC0D) | (1 << ADC1D)
#define SETUP_ADCSRA_FREERUN                ADCSRA = (1 << ADEN) | (1 << ADATE) | (1 << ADIE) | (1 << ADPS2)
#define START_CONVERSION                    ADCSRA |= (1 << ADSC)

#define SET_CHANNEL_ADC0                    ADMUX  = (ADMUX & 0xF0) | 0x00
#define SET_CHANNEL_ADC1                    ADMUX  = (ADMUX & 0xF0) | 0x01

/* ------------------------------- Constants ------------------------------ */
#define DELAY_1MS                           _delay_ms(1)

#define VOLTAGE_REFERENCE_MV                5000
#define MAX_VALUE_RANGE                     1023
#define VOLTAGE_OFFSET_MV                   2500
#define VOLTAGE_RMS_FACTOR                  14.1
#define CURRENT_RMS_FACTOR                  2

#define NUMBER_OF_SAMPLES                   40
#define SAMPLING_TIME_NUMERATOR             104
#define SAMPLING_TIME_DENOMINATOR           1000000UL

#define VOLTAGE_FORMATTING_SCALER           100
#define CURRENT_FORMATTING_SCALER           10
#define POWER_FORMATTING_SCALER             100000

/* ------------------------- ISR-Visible State ---------------------------- */
volatile uint16_t adc_ch0_last = 0;
volatile uint16_t adc_ch1_last = 0;
volatile uint8_t  adc_pair_ready = 0;

void adc_init(void) {
    /* Select AVCC as reference, ADC2 as default channel */
    SETUP_ADMUX;
    /* Enable ADC, prescaler = 16 (for 2/3 MHz system clock -> ~125–187.5 kHz ADC clock) */
    SETUP_ADCSRA;
}

/* =========================== Free-Running + ISR ========================= */

void adc_init_freerun_dual(void) {
    /* AVcc reference, start on ADC0 */
    SETUP_ADMUX_FREERUN;
	/* Free-running trigger source */
	SETUP_ADCSRB_FREERUN;
    /* Reduce noise/power on ADC0/ADC1 */
    DISABLE_DIGITAL_INPUT_ADC0_ADC1;
    /* Enable ADC, Auto Trigger, Interrupt; Prescaler /16 */
    SETUP_ADCSRA_FREERUN;
    /* Kick off first conversion on channel 0 */
    START_CONVERSION;
}

/**
 * @brief ADC conversion complete ISR (free-running).
 *
 * Alternates channel 0 <-> 1, stores latest sample for each,
 * and sets adc_pair_ready after completing a pair.
 */
ISR(ADC_vect) {
	static uint8_t current_channel = 0; // 0 => ADC0, 1 => ADC1
	uint16_t v = ADC;

	if (current_channel == 0) {
		adc_ch0_last = v;

		// optional: set PC5 high at start of pair
		// SET_PC5_HIGH;

		SET_CHANNEL_ADC1;
		current_channel = 1;
		} else {
		adc_ch1_last = v;

		// optional: clear PC5 low at end of pair
		// SET_PC5_LOW;

		adc_pair_ready = 1;  // pair ready
		SET_CHANNEL_ADC0;
		current_channel = 0;
	}
}

/* =============================== Utilities ============================== */

void adc_convert_mv(uint16_t adc_values[], int32_t values[], int8_t index) {
    values[index] = (adc_values[index] * (int32_t)(VOLTAGE_REFERENCE_MV)) / MAX_VALUE_RANGE;
}

void remove_offset(int32_t values[], int8_t index) {
    values[index] = values[index] - VOLTAGE_OFFSET_MV;
}

void voltage_convert_to_peak(int32_t voltage_values[], int32_t voltage_ac_values[], int8_t index) {
    voltage_ac_values[index] = voltage_values[index] * VOLTAGE_RMS_FACTOR;
}

void current_convert_to_peak(int32_t current_values[], int32_t current_load_values[], int8_t index) {
    current_load_values[index] = current_values[index] * CURRENT_RMS_FACTOR;
}

void get_voltage_half_samples(int32_t voltage_ac_values[], int32_t voltage_half_values[], int8_t index) {
    if (index != NUMBER_OF_SAMPLES - 1) {
        voltage_half_values[index] = (voltage_ac_values[index] + voltage_ac_values[index + 1]) / 2;
    } else {
        voltage_half_values[index] = voltage_ac_values[index];
    }
}

void get_current_half_samples(int32_t current_load_values[], int32_t current_half_values[], int8_t index) {
    if (index != 0) {
        current_half_values[index] = (current_load_values[index - 1] + current_load_values[index]) / 2;
    } else {
        current_half_values[index] = current_load_values[index];
    }
}

void get_voltage_ac_riemann_sum(int32_t voltage_ac_values[], int32_t voltage_ac_riemann_sum_values[], int8_t index) {
    voltage_ac_riemann_sum_values[index] = (voltage_ac_values[index] * voltage_ac_values[index]);
}

void get_current_load_riemann_sum(int32_t current_load_values[], int32_t current_load_riemann_sum_values[], int8_t index) {
    current_load_riemann_sum_values[index] = (current_load_values[index] * current_load_values[index]);
}

void get_instantaneous_power_riemann_sum(int32_t voltage_ac_values[], int32_t voltage_half_values[],
                                         int32_t current_load_values[], int32_t current_half_values[],
                                         int32_t instantaneous_power_riemann_sum_values[], int8_t index) {
    /* Apply trapezoidal rule calculation for all valid indices */
    if (index >= 1 && index < NUMBER_OF_SAMPLES - 1) {
        instantaneous_power_riemann_sum_values[index] = ((int64_t)voltage_ac_values[index] * current_half_values[index]) +
                                                        ((int64_t)voltage_half_values[index] * current_load_values[index]);
    } else {
        /* Set boundary values to 0 since they're not used in trapezoidal integration */
        instantaneous_power_riemann_sum_values[index] = 0;
    }
}

int64_t get_rms_voltage(int32_t voltage_ac_riemann_sum_values[]) {
    int64_t rms_voltage = 0;

    for (int i = 0; i < NUMBER_OF_SAMPLES; i++) {
        rms_voltage = rms_voltage + (int64_t)voltage_ac_riemann_sum_values[i];
    }

    rms_voltage = integer_square_root(rms_voltage / NUMBER_OF_SAMPLES) / VOLTAGE_FORMATTING_SCALER;
    return rms_voltage;
}

int32_t get_peak_current(int32_t current_load_riemann_sum_values[]) {
    int32_t rms_current = 0;

    for (int i = 0; i < NUMBER_OF_SAMPLES; i++) {
        rms_current = rms_current + current_load_riemann_sum_values[i];
    }

    rms_current = integer_square_root(rms_current / NUMBER_OF_SAMPLES) / CURRENT_FORMATTING_SCALER;
    return rms_current;
}

int64_t get_average_power(int32_t instantaneous_power_riemann_sum_values[]) {
    int64_t average_power = 0;

    /* Sum only the valid trapezoidal integration values (indices 1 to N-2) */
    for (int i = 1; i < NUMBER_OF_SAMPLES - 1; i++) {
        average_power += instantaneous_power_riemann_sum_values[i];
    }

    /* Apply the correct trapezoidal integration formula and scaling */
    average_power = average_power / (2 * (NUMBER_OF_SAMPLES - 2)) / POWER_FORMATTING_SCALER;
    return average_power;
}
