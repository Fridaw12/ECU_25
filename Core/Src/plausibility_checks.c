/*
 * plausability_checks.c
 *
 *  Created on: May 26, 2025
 *      Author: fridawagner
 */


#include "plausibility_checks.h"
#include "main.h"
#include "vehicle_structs.h"
#include "can_custom.h"
#include <stdbool.h>
#include <stdlib.h>


// Unified car state structure declared globally
extern Vehicle_t car;





// ----------------------- plausability checks  ---------------------


// ---------------------------------------------------------------------------
// Fault type identifiers for reporting
// ---------------------------------------------------------------------------
typedef enum {
    FAULT_APPS,
    FAULT_BSE1,
    FAULT_BSE2
} FaultType;



// ===========================
// Plausability checks
// ===========================


// ---------------------------------------------------------------------------
// Static helper: detect APPS disagreement fault
// Same as: if (APPS_error > APPS_maxerror)
// ---------------------------------------------------------------------------
static bool detect_apps_fault(void)
{
    // car.apps.error was computed as absolute difference of val1 and val2
//	car.apps.error = abs( car.apps.val2 - car.val.raw1);
	car.apps.error = (car.apps.val1 > car.apps.val2) ?
	                         (car.apps.val1 - car.apps.val2) :
	                         (car.apps.val2 - car.apps.val1);
    return (car.apps.error > car.apps.maxError );
}

// ---------------------------------------------------------------------------
// Static helper: detect BSE1 out-of-range fault
// Same as: if (BSE1_error > BSE1_maxerror || BSE1_error < BSE1_minerror)
// car.bse.error1 holds raw BSE1 reading
// ---------------------------------------------------------------------------
static bool detect_bse1_fault(void)
{
    return (car.bse.raw1 > car.bse.maxError1 ||
            car.bse.raw1 < car.bse.minError1);
}

// ---------------------------------------------------------------------------
// Static helper: detect BSE2 out-of-range fault
// Same as: if (BSE2_error > BSE2_maxerror || BSE2_error < BSE2_minerror)
// car.bse.error2 holds raw BSE2 reading
// ---------------------------------------------------------------------------
static bool detect_bse2_fault(void)
{
    return (car.bse.raw2 > car.bse.maxError2 ||
            car.bse.raw2 < car.bse.minError2);
}

// ---------------------------------------------------------------------------
// Report a fault: replicates original actions per fault type
// Disables RTD, disallows torque, sends CAN fault, lights LEDs
// ---------------------------------------------------------------------------
static void report_fault(FaultType f)
{
    // 2) Issue CAN fault message and set corresponding LEDs
    switch (f) {
    case FAULT_APPS:
        CAN_APPS(1);  // send APPS fault, identical to old CAN_APPS(1)
        break;

    case FAULT_BSE1:
        CAN_BSE1(1); // send BSE1 fault
        break;

    case FAULT_BSE2:
        CAN_BSE2(1); // send BSE2 fault
        break;
    }

}

// ---------------------------------------------------------------------------
// Clear fault indicators when no fault present
// Sends CAN OK and resets all fault LEDs
// Mirrors original absence-of-fault behavior
// ---------------------------------------------------------------------------
static void no_faults_heartbeat(void)
{
    // CAN OK heartbeats
    //CAN_APPS(0);
    //CAN_BSE1(0);
    //CAN_BSE2(0);

}

// ---------------------------------------------------------------------------
// Internal state update logic: updates RTD and torque_allowed flags
// Applies priority rules:
// - Any fault disables everything
// - Pedals interlock allows RTD only
// - All clear allows torque
// ---------------------------------------------------------------------------
void update_systemstates(void)
{
    // Default to safe state -> allt antas å være false
    // car.systemstates.ready_to_drive_R2D_active can only be set to true when pressing the on button
    car.systemstates.torque_allowed = false;

    //car.systemstates.pedals_interlock = false;



    //bool TS_ok = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_3);
    // sjekke handshake fra batteriet
    // NB KOMMENTER INN IGJEN!!
    // NB KOMMENTER INN IGJEN!!
    // NB KOMMENTER INN IGJEN!!
    bool TS_ok = (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_3) == GPIO_PIN_SET);
    car.systemstates.TS_tractive_system_active = TS_ok;
    if(!TS_ok){
    	car.systemstates.ready_to_drive_R2D_active = false;
    	car.systemstates.torque_allowed = false;    // gamle TQ_online
    	car.torque.value         = 0;
    }



    // 1. Faults → everything off
    if (car.systemstates.apps_fault ||
        car.systemstates.bse1_fault ||
        car.systemstates.bse2_fault) {

        // 1) Disable RTD state and torque immediately
        car.systemstates.ready_to_drive_R2D_active         = false;   // gamle RTD_state
        car.systemstates.torque_allowed = false;    // gamle TQ_online
        car.torque.value         = 0;

        if(car.systemstates.apps_fault){
        	car.systemstates.apps_fault_tracker = true;
        }

        if(car.systemstates.bse1_fault || car.systemstates.bse2_fault){
        	car.systemstates.bse_fault_tracker = true;
        }



        return;
    }



//    // For testing av bare apps pedal;
//    if (car.systemstates.apps_fault) {
//    	car.systemstates.ready_to_drive_R2D_active = false;
//        return;
//    }


    // ----- KOMMENTERT UT TIL TEST ----


//    if (!car.systemstates.TS_tractive_system_active) {
//    	car.systemstates.ready_to_drive_R2D_active = false;
//        return;
//    }


    // ----- KOMMENTERT UT TIL TEST ----

    // 2. Pedals interlock → only RTD active
    // (detektere state -> kommer inn i state)
    if (car.bse.avg > car.bse.min_BSPD_active &&
        car.apps.avg > car.apps.min)
    {

        car.systemstates.pedals_interlock = true;
        // torque allowed forblir false når pedals interlock!!
        car.systemstates.torque_allowed = false; // egentlig redundant
        car.torque.value         = 0;    /// problem -> sendte ikke alltid 0 når slipper akselerasjonspedal
        return;
    }


    // (eneste mulighet å komme ut av state)
    if (car.bse.avg < car.bse.min_BSPD_active &&
            car.apps.avg < car.apps.min)
		{
		car.systemstates.pedals_interlock = false;
		car.systemstates.torque_allowed = true; // egentlig redundant      // noe som default setter denne?
		return;
		}



    // (huske state som har vært -> gjør dette hvis er i state)
    if(car.systemstates.pedals_interlock){   ///// DAY2 EDIT
    	car.torque.value         = 0;
    	return;
    }


    // 3. All clear → enable RTD and torque
    // car.systemstates.ready_to_drive_R2D_active = true;
    if (car.systemstates.ready_to_drive_R2D_active){
    	car.systemstates.torque_allowed = true;
    }


//    // 4. Enforcement: prevent invalid state (torque without RTD)
//    if (car.systemstates.torque_allowed && !car.systemstates.ready_to_drive_R2D_active) {
//        car.systemstates.ready_to_drive_R2D_active = false;
//        car.systemstates.torque_allowed = false;
//        car.torque.value = 0;
//        //Error_Handler();  // Optional: log, LED flash, or reset system
//
//    }

}


// ---------------------------------------------------------------------------
// Public API: perform full plausibility check cycle
// Call this from your main loop or timer interrupt
// ---------------------------------------------------------------------------
void check_pedals_plausibility(void)
{
    // 1. Detect fault conditions
    car.systemstates.apps_fault = detect_apps_fault();
    car.systemstates.bse1_fault = detect_bse1_fault();
    car.systemstates.bse2_fault = detect_bse2_fault();

    // 2. Handle fault reporting
    if (car.systemstates.apps_fault)  report_fault(FAULT_APPS);
    if (car.systemstates.bse1_fault)  report_fault(FAULT_BSE1);
    if (car.systemstates.bse2_fault)  report_fault(FAULT_BSE2);



    // ----- KOMMENTERT UT TIL TEST ----

    // if faults on the pedals must stop the car, click in breakpedal and press start.... fault should not be cleared live
    // deleted clear fault function replaced with ok heartbeats
//    // 3. If no faults, clear indicators and update average values
    if (!car.systemstates.apps_fault &&
        !car.systemstates.bse1_fault &&
        !car.systemstates.bse2_fault) {


        no_faults_heartbeat();
    }


//    // for testing av bare apps pedal;
//	if (!car.systemstates.apps_fault) {
//
//
//		no_faults_heartbeat();
//
//	}

    // 4. Centralized logic handles torque/R2D/LEDs/interlock
   //  update_systemstates();   moved to timer
}




