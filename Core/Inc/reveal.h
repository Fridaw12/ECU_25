/*
 * reveal.h
 *
 *  Created on: May 4, 2025
 *      Author: fridawagner
 */

#ifndef INC_REVEAL_H_
#define INC_REVEAL_H_


#include "main.h" // For GPIO and pin definitions

// Number of available light shows
#define NUM_LIGHT_SHOWS 3

// Light show function declarations
void LightShow1(void);
void LightShow2(void);
void LightShow3(void);

// Array of function pointers
extern void (*lightShowFunctions[NUM_LIGHT_SHOWS])(void);

// Index of current light show
extern volatile uint8_t currentLightShow;

// Optional initialization
void Reveal_Init(void);



#endif /* INC_REVEAL_H_ */
