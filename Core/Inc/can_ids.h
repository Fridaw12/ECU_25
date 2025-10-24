/*
 * can_ids.h
 *
 *  Created on: May 3, 2025
 *      Author: fridawagner
 */

#ifndef INC_CAN_IDS_H_
#define INC_CAN_IDS_H_


// --- ECU → Inverter / Other Modules ---
#define CAN_ID_TORQUE_COMMAND     0x210  // Torque command to MCU
#define CAN_ID_LOGGER             0x212  // Logger switch state
#define CAN_ID_TEMP_MODE          0x213  // Cooling/temp mode
#define CAN_ID_DISP_MODE          0x215  // Dashboard display mode
#define CAN_ID_TEST_MESSAGE       0x447  // CAN2 test message

// --- ECU → Fault / Status Messages ---
#define CAN_ID_APPS_OK            0x248  // APPS plausibility OK
#define CAN_ID_APPS_FAULT         0x102  // APPS plausibility fault
#define CAN_ID_BSE_OK             0x249  // BSE plausibility OK
#define CAN_ID_BSE_FAULT          0x103  // BSE plausibility fault


// --- Inverter → ECU ---
#define CAN_ID_MCU_FEEDBACK       0x191  // Inverter sending iq, id, vd, vq, RPM, Vdc

// --- AMS (Battery) → ECU ---
#define CAN_ID_AMS_FEEDBACK       0x201  // Battery voltage and current limits

// --- Temperature Module → ECU ---
#define CAN_ID_TEMP_FEEDBACK      0x215  // Temperature module status (Rx)




#endif /* INC_CAN_IDS_H_ */
