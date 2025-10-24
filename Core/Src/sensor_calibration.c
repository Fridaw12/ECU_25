/*
 * sensor_calibration.c
 *
 *  Created on: Jun 24, 2025
 *      Author: fridawagner
 */


/**
 * sensor_calibration.c – implementation of APPS & BSE calibration
 */

#include "sensor_calibration.h"
#include <string.h>   /* memset */

/* =========================================================
 * ---------  APPS  factory constants  ---------------------
 * (values copied from your original #define block)
 * =======================================================*/
#define APPS_DZ                 300

/////////// APPS1 ////////////
#define APPS1_RAW_IDLE_L        1520
#define APPS1_RAW_IDLE_R        1491

#define APPS1_RAW_MAX_L         2679
#define APPS1_RAW_MAX_R         2649

/////////// APPS2 /////////////
#define APPS2_RAW_IDLE_L        2480
#define APPS2_RAW_IDLE_R        2530
#define APPS2_RAW_MAX_L         3798
#define APPS2_RAW_MAX_R         3830

#define APPS_MAX_ERR_RAW        1400 //1200 lovlig i skrutt     /* ≈9 % disagreement          */
#define APPS_MIN_TRAVEL_RAW     800      /* before torque may flow     */

/* =========================================================
 * ---------  BSE  factory constants  ----------------------
 * =======================================================*/
#define BSE1_RAW_IDLE           420
#define BSE2_RAW_IDLE           430



#define BSE_BRAKELIGHT_MIN_RAW  25      /* ⇒ brake lamp on            */

#define BSE_MIN_START_RAW       50     /* ⇒ driver must press at start */

///// FOR PLAUSABILITY CHECK
#define BSE1_MIN_ERR_RAW        40
#define BSE2_MIN_ERR_RAW        40

#define BSE1_MAX_ERR_RAW        5500
#define BSE2_MAX_ERR_RAW        5500


#define BSE_MIN_BSPD_RAW        220     /* ⇒ BSPD logic triggers      */

//642  raw1 max
//2462 raw2 max


///////
//////
///////

/* ---------------------------------------------------------
 *        public functions
 * -------------------------------------------------------*/
void APPS_Calibrate(APPS_t *a)
{
    /* ---- idle / max reference points ---- */
    a->idle1 = (APPS1_RAW_IDLE_L + APPS1_RAW_IDLE_R) / 2;
    a->idle2 = (APPS2_RAW_IDLE_L + APPS2_RAW_IDLE_R) / 2;

    const uint16_t max1 = (APPS1_RAW_MAX_L + APPS1_RAW_MAX_R) / 2;
    const uint16_t max2 = (APPS2_RAW_MAX_L + APPS2_RAW_MAX_R) / 2;

    /* ---- scaling factors: raw → 0…10000 “percent” ---- */
    a->x1_scaling_factor = (10000 + APPS_DZ) / (float)(max1 - a->idle1);
    a->x2_scaling_factor = (10000 + APPS_DZ) / (float)(max2 - a->idle2);

    /* ---- limits & misc ---- */
    a->dz        = APPS_DZ;
    a->maxError  = APPS_MAX_ERR_RAW;
    a->min       = APPS_MIN_TRAVEL_RAW;
    a->offset    = (a->idle1 + a->idle2) / 2u;


//    /* ---- reset live members ---- */
//    memset(&a->raw1, 0, sizeof(APPS_t) -
//                        offsetof(APPS_t, raw1)); /* zero everything from raw1 onward */
}

void BSE_Calibrate(BSE_t *b)
{
    /* ---- idle baselines ---- */
    b->raw1_idle = BSE1_RAW_IDLE;
    b->raw2_idle = BSE2_RAW_IDLE;

    /* ---- thresholds / limits ---- */
    b->min_BSPD_active      = BSE_MIN_BSPD_RAW;  ///// NB BLIR IKKE BRUKT I LOGIKK
    b->brakeMin_for_activation = BSE_BRAKELIGHT_MIN_RAW;   ///// BRUKES OGSÅ I BSPD LOGIKK
    b->min_start            = BSE_MIN_START_RAW;

    b->minError1 = BSE1_MIN_ERR_RAW;
    b->minError2 = BSE2_MIN_ERR_RAW;
    b->maxError1 = BSE1_MAX_ERR_RAW;
    b->maxError2 = BSE2_MAX_ERR_RAW;

//    /* ---- clear live members ---- */
//    memset(&b->raw1, 0, sizeof(BSE_t) -
//                        offsetof(BSE_t, raw1)); /* zero from raw1 onward */
}





