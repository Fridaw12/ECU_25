/*
 * torque_control.c
 *
 *  This module computes and limits motor torque based on driver input (APPS)
 *  and telemetry data from the inverter and battery. It includes both:
 *   - Static torque scaling/clamping (always active)
 *   - Optional dynamic limiting based on DC power and current constraints
 *
 *  Author: Frida Wagner
 *  Created: May 27, 2025
 */

#include "vehicle_structs.h"
#include <stdint.h>
#include <stdbool.h>
#include <math.h>

/* ── USER CONFIGURATION ───────────────────────────────────────────────────── */
#define DYNAMIC_LIMITING     0                // 1 = enable battery/inverter power limiting

#define TORQUE_DEADZONE      300              // APPS threshold under which torque = 0
#define TORQUE_GAIN          (3.276f * 1.0763f) // Combined mechanical & controller scaling factor

#define POWER_MARGIN         5.0f             // Safety buffer (A) subtracted/added to current limits
#define IQ_MAX               360.0f           // Max usable phase current (A)
#define ALPHA                0.5f             // Low-pass filter weight (0.0 = slow, 1.0 = fast)
/* ─────────────────────────────────────────────────────────────────────────── */

/* ── Utility Macros ───────────────────────────────────────────────────────── */
#define CLAMP(x, lo, hi)    ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))
#define LPF(prev, new, a)   ((a) * (new) + (1.0f - (a)) * (prev))  // First-order low-pass filter
/* ─────────────────────────────────────────────────────────────────────────── */



/**
 * @brief Computes motor torque request from pedal input.
 *
 * Maps APPS input to a negative torque value for Bamocar.
 * Torque is clamped between 0 and max allowed negative torque (e.g. -32000).
 *
 * @param apps_avg Averaged APPS input [0–10000]
 * @param scaling User-defined torque scaling factor (e.g. eco/sport mode)
 * @param maxPos Not used (can be set to 0)
 * @param maxNeg Maximum allowable negative torque (e.g. -32000)
 * @return int16_t Negative torque value for Bamocar
 */
//int16_t compute_torque(uint16_t apps_avg, float scaling, int16_t maxPos, int16_t maxNeg)
//{
//    (void)maxPos;  // Unused parameter
//
//    int32_t tq = 0;
//
//    if (apps_avg > TORQUE_DEADZONE)
//    	tq = -(int32_t)((apps_avg - TORQUE_DEADZONE) * scaling * TORQUE_GAIN);
////		float raw_torque = (apps_avg - TORQUE_DEADZONE) * scaling * TORQUE_GAIN;
////
////				// Clamp to max torque (e.g., 32000) before converting to negative
////				if (raw_torque > -maxNeg)  // maxNeg is negative
////					raw_torque = -maxNeg;
////
////				tq = -(int32_t)(raw_torque);  // Final torque is negative
////
//
//    return tq;
//}



int32_t compute_torque(uint16_t apps_avg, float scaling, int16_t maxPos, int16_t maxNeg){
	int32_t tq = 0;
//	int32_t prev_tq;

//    prev_tq = tq;

    if (apps_avg > TORQUE_DEADZONE)
        tq = -(int32_t)((apps_avg - TORQUE_DEADZONE) * scaling * TORQUE_GAIN);

//    if (tq = prev_tq){tq = -27;}

//    tq = CLAMP(tq, maxNeg, maxPos);


    return tq;
}




/**
 * @brief Applies torque rate limiting to prevent abrupt torque jumps.
 *
 * Limits how much the torque value can change per control cycle.
 * If the new torque differs too much from the previous, it is clamped.
 *
 * @param torque Pointer to Torque_t structure (e.g. &car.torque)
 */
void limit_torque_rate(Torque_t *torque)
{
    int32_t delta = torque->value - torque->prev;

    if (delta > torque->diffLim) {
        torque->value = torque->prev + torque->diffLim;
    } else if (delta < -torque->diffLim) {
        torque->value = torque->prev - torque->diffLim;
    }

    torque->prev = torque->value;
}





/**
 * @brief Dynamically limits torque output based on power system telemetry.
 *
 * This optional function calculates the maximum safe iq (phase current)
 * that the inverter/motor can support given:
 * - AMS voltage & current limits
 * - Bamocar feedback (id, iq, vd, vq)
 *
 * If the computed torque exceeds what the system can handle, it is reduced.
 *
 * ### Math Breakdown:
 *
 * 1. DC power budget:
 *    P_limit = V_batt × (I_limit ± margin)
 *
 * 2. Total power from dq vectors:
 *    P = iq × vq + id × vd  ≈  id × vd (filtered)  [simplified]
 *
 * 3. Rearranged for iq:
 *    iq_max = (P_limit - id×vd) / vq
 *
 * 4. Convert iq_max to torque units:
 *    tq_limit = (iq_max / IQ_MAX) × 32768
 *
 * 5. Clamp current torque value if it exceeds tq_limit
 *
 * NOTE: Filtering is applied to all inputs using LPF to reduce jitter.
 *
 * @param v Pointer to Vehicle_t structure (contains torque and telemetry)
 * @return bool True if limiting was applied, false otherwise
 */
bool apply_dynamic_torque_limit(Vehicle_t *v)
{
#if DYNAMIC_LIMITING
    if ((v->ams.vdc != UINT16_MAX) &&
        (v->mcu.id  != INT16_MAX) && (v->mcu.iq  != INT16_MAX) &&
        (v->mcu.vd  != INT16_MAX) && (v->mcu.vq  != INT16_MAX) &&
        (v->mcu.rpm != INT16_MAX) && (v->mcu.vq  != 0))
    {
        // Low-pass filter state (static to persist between calls)
        static float ams_vdc_f = 0, ams_ilimp_f = 0, ams_ilimn_f = 0;
        static float mcu_vd_f = 0, mcu_vq_f = 0, mcu_id_f = 0;

        // Smooth voltage and current signals
        ams_vdc_f   = LPF(ams_vdc_f,   v->ams.vdc   / 100.0f, ALPHA);
        ams_ilimp_f = LPF(ams_ilimp_f, v->ams.ilimp / 100.0f, ALPHA);
        ams_ilimn_f = LPF(ams_ilimn_f, v->ams.ilimn / 100.0f, ALPHA);

        // Convert vector voltages from raw format to volts:
        //   4096 steps represent full DC range → scaled with √3/2
        mcu_vd_f = LPF(mcu_vd_f, v->mcu.vd * (sqrtf(3.0f) / 2.0f) / 4096.0f, ALPHA);
        mcu_vq_f = LPF(mcu_vq_f, v->mcu.vq * (sqrtf(3.0f) / 2.0f) / 4096.0f, ALPHA);

        // Convert id to Amps using motor-specific factor (28 A @ 70% duty)
        mcu_id_f = LPF(mcu_id_f, v->mcu.id * (2.0f / sqrtf(3.0f)) * 28.0f / 70.0f, ALPHA);

        float plim   = 0.0f;  // Allowed system power (W)
        float iq_lim = 0.0f;  // Safe phase current (A)

        if (v->torque.value >= 0) {
            plim = ams_vdc_f * (ams_ilimp_f - POWER_MARGIN); // Forward mode
        } else {
            plim = ams_vdc_f * (ams_ilimn_f + POWER_MARGIN); // Regen mode
        }

        iq_lim = (plim - mcu_id_f * mcu_vd_f) / mcu_vq_f;

        // Limit iq to safe mechanical max
        iq_lim = fminf(iq_lim, IQ_MAX);

        // Convert iq to torque scale (Bamocar expects range ≈ ±32768)
        int32_t tq_limit = (int32_t)((iq_lim / IQ_MAX) * 32768.0f);

        // Apply torque clamp if needed
        if (v->torque.value > tq_limit) {
            v->torque.value = tq_limit;
            return true;
        } else if (v->torque.value < -tq_limit) {
            v->torque.value = -tq_limit;
            return true;
        }
    }
#endif
    return false;
}

/* End of file */
