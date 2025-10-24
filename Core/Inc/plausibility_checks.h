/*
 * sensor_calc.h
 *
 *  Created on: May 26, 2025
 *      Author: fridawagner
 */

#ifndef INC_PLAUSIBILITY_CHECKS_H_
#define INC_PLAUSIBILITY_CHECKS_H_

#include "stm32f7xx_hal.h"
#include <stdint.h>


void check_pedals_interlock(void);
void check_pedals_plausibility(void);
void update_systemstates(void);

#endif /* INC_PLAUSIBILITY_CHECKS_H_ */
