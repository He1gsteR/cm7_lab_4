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
typedef enum
{
 MT25TL01G_SPI_MODE = 0, /*команды в формате 1-1-1*/
 MT25TL01G_SPI_2IO_MODE, /*команды в формате 1-1-2,
1-2-2 */
 MT25TL01G_SPI_4IO_MODE, /*команды в формате 1-1-4,
1-4-4*/
 MT25TL01G_QSPI_MODE /* команды в формате 4-4-4
*/
}MT25TL01G_Mode_t; //тип данных для выбора режимов работы интерфейса

typedef enum
{
 NO_ERROR = 0,
 ERROR_CMD,
 ERROR_TRANSMIT,
 ERROR_RECEIVE,
 ERROR_AUTOPOLLING
}MT25TL01G_Error_t; //тип данных для классификации кодов ошибки

#define RESET_ENABLE_CMD 		0x66
#define MEMORY_RESET_CMD 		0x99
#define READ_STATUS_REG_CMD 	0x05
#define WRITE_ENABLE_CMD        0x06
#define READ_VOLATILE_CFG_REG   0x85
#define WRITE_VOLATILE_CFG_REG  0x81
#define DEFAULT_TIMEOUT 		5000
#define ENTER_4BYTE_MODE		0xB7
#define ENTER_QUAD_IO			0x35
#define DTR_QUAD_IO_FAST_READ	0xED
#define NUMBER_DUMMY_CYCLES		14U
#define PAGE_PROGRAM_4BYTE  	0x12
#define FLASH_PAGE_SIZE  		256
#define FLASH_COUNT      		2
#define PAGE_SIZE        		(FLASH_PAGE_SIZE * FLASH_COUNT)

//erase
#define SUBSECTOR_4KB_ERASE   	0x21
#define SUBSECTOR_32KB_ERASE  	0x5C
#define SECTOR_64KB_ERASE     	0xDC
#define BULK_ERASE_CMD        	0xC7
#define BULK_ERASE_TIMEOUT    	500000

typedef enum
{
    MT25TL01G_ERASE_8KB,
    MT25TL01G_ERASE_64KB,
    MT25TL01G_ERASE_128KB

} MT25TL01G_Erase_t;

MT25TL01G_Error_t Sector_Erase(QSPI_HandleTypeDef *hqspi,
		MT25TL01G_Mode_t Mode,
		uint32_t Address,
		MT25TL01G_Erase_t Size);

MT25TL01G_Error_t Bulk_Erase(QSPI_HandleTypeDef *hqspi, MT25TL01G_Mode_t Mode);

MT25TL01G_Error_t Reset_Enable_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode);

MT25TL01G_Error_t Reset_Memory_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode);

MT25TL01G_Error_t cmd_send_function(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode, uint8_t cmd);

MT25TL01G_Error_t AutoPolling_MemReady(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode);

MT25TL01G_Error_t AutoPolling_MemReady_Extended(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode, uint32_t Timeout);

MT25TL01G_Error_t DummyCycles_Config(QSPI_HandleTypeDef *qspi, uint8_t dummy_cycles);

MT25TL01G_Error_t QSPI_En(QSPI_HandleTypeDef *qspi);

MT25TL01G_Error_t MT25TL01G_Init(QSPI_HandleTypeDef *qspi);

MT25TL01G_Error_t QSPI_FastRead(QSPI_HandleTypeDef *hqspi,
		MT25TL01G_Mode_t Mode,
		uint32_t Address,
		uint8_t *data_p,
		uint32_t data_size,
		uint32_t Timeout);

MT25TL01G_Error_t QSPI_WritePage(QSPI_HandleTypeDef *hqspi,
		MT25TL01G_Mode_t Mode,
		uint32_t Address,
		uint8_t *data_p,
		uint32_t data_size,
		uint32_t Timeout);

MT25TL01G_Error_t QSPI_Write(QSPI_HandleTypeDef *hqspi,
		MT25TL01G_Mode_t Mode,
		uint32_t Address,
		uint8_t *data_p,
		uint32_t data_size,
		uint32_t Timeout);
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


/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
