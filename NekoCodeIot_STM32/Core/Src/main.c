/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#include "i2c.h"
#include "spi.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include "bme680.h"
#include "bme680_spi.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
BME680_HandleTypeDef bme680;
int32_t temperature = 0;
int32_t hum = 0;
int32_t press = 0;
uint16_t gas_raw = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */
  /* Initialize SPI transfer buffers properly */
  /* Use local variables for TX/RX instead of invalid pointers */
  
  /* USER CODE NOTE: move actual transfer to after peripheral init */
  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();
  MX_SPI2_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */
  uint8_t message[] = "HELLO\r\n";
  uint32_t raw_pressure = 415328;
  char tx_buffer[64];
  const char tx_bufferError[] = "BME680 initialization error\r\n";


  
  const BME680_Config bme680_config = {
      .user_context = &hspi2,
      .read_cb_8 = BME680_SPI_ReadCallback,
      .write_cb_8 = BME680_SPI_WriteCallback,
      .delay_cb = BME680_HAL_DelayCallback,
  };

  if (BME680_Init(&bme680, &bme680_config) != BME680_OK) {
      // Handle initialization error
         HAL_UART_Transmit(&huart2,(uint8_t *)tx_bufferError,sizeof(tx_bufferError) - 1U, 100);
         Error_Handler();
  } // Initialize BME680 with SPI callbacks




  if(BME680_SetMode(&bme680, BME680_SLEEP_MODE)  != BME680_OK ||
     BME680_SetHumidityOversampling(&bme680, BME680_OVERSAMPLING_4X) != BME680_OK ||
     BME680_SetTemperatureOversampling(&bme680, BME680_OVERSAMPLING_1X) != BME680_OK ||
     BME680_SetPressureOversampling(&bme680, BME680_OVERSAMPLING_4X) != BME680_OK) {
      // Handle configuration error
      const char tx_bufferError[] = "BME680 configuration error\r\n";
      HAL_UART_Transmit(&huart2,(uint8_t *)tx_bufferError,sizeof(tx_bufferError) - 1U, 100);
      Error_Handler();
  }

  HAL_Delay(108); // Wait for the sensor to settle after setting the mode
  BME680_ReadTemperature(&bme680, &temperature); // Read temperature from BME680
  /* USER CODE END 2 */
  const char test_frame[] = "TEMP:nan\n";
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {//TEST
	 
    
    if(BME680_SetMode(&bme680, BME680_FORCED_MODE) != BME680_OK) { // Set BME680 to forced mode
        const char tx_bufferError[] = "BME680 mode setting error\r\n";
        HAL_UART_Transmit(&huart2, (uint8_t *)tx_bufferError, sizeof(tx_bufferError) - 1U, 100);
        continue;
    }

    HAL_Delay(108);

    
    if (BME680_ReadTemperature(&bme680, &temperature) != BME680_OK ||
        BME680_ReadHumidity(&bme680, &hum) != BME680_OK ||
        BME680_ReadPressure(&bme680, &press) != BME680_OK ||
        BME680_ReadGasRaw(&bme680, &gas_raw) != BME680_OK)
    {
        const char tx_bufferError[] = "BME680 read error\r\n";
        HAL_UART_Transmit(&huart2, (uint8_t *)tx_bufferError, sizeof(tx_bufferError) - 1U, 100);
        continue;
    }

    int len = snprintf(tx_buffer, sizeof(tx_buffer),  "TEMP:%ld\nHUM:%ld\nPRESS:%ld\nGAS:%lu\n", (long)temperature,
                       (long)hum, (long)press, (unsigned long)gas_raw);
    if (len > 0 && len < sizeof(tx_buffer))
    {
        HAL_UART_Transmit(&huart2, (uint8_t *)tx_buffer, len, 100);
    }




    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

    // Wait 2 seconds before next reading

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
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  RCC_OscInitStruct.PLL.PREDIV = RCC_PREDIV_DIV1;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_USART1|RCC_PERIPHCLK_USART2
                              |RCC_PERIPHCLK_I2C1;
  PeriphClkInit.Usart1ClockSelection = RCC_USART1CLKSOURCE_PCLK2;
  PeriphClkInit.Usart2ClockSelection = RCC_USART2CLKSOURCE_PCLK1;
  PeriphClkInit.I2c1ClockSelection = RCC_I2C1CLKSOURCE_HSI;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
int __io_putchar(int ch)
{
  /* Place your implementation of fputc here */
  /* e.g. write a character to the USART2 and Loop until the end of transmission */
  HAL_UART_Transmit(&huart2, (uint8_t *)&ch, 1, 0xFFFF);

  return ch;
}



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
