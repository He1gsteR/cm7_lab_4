/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "fatfs.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
//  lab4
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

#ifndef HSEM_ID_0
#define HSEM_ID_0 (0U) /* HW semaphore 0*/
#endif
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */



/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

QSPI_HandleTypeDef hqspi;

SD_HandleTypeDef hsd1;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void PeriphCommonClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_QUADSPI_Init(void);
static void MX_SDMMC1_SD_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

MT25TL01G_Error_t Reset_Enable_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode)
{
 QSPI_CommandTypeDef command_send;

 command_send.InstructionMode = (Mode == MT25TL01G_QSPI_MODE) ?
QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
 command_send.Instruction = RESET_ENABLE_CMD;
 command_send.AddressMode = QSPI_ADDRESS_NONE;
 command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
 command_send.DataMode = QSPI_DATA_NONE;
 command_send.DummyCycles = 0;
 command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
 command_send.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
 command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

 if (HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK)
 {
	 return ERROR_CMD;
 }
 return NO_ERROR;
}

MT25TL01G_Error_t Reset_Memory_cmd(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode)
{
 QSPI_CommandTypeDef command_send;

 command_send.InstructionMode = (Mode == MT25TL01G_QSPI_MODE) ?
QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
 command_send.Instruction = MEMORY_RESET_CMD;
 command_send.AddressMode = QSPI_ADDRESS_NONE;
 command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
 command_send.DataMode = QSPI_DATA_NONE;
 command_send.DummyCycles = 0;
 command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
 command_send.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
 command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

 if (HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK)
 {
	 return ERROR_CMD;
 }
 return NO_ERROR;
}

MT25TL01G_Error_t AutoPolling_MemReady_Extended(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode, uint32_t Timeout)
{
    QSPI_CommandTypeDef command_send;
    QSPI_AutoPollingTypeDef polling_cfg;

    command_send.InstructionMode = (Mode == MT25TL01G_QSPI_MODE) ?
QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;

    command_send.Instruction = READ_STATUS_REG_CMD;
    command_send.AddressMode = QSPI_ADDRESS_NONE;
    command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
    command_send.DataMode = (Mode == MT25TL01G_QSPI_MODE) ? QSPI_DATA_4_LINES : QSPI_DATA_1_LINE;
    command_send.DummyCycles = 2;
    command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
    command_send.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
    command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

    polling_cfg.Match = 0x0000;
    polling_cfg.Mask = 0x0101;
    polling_cfg.Interval = 0x10; //16 тактов
    polling_cfg.StatusBytesSize = 2;
    polling_cfg.MatchMode = QSPI_MATCH_MODE_AND;
    polling_cfg.AutomaticStop = QSPI_AUTOMATIC_STOP_ENABLE;

    HAL_StatusTypeDef status;

    status = HAL_QSPI_AutoPolling(qspi, &command_send, &polling_cfg, Timeout);

    if (status != HAL_OK)
    {
        return ERROR_AUTOPOLLING;
    }

    return NO_ERROR;
}

MT25TL01G_Error_t AutoPolling_MemReady(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode)
{
	return AutoPolling_MemReady_Extended(qspi, Mode, DEFAULT_TIMEOUT);
}

MT25TL01G_Error_t cmd_send_function(QSPI_HandleTypeDef *qspi, MT25TL01G_Mode_t Mode, uint8_t cmd)
{
 QSPI_CommandTypeDef command_send;

 command_send.InstructionMode = (Mode == MT25TL01G_QSPI_MODE) ?
QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
 command_send.Instruction = cmd;
 command_send.AddressMode = QSPI_ADDRESS_NONE;
 command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
 command_send.DataMode = QSPI_DATA_NONE;
 command_send.DummyCycles = 0;
 command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
 command_send.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
 command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

 if (HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK)
 {
	 return ERROR_CMD;
 }
 return NO_ERROR;
}

MT25TL01G_Error_t DummyCycles_Config(QSPI_HandleTypeDef *qspi, uint8_t dummy_cycles)
{
	if (dummy_cycles == 0 || dummy_cycles > 14)
	{
	    return ERROR_CMD;
	}

	QSPI_CommandTypeDef command_send;
	uint8_t reg[2];

    command_send.InstructionMode = QSPI_INSTRUCTION_1_LINE;
    command_send.Instruction = READ_VOLATILE_CFG_REG;
    command_send.AddressMode = QSPI_ADDRESS_NONE;
    command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
    command_send.DataMode = QSPI_DATA_1_LINE;
    command_send.DummyCycles = 0;
    command_send.NbData = 2;
    command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
    command_send.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
    command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

    if (HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK)
    {
    	return ERROR_CMD;
    }

    if (HAL_QSPI_Receive(qspi, reg, DEFAULT_TIMEOUT) != HAL_OK)
    {
        return ERROR_RECEIVE;
    }

    for(uint8_t i = 0; i < 2; i++)
    {
        reg[i] &= 0x0F;
        reg[i] |= (dummy_cycles << 4);
    }

    if (cmd_send_function(qspi, MT25TL01G_SPI_MODE, WRITE_ENABLE_CMD) != NO_ERROR)
    {
        return ERROR_CMD;
    }

    command_send.Instruction = WRITE_VOLATILE_CFG_REG;

    if (HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK)
    {
        return ERROR_CMD;
    }

    if (HAL_QSPI_Transmit(qspi, reg, DEFAULT_TIMEOUT) != HAL_OK)
    {
        return ERROR_TRANSMIT;
    }

    return NO_ERROR;
}

MT25TL01G_Error_t QSPI_En(QSPI_HandleTypeDef *qspi)
{
	return cmd_send_function(qspi, MT25TL01G_SPI_MODE, ENTER_QUAD_IO);
}

MT25TL01G_Error_t MT25TL01G_Init(QSPI_HandleTypeDef *qspi)
{
	//qspi
    if (Reset_Enable_cmd(qspi, MT25TL01G_QSPI_MODE) != NO_ERROR)
    {
        return ERROR_CMD;
    }

    if (Reset_Memory_cmd(qspi, MT25TL01G_QSPI_MODE) != NO_ERROR)
    {
        return ERROR_CMD;
    }

    //ожидаем готовность
    if (AutoPolling_MemReady(qspi, MT25TL01G_SPI_MODE) != NO_ERROR)
    {
        return ERROR_AUTOPOLLING;
    }

    //spi
    if (Reset_Enable_cmd(qspi, MT25TL01G_SPI_MODE) != NO_ERROR)
    {
        return ERROR_CMD;
    }

    if (Reset_Memory_cmd(qspi, MT25TL01G_SPI_MODE) != NO_ERROR)
    {
        return ERROR_CMD;
    }

    //ожидаем готовность
    if (AutoPolling_MemReady(qspi, MT25TL01G_SPI_MODE) != NO_ERROR)
    {
        return ERROR_AUTOPOLLING;
    }

    //4 bytes
    if (cmd_send_function(qspi, MT25TL01G_SPI_MODE, ENTER_4BYTE_MODE) != NO_ERROR)
    {
        return ERROR_CMD;
    }

    if (DummyCycles_Config(qspi, NUMBER_DUMMY_CYCLES) != NO_ERROR)
    {
        return ERROR_CMD;
    }

    if (QSPI_En(qspi) != NO_ERROR)
    {
        return ERROR_CMD;
    }

    return NO_ERROR;
}

MT25TL01G_Error_t QSPI_FastRead(QSPI_HandleTypeDef *hqspi,
		MT25TL01G_Mode_t Mode,
		uint32_t Address,
		uint8_t *data_p,
		uint32_t data_size,
		uint32_t Timeout)
{
	QSPI_CommandTypeDef command_send;
    if (data_p == NULL || data_size == 0)
    {
        return ERROR_CMD;
    }

    command_send.InstructionMode = (Mode == MT25TL01G_QSPI_MODE) ?
    		QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
			command_send.Instruction = DTR_QUAD_IO_FAST_READ;
		    command_send.AddressMode = QSPI_ADDRESS_4_LINES;
		    command_send.AddressSize = QSPI_ADDRESS_32_BITS;
		    command_send.Address = Address;
		    command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
		    command_send.DataMode = QSPI_DATA_4_LINES;
		    command_send.DummyCycles = NUMBER_DUMMY_CYCLES;
		    command_send.NbData = data_size;
		    command_send.DdrMode = QSPI_DDR_MODE_ENABLE;
		    command_send.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
		    command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

		    if (HAL_QSPI_Command(hqspi, &command_send, Timeout) != HAL_OK)
		    {
		        return ERROR_CMD;
		    }

		    if (HAL_QSPI_Receive(hqspi, data_p, Timeout) != HAL_OK)
		    {
		        return ERROR_RECEIVE;
		    }

		    return NO_ERROR;
}


MT25TL01G_Error_t QSPI_WritePage(QSPI_HandleTypeDef *hqspi,
		MT25TL01G_Mode_t Mode,
		uint32_t Address,
		uint8_t *data_p,
		uint32_t data_size,
		uint32_t Timeout)
{
	QSPI_CommandTypeDef command_send;

    if (data_p == NULL || data_size == 0)
    {
        return ERROR_CMD;
    }

    if (data_size > PAGE_SIZE - (Address % PAGE_SIZE))
    {
        return ERROR_CMD;
    }

    if ((Address % 2) != 0 || (data_size % 2) != 0)
    {
        return ERROR_CMD;
    }

    if (AutoPolling_MemReady(hqspi, Mode) != NO_ERROR)
    {
        return ERROR_AUTOPOLLING;
    }

    if (cmd_send_function(hqspi, Mode, WRITE_ENABLE_CMD) != NO_ERROR)
    {
        return ERROR_CMD;
    }

    command_send.InstructionMode = (Mode == MT25TL01G_QSPI_MODE) ?
    		QSPI_INSTRUCTION_4_LINES : QSPI_INSTRUCTION_1_LINE;
			command_send.Instruction = PAGE_PROGRAM_4BYTE;
		    command_send.AddressMode = (Mode == MT25TL01G_QSPI_MODE) ?
		    QSPI_ADDRESS_4_LINES  : QSPI_ADDRESS_1_LINE;
		    command_send.AddressSize = QSPI_ADDRESS_32_BITS;
		    command_send.Address = Address;
		    command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
		    command_send.DataMode = (Mode == MT25TL01G_QSPI_MODE) ?
		    QSPI_DATA_4_LINES : QSPI_DATA_1_LINE;
		    command_send.DummyCycles = 0; //0 по табл 21
		    command_send.NbData = data_size;
		    command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
		    command_send.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
		    command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

		    if (HAL_QSPI_Command(hqspi, &command_send, Timeout) != HAL_OK)
		    {
		        return ERROR_CMD;
		    }

		    if (HAL_QSPI_Transmit(hqspi, data_p, Timeout) != HAL_OK)
		    {
		        return ERROR_TRANSMIT;
		    }

		    if (AutoPolling_MemReady(hqspi, Mode) != NO_ERROR)
		    {
		        return ERROR_AUTOPOLLING;
		    }

		    return NO_ERROR;
}

MT25TL01G_Error_t Read_Status_Reg(QSPI_HandleTypeDef *qspi,
                                 MT25TL01G_Mode_t Mode,
                                 uint8_t *reg)
{
    QSPI_CommandTypeDef command_send = {0};

    command_send.InstructionMode = (Mode == MT25TL01G_QSPI_MODE) ?
                                   QSPI_INSTRUCTION_4_LINES :
                                   QSPI_INSTRUCTION_1_LINE;

    command_send.Instruction = READ_STATUS_REG_CMD;
    command_send.AddressMode = QSPI_ADDRESS_NONE;
    command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;

    command_send.DataMode = (Mode == MT25TL01G_QSPI_MODE) ?
                            QSPI_DATA_4_LINES :
                            QSPI_DATA_1_LINE;

    command_send.DummyCycles = 0;
    command_send.NbData = 2;
    command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
    command_send.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
    command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

    if (HAL_QSPI_Command(qspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK)
    {
        return ERROR_CMD;
    }

    if (HAL_QSPI_Receive(qspi, reg, DEFAULT_TIMEOUT) != HAL_OK)
    {
        return ERROR_RECEIVE;
    }

    return NO_ERROR;
}

MT25TL01G_Error_t Sector_Erase(QSPI_HandleTypeDef *hqspi,
		MT25TL01G_Mode_t Mode,
		uint32_t Address,
		MT25TL01G_Erase_t Size)
{
	QSPI_CommandTypeDef command_send;
	uint32_t erase_size;

    switch (Size)
    {
        case MT25TL01G_ERASE_8KB:
            command_send.Instruction = SUBSECTOR_4KB_ERASE;
            erase_size = 8 * 1024;
            break;

        case MT25TL01G_ERASE_64KB:
            command_send.Instruction = SUBSECTOR_32KB_ERASE;
            erase_size = 64 * 1024;
            break;

        case MT25TL01G_ERASE_128KB:
            command_send.Instruction = SECTOR_64KB_ERASE;
            erase_size = 128 * 1024;
            break;

        default:
            return ERROR_CMD;
    }
    if (Address % erase_size != 0)
    {
        return ERROR_CMD;
    }

    if (AutoPolling_MemReady(hqspi, Mode) != NO_ERROR)
    {
        return ERROR_AUTOPOLLING;
    }

    if (cmd_send_function(hqspi, Mode, WRITE_ENABLE_CMD) != NO_ERROR)
    {
        return ERROR_CMD;
    }


    command_send.InstructionMode = (Mode == MT25TL01G_QSPI_MODE) ?
                                   QSPI_INSTRUCTION_4_LINES :
                                   QSPI_INSTRUCTION_1_LINE;

    command_send.AddressMode = (Mode == MT25TL01G_QSPI_MODE) ?
                               QSPI_ADDRESS_4_LINES :
                               QSPI_ADDRESS_1_LINE;

    command_send.AddressSize = QSPI_ADDRESS_32_BITS;
    command_send.Address = Address;
    command_send.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
    command_send.DataMode = QSPI_DATA_NONE;
    command_send.DummyCycles = 0;
    command_send.NbData = 0;
    command_send.DdrMode = QSPI_DDR_MODE_DISABLE;
    command_send.DdrHoldHalfCycle = QSPI_DDR_HHC_ANALOG_DELAY;
    command_send.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

    if (HAL_QSPI_Command(hqspi, &command_send, DEFAULT_TIMEOUT) != HAL_OK)
    {
        return ERROR_CMD;
    }

    if (AutoPolling_MemReady(hqspi, Mode) != NO_ERROR)
    {
        return ERROR_AUTOPOLLING;
    }

    return NO_ERROR;
}

MT25TL01G_Error_t Bulk_Erase(QSPI_HandleTypeDef *hqspi, MT25TL01G_Mode_t Mode)
{
    if (AutoPolling_MemReady(hqspi, Mode) != NO_ERROR)
    {
        return ERROR_AUTOPOLLING;
    }

    if (cmd_send_function(hqspi, Mode, WRITE_ENABLE_CMD) != NO_ERROR)
    {
        return ERROR_CMD;
    }

    if (cmd_send_function(hqspi, Mode, BULK_ERASE_CMD) != NO_ERROR)
    {
        return ERROR_CMD;
    }

    if (AutoPolling_MemReady_Extended(hqspi, Mode, BULK_ERASE_TIMEOUT) != NO_ERROR)
    {
        return ERROR_AUTOPOLLING;
    }

    return NO_ERROR;
}

MT25TL01G_Error_t QSPI_Write(QSPI_HandleTypeDef *hqspi,
		MT25TL01G_Mode_t Mode,
		uint32_t Address,
		uint8_t *data_p,
		uint32_t data_size,
		uint32_t Timeout)
{
    uint32_t write_size;
    MT25TL01G_Error_t status;

    if (data_p == NULL || data_size == 0)
    {
        return ERROR_CMD;
    }

    if ((Address % 2) != 0 || (data_size % 2) != 0)
    {
        return ERROR_CMD;
    }

    while (data_size > 0)
    {
        write_size = PAGE_SIZE - (Address % PAGE_SIZE); //512б адрес  0x100100 (1048832), write_size = 256

        if (write_size > data_size)
        {
            write_size = data_size;
        }

        status = QSPI_WritePage(hqspi, Mode, Address, data_p, write_size, Timeout);

        if (status != NO_ERROR)
        {
            return status;
        }

        Address += write_size;
        data_p += write_size;
        data_size -= write_size;
    }

    return NO_ERROR;
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */
/* USER CODE BEGIN Boot_Mode_Sequence_0 */
  int32_t timeout;
/* USER CODE END Boot_Mode_Sequence_0 */

/* USER CODE BEGIN Boot_Mode_Sequence_1 */
  /* Wait until CPU2 boots and enters in stop mode or timeout*/
  timeout = 0xFFFF;
  while((__HAL_RCC_GET_FLAG(RCC_FLAG_D2CKRDY) != RESET) && (timeout-- > 0));
  if ( timeout < 0 )
  {
  Error_Handler();
  }
/* USER CODE END Boot_Mode_Sequence_1 */
  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* Configure the peripherals common clocks */
  PeriphCommonClock_Config();
/* USER CODE BEGIN Boot_Mode_Sequence_2 */
/* When system initialization is finished, Cortex-M7 will release Cortex-M4 by means of
HSEM notification */
/*HW semaphore Clock enable*/
__HAL_RCC_HSEM_CLK_ENABLE();
/*Take HSEM */
HAL_HSEM_FastTake(HSEM_ID_0);
/*Release HSEM in order to notify the CPU2(CM4)*/
HAL_HSEM_Release(HSEM_ID_0,0);
/* wait until CPU2 wakes up from stop mode */
timeout = 0xFFFF;
while((__HAL_RCC_GET_FLAG(RCC_FLAG_D2CKRDY) == RESET) && (timeout-- > 0));
if ( timeout < 0 )
{
Error_Handler();
}
/* USER CODE END Boot_Mode_Sequence_2 */

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_QUADSPI_Init();
  MX_SDMMC1_SD_Init();
  MX_FATFS_Init();
  /* USER CODE BEGIN 2 */
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
  FATFS fileSystem;
  FIL filetest;

  UINT testbyte;
  char dst[64] = {0};
  char bmpname[32] = {0};
  uint16_t period;
  uint16_t pulse;
  uint16_t number;
  uint8_t image[57];

  if(f_mount(&fileSystem, SDPath, 1) != FR_OK) Error_Handler();

  //открываем файл с параметрами и считываем
  if(f_open(&filetest, "LAB3.txt", FA_READ)!= FR_OK) Error_Handler();
  if(f_read(&filetest, &dst[0], sizeof(dst), &testbyte)!= FR_OK) Error_Handler();
  if(f_close(&filetest) != FR_OK) Error_Handler();

  //тут парсим через stdio
  if (sscanf(dst, "%31[^,],%hu,%hu,%hu", bmpname, &period, &pulse, &number) != 4) Error_Handler();

  //открываем файл изх распарсенного текста и считываем 1 пиксель
  if (f_open(&filetest, bmpname, FA_READ) != FR_OK) Error_Handler();
  if (f_read(&filetest, image, sizeof(image), &testbyte) != FR_OK || testbyte != sizeof(image)) Error_Handler();
  if (f_close(&filetest) != FR_OK) Error_Handler();

  //смотримм цвет

  uint8_t max = image[54];
  char color = 'B';

  if (image[55] > max)
  {
      max = image[55];
      color = 'G';
  }
  if (image[56] > max)
  {
      max = image[56];
      color = 'R';
  }

  //светик активный в лоу
  if(period <= pulse) Error_Handler();

  GPIO_TypeDef *port;
  uint16_t pin;

  switch (color)
  {
      case 'B':
          port = four_GPIO_Port;
          pin = four_Pin;
          break;

      case 'G':
          port = one_GPIO_Port;
          pin = one_Pin;
          break;

      case 'R':
          port = three_GPIO_Port;
          pin = three_Pin;
          break;

      default:
          Error_Handler();
  }


  for(int i = 0; i < number; i++)
  {
	  HAL_GPIO_WritePin(port, pin, GPIO_PIN_RESET);
	  HAL_Delay(pulse);
	  HAL_GPIO_WritePin(port, pin, GPIO_PIN_SET);
	  HAL_Delay(period - pulse);
  }

  //создаем и записываем файл
  char output[32];

  int len = snprintf(output, sizeof(output), "%u,%c", max, color);
  if (f_open(&filetest, "Result.txt", FA_WRITE | FA_CREATE_ALWAYS) != FR_OK) Error_Handler();
  if (f_write(&filetest, &output[0], len, &testbyte) != FR_OK || testbyte != len) Error_Handler();
  if (f_close(&filetest) != FR_OK) Error_Handler();


  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	  asm("nop");
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Supply configuration update enable
  */
  HAL_PWREx_ConfigSupply(PWR_DIRECT_SMPS_SUPPLY);

  /** Configure the main internal regulator output voltage
  */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);

  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 5;
  RCC_OscInitStruct.PLL.PLLN = 192;
  RCC_OscInitStruct.PLL.PLLP = 4;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 4;
  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_2;
  RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOWIDE;
  RCC_OscInitStruct.PLL.PLLFRACN = 0;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_D3PCLK1|RCC_CLOCKTYPE_D1PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
  RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief Peripherals Common Clock Configuration
  * @retval None
  */
void PeriphCommonClock_Config(void)
{
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

  /** Initializes the peripherals clock
  */
  PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_QSPI|RCC_PERIPHCLK_SDMMC;
  PeriphClkInitStruct.PLL2.PLL2M = 5;
  PeriphClkInitStruct.PLL2.PLL2N = 80;
  PeriphClkInitStruct.PLL2.PLL2P = 2;
  PeriphClkInitStruct.PLL2.PLL2Q = 2;
  PeriphClkInitStruct.PLL2.PLL2R = 4;
  PeriphClkInitStruct.PLL2.PLL2RGE = RCC_PLL2VCIRANGE_2;
  PeriphClkInitStruct.PLL2.PLL2VCOSEL = RCC_PLL2VCOWIDE;
  PeriphClkInitStruct.PLL2.PLL2FRACN = 0;
  PeriphClkInitStruct.QspiClockSelection = RCC_QSPICLKSOURCE_PLL2;
  PeriphClkInitStruct.SdmmcClockSelection = RCC_SDMMCCLKSOURCE_PLL2;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief QUADSPI Initialization Function
  * @param None
  * @retval None
  */
static void MX_QUADSPI_Init(void)
{

  /* USER CODE BEGIN QUADSPI_Init 0 */

  /* USER CODE END QUADSPI_Init 0 */

  /* USER CODE BEGIN QUADSPI_Init 1 */

  /* USER CODE END QUADSPI_Init 1 */
  /* QUADSPI parameter configuration*/
  hqspi.Instance = QUADSPI;
  hqspi.Init.ClockPrescaler = 1;
  hqspi.Init.FifoThreshold = 1;
  hqspi.Init.SampleShifting = QSPI_SAMPLE_SHIFTING_NONE;
  hqspi.Init.FlashSize = 26;
  hqspi.Init.ChipSelectHighTime = QSPI_CS_HIGH_TIME_5_CYCLE;
  hqspi.Init.ClockMode = QSPI_CLOCK_MODE_0;
  hqspi.Init.DualFlash = QSPI_DUALFLASH_ENABLE;
  if (HAL_QSPI_Init(&hqspi) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN QUADSPI_Init 2 */

  /* USER CODE END QUADSPI_Init 2 */

}

/**
  * @brief SDMMC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SDMMC1_SD_Init(void)
{

  /* USER CODE BEGIN SDMMC1_Init 0 */

  /* USER CODE END SDMMC1_Init 0 */

  /* USER CODE BEGIN SDMMC1_Init 1 */

  /* USER CODE END SDMMC1_Init 1 */
  hsd1.Instance = SDMMC1;
  hsd1.Init.ClockEdge = SDMMC_CLOCK_EDGE_RISING;
  hsd1.Init.ClockPowerSave = SDMMC_CLOCK_POWER_SAVE_DISABLE;
  hsd1.Init.BusWide = SDMMC_BUS_WIDE_4B;
  hsd1.Init.HardwareFlowControl = SDMMC_HARDWARE_FLOW_CONTROL_ENABLE;
  hsd1.Init.ClockDiv = 4;
  if (HAL_SD_Init(&hsd1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SDMMC1_Init 2 */

  /* USER CODE END SDMMC1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOG_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOI_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOI, one_Pin|two_Pin|three_Pin|four_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin : PC13 */
  GPIO_InitStruct.Pin = GPIO_PIN_13;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : PI8 */
  GPIO_InitStruct.Pin = GPIO_PIN_8;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOI, &GPIO_InitStruct);

  /*Configure GPIO pins : one_Pin two_Pin three_Pin four_Pin */
  GPIO_InitStruct.Pin = one_Pin|two_Pin|three_Pin|four_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOI, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI15_10_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
