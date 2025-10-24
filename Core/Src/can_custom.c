/*
 * can_custom.c
 *
 *  Created on: May 2, 2025
 *      Author: fridawagner
 */

#include "can_custom.h"
#include "main.h"
#include "vehicle_structs.h"
#include "can_ids.h"

// External CAN handle (defined in main.c)
extern CAN_HandleTypeDef hcan1;

// Single global car struct for organized access
extern Vehicle_t car;

// Mailbox ID used for CAN transmission
uint32_t TxMailbox;

// Constants for torque range limits
#define MAX_TORQUE 0
#define MIN_TORQUE -32767


// Clamp macro to constrain a value within min and max bounds
#define CLAMP(val, min, max) ((val) < (min) ? (min) : ((val) > (max) ? (max) : (val)))



/*
 *******************************************
 * Generic CAN Send Wrapper
 *******************************************
 */
void CAN_Send(CAN_HandleTypeDef *hcan, uint16_t std_id, uint8_t *data, uint8_t len) {
    CAN_TxHeaderTypeDef header;
    header.IDE = CAN_ID_STD;       // Standard identifier
    header.StdId = std_id;         // Set message ID
    header.RTR = CAN_RTR_DATA;     // Data frame, not remote
    header.DLC = len;              // Data length code (bytes)

    while (HAL_CAN_GetTxMailboxesFreeLevel(hcan) < 1);  // Wait for mailbox

    if (HAL_CAN_AddTxMessage(hcan, &header, data, &TxMailbox) != HAL_OK) {
        car.canDebug.dbflt++;  // Increment debug counter on error
        Error_Handler();           // Halt on failure
    }
}




/*
 *******************************************
 * CAN Message Senders (transmit various values)
 *******************************************
 */

// Send APPS sensor values and plausibility error status
void CAN_APPS(int plausflt) {
    uint8_t data[6] = {
        car.apps.error & 0xFF, (car.apps.error >> 8) & 0xFF,
        car.apps.val1 & 0xFF, (car.apps.val1 >> 8) & 0xFF,
        car.apps.val2 & 0xFF, (car.apps.val2 >> 8) & 0xFF
    };
    CAN_Send(&hcan1, plausflt ? CAN_ID_APPS_FAULT : CAN_ID_APPS_OK, data, 6);
}

// Send BSE1 sensor plausibility data
void CAN_BSE1(int plausflt) {
    uint8_t data[6] = {
        car.bse.raw1 & 0xFF, (car.bse.raw1 >> 8) & 0xFF,
        car.bse.val1 & 0xFF, (car.bse.val1 >> 8) & 0xFF,
        car.bse.val2 & 0xFF, (car.bse.val2 >> 8) & 0xFF
    };
    CAN_Send(&hcan1, plausflt ? CAN_ID_BSE_FAULT : CAN_ID_BSE_OK, data, 6);
}

// Send BSE2 sensor plausibility data
void CAN_BSE2(int plausflt) {
    uint8_t data[6] = {
        car.bse.raw2 & 0xFF, (car.bse.raw2 >> 8) & 0xFF,
        car.bse.val1 & 0xFF, (car.bse.val1 >> 8) & 0xFF,
        car.bse.val2 & 0xFF, (car.bse.val2 >> 8) & 0xFF
    };
    CAN_Send(&hcan1, plausflt ? CAN_ID_BSE_FAULT : CAN_ID_BSE_OK, data, 6);
}


// Send BSE2 sensor plausibility data
void CAN_PEDAL_INTERLOCK(int plausflt) {
    uint8_t data[6] = {
        car.bse.avg & 0xFF, (car.bse.min_BSPD_active >> 8) & 0xFF,
        car.apps.avg & 0xFF, (car.apps.min >> 8) & 0xFF,
        car.bse.val2 & 0xFF, (car.bse.val2 >> 8) & 0xFF
    };
    CAN_Send(&hcan1, plausflt ? CAN_ID_BSE_FAULT : CAN_ID_BSE_OK, data, 6);
}

//// Send torque command to the motor controller
//void CAN_TQ(void) {
//    int16_t tq_val = CLAMP(car.torque.value, MIN_TORQUE, MAX_TORQUE);  // Clamp torque to safe range
//    uint8_t data[3] = {
//        0x90,  // Torque command identifier (custom convention)
//        tq_val & 0xFF,            // Low byte
//        (tq_val >> 8) & 0xFF      // High byte
//
//    };
//    CAN_Send(&hcan1, CAN_ID_TORQUE_COMMAND, data, 3);
//
//}



// Send torque command to the motor controller
//void CAN_TQ(void) {
//
//
//    int32_t tq_val = CLAMP(car.torque.value, MIN_TORQUE, MAX_TORQUE);  // Clamp torque to safe range
//
//
////	if (tq_val < -32767) {tq_val = -32767}
//
//    uint8_t data[3] = {
//        0x90,                      // Torque command identifier (custom convention)
//        tq_val & 0xFF,            // Low byte
//        (tq_val >> 8) & 0xFF      // High byte
//    };
//    CAN_Send(&hcan1, CAN_ID_TORQUE_COMMAND, data, 3);
//
//}

void CAN_TQ(void) {


    int16_t tq_val = CLAMP(car.torque.value, MIN_TORQUE, MAX_TORQUE);  // Clamp torque to safe range


//	if (tq_val < -32767) {tq_val = -32767}
    uint8_t data[3];
    data[0] = 0x90;
    data[1]= tq_val & 0xFF;
	data[2] = (tq_val >> 8) & 0xFF;



    CAN_Send(&hcan1, CAN_ID_TORQUE_COMMAND, data, 3);

}

// Send logger status (on/off)
void CAN_log(int logval) {
    uint8_t data[1] = { logval == 0 ? 0 : 255 };
    CAN_Send(&hcan1, CAN_ID_LOGGER, data, 1);
}

// Send cooling mode selected by rotary switch to temp module
void CAN_tempmode(void) {
    uint8_t data[1] = { car.temp.mode };
    CAN_Send(&hcan1, CAN_ID_TEMP_MODE, data, 1);
}

// Send display mode value (placeholder; should map to actual RSW display field)
void CAN_dispmode(void) {
    uint8_t data[1] = { car.temp.mode }; // Placeholder; replace with car.rsw.disp if available
    CAN_Send(&hcan1, CAN_ID_DISP_MODE, data, 1);
}

/*
 *******************************************
 * CAN1 test message
 *******************************************
 */
void CAN1_test(void) {
    uint8_t data[3] = { 0x90, 0xCD }; // Example test payload
    CAN_Send(&hcan1, 0x447, data, 2); // 0x447 ID is arbitrary; change as needed
}

/*
 *******************************************
 * MCU Initialization over CAN
 * Sends 3-byte command frames to trigger data reports
 *******************************************
 */
void CAN_MCU_read_init(void) {
    uint8_t msg[] = { 0x3D, 0x00, 10 };  // 0x3D = init code, 10 = length/parameter
    uint8_t cmds[] = { 0x27, 0x28, 0x29, 0x2A, 0x30, 0xEB, 0x8F, 0xF6 }; // Command codes

    for (int i = 0; i < sizeof(cmds); ++i) {
        msg[1] = cmds[i];  // Set command code in message
        CAN_Send(&hcan1, CAN_ID_TORQUE_COMMAND, msg, 3);  // Use same CAN ID
        while (HAL_CAN_GetTxMailboxesFreeLevel(&hcan1) < 1);  // Wait
    }
}

/*
 *******************************************
 * CAN Receive Interrupt Handler
 * Automatically called by HAL when message received
 *******************************************
 */
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan) {
    CAN_RxHeaderTypeDef rxHeader;
    uint8_t rxData[8];

    if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &rxHeader, rxData) != HAL_OK) {
        Error_Handler();  // Abort on read error
    }

    // Handle temperature value (from another module)
    if (rxHeader.StdId == 0x215) {
        car.temp.current = rxData[0];  // Update temperature from received data
    }

    // Handle MCU values (from motor controller)
    else if (rxHeader.StdId == 0x191) {
        switch (rxData[0]) {
            case 0x27: car.mcu.iq  = (int16_t)(rxData[2] << 8 | rxData[1]); break;
            case 0x28: car.mcu.id  = (int16_t)(rxData[2] << 8 | rxData[1]); break;
            case 0x29: car.mcu.vq  = (int16_t)(rxData[2] << 8 | rxData[1]); break;
            case 0x2A: car.mcu.vd  = (int16_t)(rxData[2] << 8 | rxData[1]); break;
            case 0x30: car.mcu.rpm = (int16_t)(rxData[2] << 8 | rxData[1]); break;
            case 0xEB: car.mcu.vdc = (int16_t)(rxData[2] << 8 | rxData[1]); break;
        }
    }

    // Handle AMS messages (voltage/current from battery)
    else if (rxHeader.StdId == 0x201) {
        car.ams.vdc    = (uint16_t)(rxData[0] << 8 | rxData[1]);
        car.ams.idc    = (int16_t)(rxData[2] << 8 | rxData[3]);
        car.ams.ilimp  = (int16_t)(rxData[4] << 8 | rxData[5]);
        car.ams.ilimn  = (int16_t)(rxData[6] << 8 | rxData[7]);
    }
}
