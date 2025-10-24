/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f7xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define APPS1_accpedal_adc1_IN2_Pin GPIO_PIN_2
#define APPS1_accpedal_adc1_IN2_GPIO_Port GPIOA
#define BSE1_brake_adc2_IN4_Pin GPIO_PIN_4
#define BSE1_brake_adc2_IN4_GPIO_Port GPIOA
#define APPS2_accpedal_adc2_IN5_Pin GPIO_PIN_5
#define APPS2_accpedal_adc2_IN5_GPIO_Port GPIOA
#define BSE2_brake_adc1_IN6_Pin GPIO_PIN_6
#define BSE2_brake_adc1_IN6_GPIO_Port GPIOA
#define RUN_to_mcu_out_Pin GPIO_PIN_2
#define RUN_to_mcu_out_GPIO_Port GPIOB
#define temp_BSPD_fault_dash_Pin GPIO_PIN_10
#define temp_BSPD_fault_dash_GPIO_Port GPIOB
#define R2D_dash_Pin GPIO_PIN_11
#define R2D_dash_GPIO_Port GPIOB
#define BSE_fault_dash_Pin GPIO_PIN_12
#define BSE_fault_dash_GPIO_Port GPIOB
#define RFE_to_mcu_out_Pin GPIO_PIN_13
#define RFE_to_mcu_out_GPIO_Port GPIOB
#define APPS_fault_dash_Pin GPIO_PIN_15
#define APPS_fault_dash_GPIO_Port GPIOB
#define RTDS_ready_to_drive_sound_out_Pin GPIO_PIN_6
#define RTDS_ready_to_drive_sound_out_GPIO_Port GPIOC
#define BL_brake_light_Pin GPIO_PIN_8
#define BL_brake_light_GPIO_Port GPIOA
#define START_BTN1_in_Pin GPIO_PIN_4
#define START_BTN1_in_GPIO_Port GPIOB
#define START_BTN1_in_EXTI_IRQn EXTI4_IRQn
#define STOP_BTN2_in_Pin GPIO_PIN_5
#define STOP_BTN2_in_GPIO_Port GPIOB
#define STOP_BTN2_in_EXTI_IRQn EXTI9_5_IRQn
#define LED_Debug_pcb_Pin GPIO_PIN_6
#define LED_Debug_pcb_GPIO_Port GPIOB
#define LED_flt1_pcb_Pin GPIO_PIN_7
#define LED_flt1_pcb_GPIO_Port GPIOB
#define LED_flt2_pcb_Pin GPIO_PIN_8
#define LED_flt2_pcb_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */


/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
