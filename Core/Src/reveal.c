/*
 * reveal.c
 *
 *  Created on: May 4, 2025
 *      Author: fridawagner
 */


#include "reveal.h"

// Index of the current light show
volatile uint8_t currentLightShow = 0;
extern uint8_t test2;

//


// call this in timerinterrupt;  lightShowFunctions[currentLightShow](); // Call selected pattern

//// Light Show 1:
//void LightShow1(void) {
//	if (test2 >= 10){
//		HAL_GPIO_TogglePin(GPIOB, LED1_Pin);
//
//	}
//	if (test2 >= 20){
//		HAL_GPIO_TogglePin(GPIOB, LED2_Pin);
//
//	}
//
//	if (test2 >= 30){
//		HAL_GPIO_TogglePin(GPIOB, LED3_Pin);
//
//	}
//	if (test2 >= 40){
//		HAL_GPIO_TogglePin(GPIOB, LED4_Pin);
//
//	}
//
//	if (test2 >= 50){
//		// RTDS er grønn
//		HAL_GPIO_WritePin(RTDS_GPIO_Port, RTDS_Pin, GPIO_PIN_RESET);
//		HAL_GPIO_WritePin(GPIOB, LED5_Pin, GPIO_PIN_SET);
//	}
//	if (test2 >= 90){
//
//		HAL_GPIO_WritePin(RTDS_GPIO_Port, RTDS_Pin,GPIO_PIN_SET);
//		HAL_GPIO_WritePin(GPIOB, LED5_Pin, GPIO_PIN_RESET);
//		test2=0;
//	}
//
//}
//
//
//
//
//// Light Show 2: Toggle LED2
//void LightShow2(void) {
//    // Track the currently lit LED (0 to 4 = LED1 to LED5)
//    static uint8_t currentLED = 0;
//
//    // Track the current speed stage (0 to 9); higher = faster
//    static uint8_t speedStage = 0;
//
//    // Count how many full LED cycles have been completed at the current speed stage
//    static uint8_t stageCounter = 0;
//
//    // Number of TIM6 ticks (50ms per tick) between LED changes at each speed stage
//    // These correspond to delays: 1000ms → 800ms → ... → 100ms
//    static const uint8_t stageDurations[10] = {
//        20, // 20 * 50ms = 1000ms
//        16, // 800ms
//        13, // 650ms
//        11, // 550ms
//         9, // 450ms
//         7, // 350ms
//         5, // 250ms
//         4, // 200ms
//         3, // 150ms
//         2  // 100ms
//    };
//
//    // Internal tick counter to track how long since the last LED switch
//    static uint8_t tickCounter = 0;
//
//    // Called every 50 ms from TIM6; increment tick count
//    tickCounter++;
//
//    // Only proceed if the current stage’s delay time has passed
//    if (tickCounter >= stageDurations[speedStage]) {
//        tickCounter = 0;  // Reset tick counter for the next LED step
//
//        // -------------------
//        // Step 1: Turn off all LEDs to ensure only one is on at a time
//        HAL_GPIO_WritePin(GPIOB, LED1_Pin | LED2_Pin | LED3_Pin | LED4_Pin | LED5_Pin, GPIO_PIN_RESET);
//
//        // -------------------
//        // Step 2: Turn on the appropriate LED based on currentLED index
//        switch (currentLED) {
//            case 0:
//                HAL_GPIO_WritePin(GPIOB, LED1_Pin, GPIO_PIN_SET);
//                break;
//            case 1:
//                HAL_GPIO_WritePin(GPIOB, LED2_Pin, GPIO_PIN_SET);
//                break;
//            case 2:
//                HAL_GPIO_WritePin(GPIOB, LED3_Pin, GPIO_PIN_SET);
//                break;
//            case 3:
//                HAL_GPIO_WritePin(GPIOB, LED4_Pin, GPIO_PIN_SET);
//                break;
//            case 4:
//                HAL_GPIO_WritePin(GPIOB, LED5_Pin, GPIO_PIN_SET);
//                // Special: when LED5 is lit, set RTDS (e.g., ready-to-drive signal)
//                HAL_GPIO_WritePin(RTDS_GPIO_Port, RTDS_Pin, GPIO_PIN_RESET);
//                break;
//        }
//
//        // -------------------
//        // Turn off RTDS after LED5 is shown (on the next step)
//        if (currentLED == 4) {
//            HAL_GPIO_WritePin(RTDS_GPIO_Port, RTDS_Pin, GPIO_PIN_SET);
//        }
//
//        // -------------------
//        // Step 3: Advance to the next LED in the sequence
//        currentLED = (currentLED + 1) % 5;  // Wrap around to 0 after 4
//
//        // -------------------
//        // Step 4: If a full LED cycle (LED1 → LED5) is done, consider speeding up
//        if (currentLED == 0) {
//            stageCounter++;  // Count completed full cycles
//
//            // After 1 full cycle, go to the next speed stage (if not already at max)
//            if (stageCounter >= 1) {
//                stageCounter = 0;
//                if (speedStage < 9) {
//                    speedStage++;  // Increase speed
//                }
//                // If already at max speedStage (9), stay there — no reset
//            }
//        }
//    }
//}
//
//
//
//// Light Show 3: Toggle LED3
//void LightShow3(void) {
//    HAL_GPIO_TogglePin(GPIOB, LED3_Pin);
//}
//
//// Array of light show functions
//void (*lightShowFunctions[NUM_LIGHT_SHOWS])(void) = {
//    LightShow1,
//    LightShow2,
//    LightShow3
//};
//
//// Optional initialization
//void Reveal_Init(void) {
//    currentLightShow = 0;
//}
