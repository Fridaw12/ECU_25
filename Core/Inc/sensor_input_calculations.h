/*
 * sensor_input_calculations.h
 *
 *  Created on: May 27, 2025
 *      Author: fridawagner
 */

#ifndef INC_SENSOR_INPUT_CALCULATIONS_H_
#define INC_SENSOR_INPUT_CALCULATIONS_H_


int16_t compute_torque(uint16_t apps_avg, float scaling, int16_t maxPos, int16_t maxNeg);
void limit_torque_rate(Torque_t *torque);
void apply_dynamic_torque_limit(Vehicle_t *v);


#endif /* INC_SENSOR_INPUT_CALCULATIONS_H_ */
