/*
 * adc_reading.c
 *
 *  Created on: May 4, 2025
 *      Author: fridawagner
 *
 *  This file contains ADC reading routines that populate car
 structs.
 *  It centralizes and abstracts raw ADC handling, enabling better code reuse,
 *  consistency, and maintainability.
 */

#include "adc_reading.h"
#include "main.h"
#include "vehicle_structs.h"

// External references to hardware peripherals
extern ADC_HandleTypeDef hadc1;
extern ADC_HandleTypeDef hadc2;

// Unified car state structure declared globally
extern Vehicle_t car;

/**
 * @brief Reads a single ADC value from the specified ADC instance and channel.
 *        This is a generic helper that avoids redundant HAL ADC boilerplate.
 *
 * @param hadc Pointer to the ADC handle (e.g., &hadc1 or &hadc2)
 * @param channel ADC channel to read from (e.g., ADC_CHANNEL_4)
 * @return uint32_t: Converted ADC value (12-bit) or error code (0xFFFFFFFF...)
 */
uint32_t read_adc_channel(ADC_HandleTypeDef *hadc, uint32_t channel)
{
    ADC_ChannelConfTypeDef sConfig = {0};
    uint32_t val = 0;

    // Configure the selected ADC channel
    sConfig.Channel = channel;
    sConfig.Rank = ADC_REGULAR_RANK_1;
    sConfig.SamplingTime = ADC_SAMPLETIME_15CYCLES;

    // Apply channel configuration
    if (HAL_ADC_ConfigChannel(hadc, &sConfig) != HAL_OK) {
        return 0xFFFFFFFF;  // Configuration error
    }

    // Start the ADC conversion
    if (HAL_ADC_Start(hadc) != HAL_OK) {
        return 0xFFFFFFFE;  // Start error
    }

    // Crude delay to let conversion stabilize (if needed)
    for (volatile int i = 0; i < 10000; i++);

    // Wait for conversion to complete
    if (HAL_ADC_PollForConversion(hadc, 100) != HAL_OK) {
        HAL_ADC_Stop(hadc);
        return 0xFFFFFFFD;  // Timeout
    }

    // Retrieve the result
    val = HAL_ADC_GetValue(hadc);
    HAL_ADC_Stop(hadc);

    return val;
}

/**
 * @brief Updates the APPS (accelerator pedal) sensor struct with live ADC data.
 *        Performs raw reads, scaling to percentage, plausibility check and stats.
 */
void update_apps_from_adc(void)
{
    // Read raw values from the two APPS channels
    car.apps.raw1 = (uint16_t)read_adc_channel(&hadc1, ADC_CHANNEL_2);  // APPS1 on PA2, (ADC1) channel 2
    car.apps.raw2 = (uint16_t)read_adc_channel(&hadc2, ADC_CHANNEL_5);  // APPS2 on PA5, (ADC2) channel 5

    // Count debug fault if raw reading falls below idle threshold
    if (car.apps.raw1 <= car.apps.idle1) car.apps.dbflt1++;
    if (car.apps.raw2 <= car.apps.idle2) car.apps.dbflt2++;

    // Convert raw to travel percentage (0–10000 range)
    car.apps.val1 = (uint16_t)((car.apps.raw1 - car.apps.idle1) * car.apps.x1_scaling_factor);
    car.apps.val2 = (uint16_t)((car.apps.raw2 - car.apps.idle2) * car.apps.x2_scaling_factor);

    // Prevent overflow artifacts
    if (car.apps.val1 > 15000) car.apps.val1 = 0;
    if (car.apps.val2 > 15000) car.apps.val2 = 0;

    // Compute average pedal travel and sensor disagreement
    car.apps.avg = (car.apps.val1 + car.apps.val2) / 2;

//    car.apps.error = (car.apps.val1 > car.apps.val2) ?
//                         (car.apps.val1 - car.apps.val2) :
//                         (car.apps.val2 - car.apps.val1);
}

/**
 * @brief Updates the BSE (brake sensor) struct with ADC readings and derived values.
 *        Computes travel and stores raw for plausibility/error evaluation.
 */
void update_bse_from_adc(void)
{
    // Read raw ADC values from BSE sensors
    car.bse.raw1 = (uint16_t)read_adc_channel(&hadc2, ADC_CHANNEL_4);   // BSE1 on PA4 (ADC2) channel 4
    car.bse.raw2 = (uint16_t)read_adc_channel(&hadc1, ADC_CHANNEL_6);   // BSE2 on PA6 (ADC1) channel 6

    // Calculate sensor travel only if above idle threshold
    car.bse.val1 = (car.bse.raw1 > car.bse.raw1_idle) ? (car.bse.raw1 - car.bse.raw1_idle) : 0;
    car.bse.val2 = (car.bse.raw2 > car.bse.raw2_idle) ? (car.bse.raw2 - car.bse.raw2_idle) : 0;

    // Cap large readings to eliminate error spikes
    if (car.bse.val1 > 5000) car.bse.val1 = 0;
    if (car.bse.val2 > 5000) car.bse.val2 = 0;

    // Average the brake pressure and store raw values for fault logic
    car.bse.avg = (car.bse.val1 + car.bse.val2) / 2;


   // Maybe redundant
   //car.bse.error1 = car.bse.raw1;
    //car.bse.error2 = car.bse.raw2;
}





// ------------------------------- til senere  -------------------------------

/**
 * @brief Shifts a 7-sample buffer and inserts the latest ADC sample at the front.
 *        Used for smoothing noisy inputs like rotary switches.
 *
 * @param buffer Pointer to a 7-element uint16_t array
 * @param new_value Latest ADC value to insert
 */
static void shift_and_store(uint16_t *buffer, uint16_t new_value)
{
    // Shift elements right
    for (int i = 6; i > 0; --i) {
        buffer[i] = buffer[i - 1];
    }
    // Insert newest reading
    buffer[0] = new_value;
}

/**
 * @brief Computes the average of a uint16_t array.
 *        Intended for use with the rotary switch smoothing buffers.
 *
 * @param buffer Pointer to the array
 * @param len Number of elements
 * @return uint16_t Average value
 */
static uint16_t average_array(uint16_t *buffer, size_t len)
{
    uint32_t sum = 0;
    for (size_t i = 0; i < len; ++i) {
        sum += buffer[i];
    }
    return (uint16_t)(sum / len);
}

/**
 * @brief Updates the RSW (rotary switch) struct with averaged ADC values.
 *        Applies 7-sample moving average for each rotary input to reduce noise.
 */
void update_rsw_from_adc(void)
{
    // Update each rotary buffer with latest reading
    shift_and_store(car.rsw.preDisp, read_adc_channel(&hadc2, ADC_CHANNEL_4));     // Display mode selector
    shift_and_store(car.rsw.preTemp, read_adc_channel(&hadc2, ADC_CHANNEL_5));     // Cooling mode selector
    shift_and_store(car.rsw.preTQchar, read_adc_channel(&hadc2, ADC_CHANNEL_6));   // Torque character selector
    shift_and_store(car.rsw.preTQlim, read_adc_channel(&hadc2, ADC_CHANNEL_7));    // Torque limit selector

    // Compute averaged values
    car.rsw.disp = average_array(car.rsw.preDisp, 7);
    car.rsw.temp = average_array(car.rsw.preTemp, 7);
    car.rsw.tqChar = average_array(car.rsw.preTQchar, 7);
    car.rsw.tqLim = average_array(car.rsw.preTQlim, 7);
}
