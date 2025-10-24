/*
 * adc_reading.h
 *
 *  Created on: May 4, 2025
 *      Author: fridawagner
 */

#ifndef INC_ADC_READING_H_
#define INC_ADC_READING_H_

#include "stm32f7xx_hal.h"
#include <stdint.h>

// Function prototype to read a single ADC channel value
uint32_t read_adc_channel(ADC_HandleTypeDef* hadc, uint32_t channel);
void update_apps_from_adc(void);
void update_bse_from_adc(void);


#endif /* INC_ADC_READING_H_ */
