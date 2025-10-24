/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    stm32f7xx_it.c
  * @brief   Interrupt Service Routines.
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

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "stm32f7xx_it.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include "can_custom.h" // Include CAN logic interface
#include "vehicle_structs.h"
#include "adc_reading.h"
#include "reveal.h"
#include "plausibility_checks.h"
#include "pin_mode_activation.h"
#include "sensor_input_calculations.h"


/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN TD */

extern Vehicle_t car;

//for ram check
extern char _end;     // End of BSS segment (heap start)
extern char _estack;  // Top of the stack (defined in linker script)


/* USER CODE END TD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/* External variables --------------------------------------------------------*/
extern TIM_HandleTypeDef htim6;
extern TIM_HandleTypeDef htim7;

/* USER CODE BEGIN EV */
//extern TIM_HandleTypeDef htim6;
//extern TIM_HandleTypeDef htim7;

//extern ADC_HandleTypeDef hadc1;
//extern ADC_HandleTypeDef hadc2;


uint32_t get_free_ram(void) {
    char stack_var;
    return (uint32_t)(&stack_var - &_end);  // Approximate free RAM
}


/* USER CODE END EV */

/******************************************************************************/
/*           Cortex-M7 Processor Interruption and Exception Handlers          */
/******************************************************************************/
/**
  * @brief This function handles Non maskable interrupt.
  */
void NMI_Handler(void)
{
  /* USER CODE BEGIN NonMaskableInt_IRQn 0 */

  /* USER CODE END NonMaskableInt_IRQn 0 */
  /* USER CODE BEGIN NonMaskableInt_IRQn 1 */
   while (1)
  {
  }
  /* USER CODE END NonMaskableInt_IRQn 1 */
}

/**
  * @brief This function handles Hard fault interrupt.
  */
void HardFault_Handler(void)
{
  /* USER CODE BEGIN HardFault_IRQn 0 */

  /* USER CODE END HardFault_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_HardFault_IRQn 0 */
    /* USER CODE END W1_HardFault_IRQn 0 */
  }
}

/**
  * @brief This function handles Memory management fault.
  */
void MemManage_Handler(void)
{
  /* USER CODE BEGIN MemoryManagement_IRQn 0 */

  /* USER CODE END MemoryManagement_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_MemoryManagement_IRQn 0 */
    /* USER CODE END W1_MemoryManagement_IRQn 0 */
  }
}

/**
  * @brief This function handles Pre-fetch fault, memory access fault.
  */
void BusFault_Handler(void)
{
  /* USER CODE BEGIN BusFault_IRQn 0 */

  /* USER CODE END BusFault_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_BusFault_IRQn 0 */
    /* USER CODE END W1_BusFault_IRQn 0 */
  }
}

/**
  * @brief This function handles Undefined instruction or illegal state.
  */
void UsageFault_Handler(void)
{
  /* USER CODE BEGIN UsageFault_IRQn 0 */

  /* USER CODE END UsageFault_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_UsageFault_IRQn 0 */
    /* USER CODE END W1_UsageFault_IRQn 0 */
  }
}

/**
  * @brief This function handles System service call via SWI instruction.
  */
void SVC_Handler(void)
{
  /* USER CODE BEGIN SVCall_IRQn 0 */

  /* USER CODE END SVCall_IRQn 0 */
  /* USER CODE BEGIN SVCall_IRQn 1 */

  /* USER CODE END SVCall_IRQn 1 */
}

/**
  * @brief This function handles Debug monitor.
  */
void DebugMon_Handler(void)
{
  /* USER CODE BEGIN DebugMonitor_IRQn 0 */

  /* USER CODE END DebugMonitor_IRQn 0 */
  /* USER CODE BEGIN DebugMonitor_IRQn 1 */

  /* USER CODE END DebugMonitor_IRQn 1 */
}

/**
  * @brief This function handles Pendable request for system service.
  */
void PendSV_Handler(void)
{
  /* USER CODE BEGIN PendSV_IRQn 0 */

  /* USER CODE END PendSV_IRQn 0 */
  /* USER CODE BEGIN PendSV_IRQn 1 */

  /* USER CODE END PendSV_IRQn 1 */
}

/**
  * @brief This function handles System tick timer.
  */
void SysTick_Handler(void)
{
  /* USER CODE BEGIN SysTick_IRQn 0 */

  /* USER CODE END SysTick_IRQn 0 */
  HAL_IncTick();
  /* USER CODE BEGIN SysTick_IRQn 1 */

  /* USER CODE END SysTick_IRQn 1 */
}

/******************************************************************************/
/* STM32F7xx Peripheral Interrupt Handlers                                    */
/* Add here the Interrupt Handlers for the used peripherals.                  */
/* For the available peripheral interrupt handler names,                      */
/* please refer to the startup file (startup_stm32f7xx.s).                    */
/******************************************************************************/

/**
  * @brief This function handles EXTI line4 interrupt.
  */
void EXTI4_IRQHandler(void)
{
  /* USER CODE BEGIN EXTI4_IRQn 0 */

  /* USER CODE END EXTI4_IRQn 0 */
  HAL_GPIO_EXTI_IRQHandler(START_BTN1_in_Pin);
  /* USER CODE BEGIN EXTI4_IRQn 1 */

  /* USER CODE END EXTI4_IRQn 1 */
}

/**
  * @brief This function handles EXTI line[9:5] interrupts.
  */
void EXTI9_5_IRQHandler(void)
{
  /* USER CODE BEGIN EXTI9_5_IRQn 0 */

  /* USER CODE END EXTI9_5_IRQn 0 */
  HAL_GPIO_EXTI_IRQHandler(STOP_BTN2_in_Pin);
  /* USER CODE BEGIN EXTI9_5_IRQn 1 */

  /* USER CODE END EXTI9_5_IRQn 1 */
}

/**
  * @brief This function handles TIM6 global interrupt, DAC1 and DAC2 underrun error interrupts.
  */
void TIM6_DAC_IRQHandler(void)
{
  /* USER CODE BEGIN TIM6_DAC_IRQn 0 */

  /* USER CODE END TIM6_DAC_IRQn 0 */
  HAL_TIM_IRQHandler(&htim6);
  /* USER CODE BEGIN TIM6_DAC_IRQn 1 */

  /* USER CODE END TIM6_DAC_IRQn 1 */
}

/**
  * @brief This function handles TIM7 global interrupt.
  */
void TIM7_IRQHandler(void)
{
  /* USER CODE BEGIN TIM7_IRQn 0 */

  /* USER CODE END TIM7_IRQn 0 */
  HAL_TIM_IRQHandler(&htim7);
  /* USER CODE BEGIN TIM7_IRQn 1 */

  /* USER CODE END TIM7_IRQn 1 */
}

/* USER CODE BEGIN 1 */


// --------------- Button for reveal lightshow ------------
//void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
//{
//    if (GPIO_Pin == GPIO_PIN_4)  // PB4
//    {
//        static uint32_t last_time = 0;
//        uint32_t now = HAL_GetTick();
//
//        if ((now - last_time) > 200) // debounce
//        {
//            currentLightShow = (currentLightShow + 1) % NUM_LIGHT_SHOWS;
//            last_time = now;
//
//            // Optional: Toggle an LED to confirm it’s firing
//            HAL_GPIO_TogglePin(GPIOB, led1_Pin);  // HAL_GPIO_WritePin(GPIOB, led1_Pin, GPIO_PIN_RESET);
//
//        }
//    }
//}


// Add at the top of your file or in a config header
#define THROTTLE_SAFETY_TEST_MODE  0  // <-- set to 0 for production


extern int Startup_mode;

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
	// trykker inn startknapp
	if (GPIO_Pin == START_BTN1_in_Pin) {

	    update_bse_from_adc();

	    #if THROTTLE_SAFETY_TEST_MODE
	        bool TS_ok = true;
	        //// NB: DEN SOM ER MARKERT GRÅ KJØRES IKKE, DEN IGNORERES
	    #else

	        bool TS_ok = (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_3) == GPIO_PIN_SET);
	        car.systemstates.TS_tractive_system_active = TS_ok;
	    #endif

	    // Dersom bremsepedal er trykket inn og OK signal er sendt fra battert
	    if (car.bse.avg > car.bse.min_start) {

			car.systemstates.apps_fault_tracker = false;
			car.systemstates.bse_fault_tracker = false;

	        if (TS_ok) {

	            car.systemstates.ready_to_drive_R2D_active = true;
//
//	             Clear fault LEDs
//	            HAL_GPIO_WritePin(LED2_dash_GPIO_Port, LED2_dash_Pin, GPIO_PIN_RESET);
//	            HAL_GPIO_WritePin(LED3_dash_GPIO_Port, LED3_dash_Pin, GPIO_PIN_RESET);
//	            HAL_GPIO_WritePin(LED4_dash_GPIO_Port, LED4_dash_Pin, GPIO_PIN_RESET);
	        }
	    }
	}
	if (GPIO_Pin == STOP_BTN2_in_Pin) {car.systemstates.ready_to_drive_R2D_active = false; car.systemstates.torque_allowed = false;
	car.torque.value=0;}
}


volatile uint8_t test = 0;
volatile uint8_t test2 = 0;

/* ── USER TOGGLE ─────────────────────────────────────────────────────────── */
#define TEST_CASE_0   1
#define TEST_CASE_1   0
#define TEST_CASE_2   0
#define TEST_CASE_3   0
#define TEST_CASE_4   0
#define TEST_CASE_6   0
#define TEST_CASE_10  0
#define TEST_CASE_7   0


/* ────────────────────────────────────────────────────────────────────────── */

// --------------- main code timer interruptions ------------
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if (htim == &htim7){			  //running 100 times per sec

//		update_apps_from_adc();
//		if (HAL_GPIO_ReadPin(RUN_to_mcu_out_GPIO_Port, RUN_to_mcu_out_Pin) == GPIO_PIN_RESET &&
//		        HAL_GPIO_ReadPin(RFE_to_mcu_out_GPIO_Port, RFE_to_mcu_out_Pin) == GPIO_PIN_RESET)
//		    {
//
//
//		car.torque.value = compute_torque(
//							car.apps.avg,
//							car.torque.scaling,      // Can come from rotary switch or be hardcoded
//							car.torque.maxPos,
//							car.torque.maxNeg
//						);
//		CAN_TQ();
//		    }
//
//		update_leds_and_outputs();
//

		// MAIN LOGIC
		/* ────────────────────────────────────────────────────────────────────────── */
		#if TEST_CASE_0
		 // 1. Run plausibility + state update
//			test++;
//			if (test>600){
//				HAL_GPIO_WritePin(LED_Debug_pcb_GPIO_Port, LED_Debug_pcb_Pin, GPIO_PIN_SET);
//			}
//			if (test>1200){
//				HAL_GPIO_WritePin(LED_Debug_pcb_GPIO_Port, LED_Debug_pcb_Pin, GPIO_PIN_RESET);
//				test = 0;
//			}

			update_apps_from_adc();  // Populate car.apps.avg
			update_bse_from_adc();  //

			check_pedals_plausibility();   // decides the state of car
			update_systemstates();
			rtd_state_tracker();           // trigger RTD sound on rising edge (will only happen when button is pressed the first time)


			// 2. Decide if torque should be calculated and sent
			if (car.systemstates.ready_to_drive_R2D_active &&
				car.systemstates.torque_allowed)

				car.torque.value = compute_torque(
					car.apps.avg,
					car.torque.scaling,      // Can come from rotary switch or be hardcoded
					car.torque.maxPos,
					car.torque.maxNeg
				);

//			car.torque.prev = car.torque.value;
			update_leds_and_outputs();     // update physical output pins


//			 CAN_MCU_read_init();


			//int32_t free_ram = get_free_ram();// for ram free check//remove if not working

//			HAL_IWDG_Refresh(&hiwdg);


		#endif
		/* ────────────────────────────────────────────────────────────────────────── */



		// UNIT TESTS
		/* ────────────────────────────────────────────────────────────────────────── */
		#if TEST_CASE_1  // test case for adc reading
			update_apps_from_adc();  // test av apps lesing

		//update_bse_from_adc();  // test av bse lesing
		#endif

		#if TEST_CASE_10  // test case for adc reading
			//HAL_GPIO_WritePin(LED5_dash_GPIO_Port, LED5_dash_Pin, GPIO_PIN_RESET);

		//update_bse_from_adc();  // test av bse lesing
		#endif



		#if TEST_CASE_2  // test case for triggering MCU sending of CAN messages
			static int init_sent = 0;
			if (!init_sent) {
				CAN_MCU_read_init();  // send init messages once
				init_sent = 1;
			}
		#endif





	#if TEST_CASE_3 // for testing of sending torque to motor.
		static int torque_timer = 0;

		if (torque_timer < 1000000) {  // send torque for 1 second (100 * 10ms)
			car.torque.value = -100;  // Arbitrary test torque
		} else {
			car.torque.value = 0;    // After 1 second, stop the car
		}


		CAN_TQ();  // Always send torque value (controller needs regular updates)
		torque_timer++;
	#endif


		#if TEST_CASE_6 // for testing of sending torque to motor.


		update_apps_from_adc();

		car.torque.value = compute_torque(
							car.apps.avg,
							car.torque.scaling,      // Can come from rotary switch or be hardcoded
							car.torque.maxPos,
							car.torque.maxNeg
						);
		CAN_TQ();
		#endif



		#if TEST_CASE_7
		update_bse_from_adc();
		#endif


	}






	if (htim == &htim6){				//Running 20 times per sec
		//test2++;


		#if TEST_CASE_4 // for testing of sending torque to motor.

			car.torque.value = -100;

			CAN_TQ();
		#endif



	}



}


/* USER CODE END 1 */
