/*
 * vehicle_structs.h  - Struct definitions for STM32 vehicle system
 *
 *  Created on: May 3, 2025
 *      Author: fridawagner
 *
 * This file contains well-organized typedef structs grouping related variables
 * used in vehicle control logic (APPS, BSE, Torque, etc.).
 *
 * These are used for:
 * - Logical grouping of data
 * - Easier debugging (visible in Live Watch as folders)
 * - Cleaner code
 *
 */

#ifndef INC_VEHICLE_STRUCTS_H_
#define INC_VEHICLE_STRUCTS_H_



#include <stdint.h>
#include <stdbool.h>    // <-- pull in the C99 boolean type



// ===========================
// Flags overall
// ===========================

typedef struct {
	bool ready_to_drive_R2D_active;
	bool torque_allowed;
	bool pedals_interlock;
	bool apps_fault;
	bool apps_fault_tracker;
	bool bse1_fault;
	bool bse2_fault;
	bool bse_fault_tracker;
	bool TS_tractive_system_active;           // Throttle-safety (TS) switch

} SystemStates_t;



// r2d ready to drive state
// ts_state status til batteriet
// de 3 fault verdier



// ===========================
// APPS - Accelerator Pedal
// ===========================
typedef struct {
    uint16_t raw1;         // Raw ADC reading from APPS sensor 1
    uint16_t raw2;         // Raw ADC reading from APPS sensor 2
    uint16_t val1;         // Calculated travel percentage from sensor 1
    uint16_t val2;         // Calculated travel percentage from sensor 2
    uint16_t avg;          // Average travel percentage from both sensors
    uint16_t error;        // Absolute difference between val1 and val2
    uint16_t maxError;     // Maximum allowable sensor disagreement
    uint16_t dz;           // Deadzone range to ignore small signals
    uint16_t min;          // Minimum signal to trigger torque
    float x1_scaling_factor;     // Scaling factor for sensor 1
    float x2_scaling_factor;     // Scaling factor for sensor 2
    uint16_t offset;       // Offset for normalization
    uint16_t idle1;        // Idle baseline value for sensor 1
    uint16_t idle2;        // Idle baseline value for sensor 2
    uint16_t dbflt1;       // Debug/fault counter for sensor 1 errors
    uint16_t dbflt2;       // Debug/fault counter for sensor 2 errors
} APPS_t;

// ===========================
// BSE - Brake Sensor
// ===========================
typedef struct {
    uint16_t raw1;         // Raw ADC reading from BSE sensor 1
    uint16_t raw2;         // Raw ADC reading from BSE sensor 2
    uint16_t val1;         // Calculated travel from sensor 1
    uint16_t val2;         // Calculated travel from sensor 2
    uint16_t avg;          // Average travel from both sensors
    uint16_t min_BSPD_active;          // Minimum value to activate BSPD logic
    uint16_t brakeMin_for_activation;     // Minimum value to light up brake light
    uint16_t min_start;        // minimum BSE travel to start
    uint16_t startThreshold; // Brake threshold required at startup
   // uint16_t error1;       // Deviation/error from sensor 1 maybe redundant
   // uint16_t error2;       // Deviation/error from sensor 2 maybe redunant
    uint16_t minError1;    // Minimum acceptable error for BSE1
    uint16_t minError2;    // Minimum acceptable error for BSE2
    uint16_t maxError1;    // Maximum acceptable error for BSE1
    uint16_t maxError2;    // Maximum acceptable error for BSE2
    uint16_t raw1_idle;
    uint16_t raw2_idle;
} BSE_t;

//// ===========================
//// Torque Control
//// ===========================
//typedef struct {
//    int16_t value;         // Current torque command value
//    int16_t prev;          // Previous torque value
//    uint16_t maxPos;       // Maximum positive torque limit
//    int16_t maxNeg;        // Maximum negative torque limit
//    float scaling;         // ⬅️ Pedal-to-torque scaling factor (e.g., 0.6 to 1.5)
//    uint8_t lim;           // Torque limiting enable/disable
//    uint8_t mode;          // Current torque mode (e.g., eco/sport)
//    uint16_t hex;          // Hex representation of torque for CAN
//    int8_t canData[2];     // CAN-formatted torque data
//    uint16_t diff;         // Difference from previous torque value
//    uint16_t diffLim;      // Maximum allowed torque difference
//} Torque_t;


// ===========================
// Torque Control
// ===========================
typedef struct {
    int32_t value;         // Current torque command value
    int32_t prev;          // Previous torque value
    uint16_t maxPos;       // Maximum positive torque limit
    int16_t maxNeg;        // Maximum negative torque limit
    float scaling;         // ⬅️ Pedal-to-torque scaling factor (e.g., 0.6 to 1.5)
    uint8_t lim;           // Torque limiting enable/disable
    uint8_t mode;          // Current torque mode (e.g., eco/sport)
    uint16_t hex;          // Hex representation of torque for CAN
    int8_t canData[2];     // CAN-formatted torque data
    uint16_t diff;         // Difference from previous torque value
    uint16_t diffLim;      // Maximum allowed torque difference
} Torque_t;


// ===========================
// RSW - Rotary Switch
// ===========================
typedef struct {
    uint16_t preDisp[7];   // History of ADC readings for display switch
    uint16_t disp;         // Averaged display switch value
    uint16_t preTemp[7];   // History of ADC readings for temperature switch
    uint16_t temp;         // Averaged temperature switch value
    uint16_t preTQlim[7];  // History of ADC readings for torque limiter switch
    uint16_t tqLim;        // Averaged torque limiter value
    uint16_t preTQchar[7]; // History of ADC readings for torque character switch
    uint16_t tqChar;       // Averaged torque character value
    uint8_t dispPos;       // Position index of display switch
    uint8_t tempPos;       // Position index of temp switch
    uint8_t tqCharPos;     // Position index of torque character
    uint8_t tqLimPos;      // Position index of torque limiter
    uint8_t preDispPos;    // Previous position of display switch
    uint8_t preTempPos;    // Previous position of temp switch
    uint8_t preTQcharPos;  // Previous position of torque character switch
    uint8_t preTQlimPos;   // Previous position of torque limiter switch
} RSW_t;

// ===========================
// RTDS - Ready-To-Drive Sound
// ===========================
typedef struct {
    uint16_t time;         // Duration of RTDS signal active
    uint16_t maxTime;      // Max duration allowed for RTDS
    bool mode;          // Current state/mode of RTDS
    bool ready_to_drive_state_active;
} RTDS_t;

// ===========================
// Startup LED Sequence
// ===========================
typedef struct {
    uint16_t time;         // Duration of LED sequence
    uint16_t maxTime;      // Max allowed LED time
    bool mode;          // Current LED sequence state
} Startup_t;

// ===========================
// Temperature Management
// ===========================
typedef struct {
    uint8_t current;       // Current temperature value (from CAN)
    uint8_t max;           // Max allowed temperature before warning
    uint8_t mode;          // Current cooling mode index
} Temp_t;

// ===========================
// CAN Status and Buffers
// ===========================
typedef struct {
    uint8_t txData[8];     // Buffer for data to transmit over CAN
    uint8_t rxData[8];     // Buffer for received CAN data
    uint32_t txMailbox;    // Mailbox identifier for transmission
    uint8_t dbflt;         // Debug/fault counter for CAN issues
} CAN_Debug_t;

// ===========================
// MCU Feedback from CAN
// ===========================
typedef struct {
    int16_t id;            // d-axis current feedback
    int16_t iq;            // q-axis current feedback
    int16_t vd;            // d-axis voltage
    int16_t vq;            // q-axis voltage
    int16_t rpm;           // Motor RPM feedback
    int16_t vdc;           // DC link voltage feedback
} MCU_t;

// ===========================
// AMS - Accumulator Management
// ===========================
typedef struct {
    int16_t idc;           // Current draw from accumulator
    int16_t ilimp;         // Positive current limit (limiting)
    int16_t ilimn;         // Negative current limit (regeneration)
    uint16_t vdc;          // Accumulator voltage
} AMS_t;








// ===========================
// wrapper struct
// ===========================

typedef struct {
	SystemStates_t systemstates;
    CAN_Debug_t canDebug;
    APPS_t apps;
    BSE_t bse;
    Torque_t torque;
    Temp_t temp;
    MCU_t mcu;
    AMS_t ams;
    RSW_t rsw;
    RTDS_t rtds;
    Startup_t led_startup;
} Vehicle_t;





#endif /* INC_VEHICLE_STRUCTS_H_ */
