/*
 * sensor_calibration.h
 *
 *  Created on: May 27, 2025
 *      Author: fridawagner
 */

#ifndef INC_SENSOR_CALIBRATION_H_
#define INC_SENSOR_CALIBRATION_H_



#include "vehicle_structs.h"

#ifdef __cplusplus
extern "C" {
#endif

void APPS_Calibrate(APPS_t *apps);
void BSE_Calibrate(BSE_t  *bse);

#ifdef __cplusplus
}
#endif



#endif /* INC_SENSOR_CALIBRATION_H_ */
