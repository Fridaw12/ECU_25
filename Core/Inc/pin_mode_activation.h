/*
 * pin_mode_toggle.h
 *
 *  Created on: May 26, 2025
 *      Author: fridawagner
 */

#ifndef INC_PIN_MODE_TOGGLE_H_
#define INC_PIN_MODE_TOGGLE_H_


void activate_led_startup_run(void);
void activate_ready_to_drive_sound(void);
//void activate_brakelight(void);
void update_leds_and_outputs(void);
void rtd_state_tracker(void);


#endif /* INC_PIN_MODE_TOGGLE_H_ */
