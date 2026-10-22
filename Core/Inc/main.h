/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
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
#include "stm32h7xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#define CHECK_N(N) (((N) > 5U) ? HAL_ERROR : HAL_OK)
//BSRR 31-16 low, 15-0 high
#define PIN_SET(PORT, PIN) ((PORT)->BSRR = (PIN))
#define PIN_RESET(PORT, PIN) ((PORT)->BSRR = (uint32_t)(PIN) << 16U)
#define PULSE_DELAY(T, N) (((N) > 0U) ? ((T) / (2U * (N))) : 0U )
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

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define one_Pin GPIO_PIN_12
#define one_GPIO_Port GPIOI
#define two_Pin GPIO_PIN_13
#define two_GPIO_Port GPIOI
#define three_Pin GPIO_PIN_14
#define three_GPIO_Port GPIOI
#define four_Pin GPIO_PIN_15
#define four_GPIO_Port GPIOI

/* USER CODE BEGIN Private defines */
typedef struct
{
	GPIO_TypeDef *port1;
	GPIO_TypeDef *port2;
	uint16_t pin1;
	uint16_t pin2;

	uint32_t T;
	uint8_t N;

} Protect_structure_t;

HAL_StatusTypeDef Naturals_numbers(Protect_structure_t *protect_cfg);
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
