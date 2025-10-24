/*
 * pin_mode_toggle.c
 *
 *  Created on: May 26, 2025
 *      Author: fridawagner
 */


#include "plausibility_checks.h"
#include "main.h"
#include "vehicle_structs.h"
#include "can_custom.h"
#include <stdbool.h>


// Unified car state structure declared globally
extern Vehicle_t car;


// ----------------------- local varable definitions ---------------------

// Internal RTDS state
static bool rtds_mode = false;
static uint16_t rtds_time = 0;
#define RTDS_DURATION 200  // called at 100 Hz, 2 seconds led call   ///// DAY2 EDIT

// Tracks RTD activation transition
static bool was_ready_to_drive = false;


// for the startup led sequence2
int Startup_mode = 0;
static uint16_t Startup_time = 0;
#define Startup_maxtime 100  // adjust based on your required duration
static uint16_t Startup_first_run = 1;     ///// DAY2 EDIT

typedef enum {
    RTD_IDLE,        // not in RTD
    RTD_RFE_ASSERTED,// RFE has been driven LOW
    RTD_DONE         // both asserted, nothing more to do
} RTD_State_t;

// one state var + one timestamp
static RTD_State_t rfe_run_state = RTD_IDLE;
static uint32_t     rtd_ts    = 0;


// ----------------------- activate pin state ---------------------


/* Trigger the RTD sound */
void activate_ready_to_drive_sound(void) {
    rtds_mode = true;
    rtds_time = 0;
    HAL_GPIO_WritePin(RTDS_ready_to_drive_sound_out_GPIO_Port, RTDS_ready_to_drive_sound_out_Pin, GPIO_PIN_SET);
}

/* Checks for rising edge of RTD and triggers buzzer */
void rtd_state_tracker(void) {
    if (car.systemstates.ready_to_drive_R2D_active && !was_ready_to_drive) {
        activate_ready_to_drive_sound();
    }
    was_ready_to_drive = car.systemstates.ready_to_drive_R2D_active;
}

void update_leds_and_outputs(void) {
    // --- Startup LED logic ---
    if (Startup_mode == 1) {
        Startup_time++;


        if (Startup_first_run == 1){   ///// DAY2 EDIT
			HAL_GPIO_WritePin(R2D_dash_GPIO_Port, R2D_dash_Pin, GPIO_PIN_SET); // Assuming these are still defined somewhere
			HAL_GPIO_WritePin(temp_BSPD_fault_dash_GPIO_Port, temp_BSPD_fault_dash_Pin, GPIO_PIN_SET);
			HAL_GPIO_WritePin(APPS_fault_dash_GPIO_Port, APPS_fault_dash_Pin, GPIO_PIN_SET);
			HAL_GPIO_WritePin(BSE_fault_dash_GPIO_Port, BSE_fault_dash_Pin, GPIO_PIN_SET);
			Startup_first_run = 0;
        }

        if (Startup_time > Startup_maxtime) {
            // End of startup sequence
            HAL_GPIO_WritePin(R2D_dash_GPIO_Port, R2D_dash_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(temp_BSPD_fault_dash_GPIO_Port, temp_BSPD_fault_dash_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(APPS_fault_dash_GPIO_Port, APPS_fault_dash_Pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(BSE_fault_dash_GPIO_Port, BSE_fault_dash_Pin, GPIO_PIN_RESET);

            Startup_mode = 0;
            Startup_time = 0;
        }

        return; // Skip normal LED logic during startup
    }

    // --- Normal operation LED logic ---

    // RTD status LED (LED4 on dashboard)
    HAL_GPIO_WritePin(R2D_dash_GPIO_Port, R2D_dash_Pin,
        car.systemstates.ready_to_drive_R2D_active ? GPIO_PIN_SET : GPIO_PIN_RESET);


    // Fault LED (LED1 on dashboard)
    HAL_GPIO_WritePin(BSE_fault_dash_GPIO_Port, BSE_fault_dash_Pin,
        car.systemstates.bse_fault_tracker ? GPIO_PIN_SET : GPIO_PIN_RESET);

	HAL_GPIO_WritePin(APPS_fault_dash_GPIO_Port, APPS_fault_dash_Pin,
		car.systemstates.apps_fault_tracker ? GPIO_PIN_SET : GPIO_PIN_RESET);


    // Pedal interlock LED (LED2 on dashboard)
    HAL_GPIO_WritePin(temp_BSPD_fault_dash_GPIO_Port, temp_BSPD_fault_dash_Pin,
        car.systemstates.pedals_interlock ? GPIO_PIN_SET : GPIO_PIN_RESET);


    // Brake light LED (LED5 on dashboard)
    HAL_GPIO_WritePin(BL_brake_light_GPIO_Port, BL_brake_light_Pin,
        car.bse.avg > car.bse.brakeMin_for_activation ? GPIO_PIN_SET : GPIO_PIN_RESET);

    // RTDS buzzer timeout
    if (rtds_mode) {
        rtds_time++;
        if (rtds_time > RTDS_DURATION) {
            rtds_mode = false;
            HAL_GPIO_WritePin(RTDS_ready_to_drive_sound_out_GPIO_Port, RTDS_ready_to_drive_sound_out_Pin, GPIO_PIN_RESET);
        }
    }

    // RFE and RUN control (car is in RTD state)
//    if (car.systemstates.ready_to_drive_R2D_active) { // reasserted every cycle!

//    	uint32_t now = HAL_GetTick();
//
//
//        HAL_GPIO_WritePin(RFE_to_mcu_out_GPIO_Port, RFE_to_mcu_out_Pin, GPIO_PIN_RESET);
//        rtd_ts    = now;
//
//        HAL_Delay(500);
//        HAL_GPIO_WritePin(RUN_to_mcu_out_GPIO_Port, RUN_to_mcu_out_Pin, GPIO_PIN_RESET);
//        HAL_Delay(7);
//    } else {
//        HAL_GPIO_WritePin(RFE_to_mcu_out_GPIO_Port, RFE_to_mcu_out_Pin, GPIO_PIN_SET);
//        HAL_GPIO_WritePin(RUN_to_mcu_out_GPIO_Port, RUN_to_mcu_out_Pin, GPIO_PIN_SET);
//}
    if (car.systemstates.ready_to_drive_R2D_active && car.systemstates.torque_allowed) {
    	        uint32_t now = HAL_GetTick();

    	        switch (rfe_run_state) {
    	            case RTD_IDLE:
    	                // 1) Assert RFE (drive line active-low) and start 500 ms timer
    	                HAL_GPIO_WritePin(RFE_to_mcu_out_GPIO_Port,
    	                                  RFE_to_mcu_out_Pin,
    	                                  GPIO_PIN_RESET);
    	                rtd_ts    = now;
    	                rfe_run_state = RTD_RFE_ASSERTED;
    	                break;

    	            case RTD_RFE_ASSERTED:
    	                // 2) After 500 ms, assert RUN
    	                if ((now - rtd_ts) >= 600) {
    	                    HAL_GPIO_WritePin(RUN_to_mcu_out_GPIO_Port,
    	                                      RUN_to_mcu_out_Pin,
    	                                      GPIO_PIN_RESET);
    	                    rtd_ts    = now;
    	                    rfe_run_state = RTD_DONE;
    	                }
    	                break;


    	            case RTD_DONE:
    	                // nothing more to do: both lines stay asserted
    	            	CAN_TQ();
//    	            	CAN_APPS(1000);
    	                break;
    	        }
    	    }


			else if (car.systemstates.ready_to_drive_R2D_active && car.systemstates.torque_allowed == false){
				car.torque.value =0;
				CAN_TQ();
//				CAN_APPS(1000);
			}
    	    else {
    	        // RTD turned off: release both lines and reset the state machine
    	        HAL_GPIO_WritePin(RFE_to_mcu_out_GPIO_Port,
    	                          RFE_to_mcu_out_Pin,
    	                          GPIO_PIN_SET);
    	        HAL_GPIO_WritePin(RUN_to_mcu_out_GPIO_Port,
    	                          RUN_to_mcu_out_Pin,
    	                          GPIO_PIN_SET);

    	        rfe_run_state = RTD_IDLE;
    	        car.torque.value =0;
    	        CAN_TQ();
//    	        CAN_APPS(1000);
    	    }
    }




