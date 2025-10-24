/*
 * can_custom.h
 *
 *  Created on: May 2, 2025
 *      Author: fridawagner
 */

#ifndef INC_CAN_CUSTOM_H_
#define INC_CAN_CUSTOM_H_


#include "main.h"

#include "can_ids.h"

// Function prototypes for CAN communication
void CAN_Send(CAN_HandleTypeDef *hcan, uint16_t std_id, uint8_t *data, uint8_t len);

void CAN_APPS(int plausflt);
void CAN_BSE1(int plausflt);
void CAN_BSE2(int plausflt);
void CAN_PEDAL_INTERLOCK(int plausflt);
void CAN_TQ(void);
void CAN_log(int logval);
void CAN_tempmode(void);
void CAN_dispmode(void);
void CAN1_test(void);
void CAN_MCU_read_init(void);


#endif /* INC_CAN_CUSTOM_H_ */
