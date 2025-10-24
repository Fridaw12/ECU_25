/*
 * vehicle_data.c
 *
 *  Created on: May 3, 2025
 *      Author: fridawagner
 */


#include "vehicle_structs.h"

// in car struct;

//CAN_Debug_t canDebug;
//APPS_t apps;
//BSE_t bse;
//Torque_t torque;
//Temp_t temp;
//MCU_t mcu;
//AMS_t ams;
//RSW_t rsw;
//RTDS_t rtds;
//Startup_t startup;


// Car struct initialization with apps and bse zeroed
Vehicle_t car = {

	.systemstates = {
		.ready_to_drive_R2D_active = false,
		.torque_allowed = false,
		.pedals_interlock = false,
		.apps_fault = false,
		.apps_fault_tracker = false,
		.bse1_fault = false,
		.bse2_fault = false,
		.bse_fault_tracker = false,
		.TS_tractive_system_active = false

	},

    .canDebug = {
        .txData = {0},
        .rxData = {0},
        .txMailbox = 0,
        .dbflt = 0
    },
    .apps = {
        .raw1 = 0,
        .raw2 = 0,
        .val1 = 0,
        .val2 = 0,
        .avg = 0,
        .error = 0,
        .maxError = 0,
        .dz = 0,
        .min = 0,
        .x1_scaling_factor = 0.0f,
        .x2_scaling_factor = 0.0f,
        .offset = 0,
        .idle1 = 0,
        .idle2 = 0,
        .dbflt1 = 0,
        .dbflt2 = 0
    },
    .bse = {
        .raw1 = 0,
        .raw2 = 0,
        .val1 = 0,
        .val2 = 0,
        .avg = 0,
        .min_BSPD_active = 0,
        .brakeMin_for_activation = 0,
        .min_start = 0,
        .startThreshold = 0,
        //.error1 = 0,
        //.error2 = 0,
        .minError1 = 0,
        .minError2 = 0,
        .maxError1 = 0,
        .maxError2 = 0,
        .raw1_idle = 0,
        .raw2_idle = 0
    },
	.torque = {
	    .value = 0,
	    .prev = 0,
	    .maxPos = 0, // bil kan ikke rygge, maks i positiv retning er 0
	    .maxNeg = -32767, // sendes negativ torque til motor
	    .scaling = 1.0f,    // Default "Normal" mode
	    .lim = 1,
	    .mode = 0,
	    .hex = 0,
	    .canData = {0, 0},
	    .diff = 0,
	    .diffLim = 100
	},
    .temp = {
        .current = 0,
        .max = 85,
        .mode = 0
    },
    .mcu = {
        .id = 0,
        .iq = 0,
        .vd = 0,
        .vq = 0,
        .rpm = 0,
        .vdc = 0
    },
    .ams = {
        .idc = 0,
        .ilimp = 100,
        .ilimn = -50,
        .vdc = 400
    },
    .rsw = {
        .preDisp = {0},
        .disp = 0,
        .preTemp = {0},
        .temp = 0,
        .preTQlim = {0},
        .tqLim = 0,
        .preTQchar = {0},
        .tqChar = 0,
        .dispPos = 0,
        .tempPos = 0,
        .tqCharPos = 0,
        .tqLimPos = 0,
        .preDispPos = 0,
        .preTempPos = 0,
        .preTQcharPos = 0,
        .preTQlimPos = 0
    },
    .rtds = {
        .time = 0,
        .maxTime = 3000,
        .mode = false,
        .ready_to_drive_state_active = false
    },
    .led_startup = {
        .time = 0,
        .maxTime = 2000,
        .mode = false
    }
};

