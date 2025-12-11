/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "stm32h7xx_hal.h"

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

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define FLASH_IO2_Pin GPIO_PIN_2
#define FLASH_IO2_GPIO_Port GPIOE
#define BTN_K1_Pin GPIO_PIN_3
#define BTN_K1_GPIO_Port GPIOE
#define BTN_K1_EXTI_IRQn EXTI3_IRQn
#define LED_1_Pin GPIO_PIN_1
#define LED_1_GPIO_Port GPIOA
#define FLASH_CLK_Pin GPIO_PIN_2
#define FLASH_CLK_GPIO_Port GPIOB
#define LCD_CS_Pin GPIO_PIN_12
#define LCD_CS_GPIO_Port GPIOB
#define DISP_SD_CS_Pin GPIO_PIN_8
#define DISP_SD_CS_GPIO_Port GPIOD
#define LCD_RST_Pin GPIO_PIN_9
#define LCD_RST_GPIO_Port GPIOD
#define LCD_RS_Pin GPIO_PIN_10
#define LCD_RS_GPIO_Port GPIOD
#define FLASH_DI_Pin GPIO_PIN_11
#define FLASH_DI_GPIO_Port GPIOD
#define FLASH_DO_Pin GPIO_PIN_12
#define FLASH_DO_GPIO_Port GPIOD
#define FLASH_IO3_Pin GPIO_PIN_13
#define FLASH_IO3_GPIO_Port GPIOD
#define CTP_INT_Pin GPIO_PIN_5
#define CTP_INT_GPIO_Port GPIOB
#define CTP_INT_EXTI_IRQn EXTI9_5_IRQn
#define FLASH_CS_Pin GPIO_PIN_6
#define FLASH_CS_GPIO_Port GPIOB
#define CTP_SDA_Pin GPIO_PIN_7
#define CTP_SDA_GPIO_Port GPIOB
#define CTP_SCL_Pin GPIO_PIN_8
#define CTP_SCL_GPIO_Port GPIOB
#define CTP_RST_Pin GPIO_PIN_9
#define CTP_RST_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */
extern void _Error_Handler(const char *, int);
#define Error_Handler() _Error_Handler(__FILE__, __LINE__)
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
