/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "crc.h"
#include "dma.h"
#include "i2c.h"
#include "quadspi.h"
#include "sdmmc.h"
#include "spi.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include "lvgl/lvgl.h"
#include "actions.h"
#include "display.h"
#include "ts.h"
#include "ui.h"
#include "vars.h"
#include "ui_types.h"
#include "calibration.h"
#include "logger.h"
#include "input_filter.h"
#include "dev_id_strings.h"

#include "uart.h"
#include "com_packet.h"
#include "fifo.h"
#include "lfs_conf.h"
#include "w25qxx.h"
#include "axis_control.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define PUTCHAR_PROTOTYPE int __io_putchar(int ch)

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
static bool touch_event_received = false;
input_filter_t pitch_filter;
input_filter_t roll_filter;
input_filter_t thrust_filter;
input_filter_t yaw_filter;
volatile axis_calibration_factors_t thrust_cal = { .physical_max = 2047,
                                          .physical_min = 0,
                                          .logical_max = 2047,
                                          .logical_min = 0,
                                          .zero = 2045,
                                          .physical_range = 2047,
                                          .logical_range = 2047,
                                          .step_size_pos = 0,
                                          .step_size_neg = 0,
                                          .is_inferred_zero = 0,
                                          .is_symmetric = 0 };
volatile axis_calibration_factors_t pitch_cal = { .physical_max = 1023,
                                         .physical_min = -1023,
                                         .logical_max = 1023,
                                         .logical_min = -1023,
                                         .zero = 0,
                                         .physical_range = 2047,
                                         .logical_range = 2047,
                                         .step_size_pos = 0.0f,
                                         .step_size_neg = 0,
                                         .is_inferred_zero = 0,
                                         .is_symmetric = 1,
										 .alpha = 0.3f };
volatile axis_calibration_factors_t roll_cal = { .physical_max = 1023,
                                        .physical_min = -1023,
                                        .logical_max = 1023,
                                        .logical_min = -1023,
                                        .zero = 0,
                                        .physical_range = 2047,
                                        .logical_range = 2047,
                                        .step_size_pos = 0,
                                        .step_size_neg = 0,
                                        .is_inferred_zero = 0,
                                        .is_symmetric = 1 };
volatile axis_calibration_factors_t yaw_cal = { .physical_max = 1023,
                                       .physical_min = -1023,
                                       .logical_max = 1023,
                                       .logical_min = -1023,
                                       .zero = 0,
                                       .physical_range = 2047,
                                       .logical_range = 2047,
                                       .step_size_pos = 0,
                                       .step_size_neg = 0,
                                       .is_inferred_zero = 0,
                                       .is_symmetric = 1 };

lv_display_t *disp;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
static bool checki2caddr(uint8_t*);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
int32_t demo_axis_update(volatile axis_calibration_factors_t* cal, int32_t curval, bool* dir_up)	{
	if(*dir_up)	{
		if(curval + 2 > cal->physical_max)	{
			*dir_up = false;
		}
		else	{
			curval +=2;
		}
	}
	else	{
		if(curval - 2 < cal->physical_min)	{
			*dir_up = true;
		}
		else	{
			curval -= 2;
		}
	}
	return curval;
}

void axis_init()    {
    init_axis_handle(get_axis_handle(axis_pitch), axis_pitch, &pitch_cal);
    set_var_pitch_is_connected(true);
    set_var_pitch_axis_disabled(false);
    input_filter_init(&pitch_filter, pitch_cal.alpha);
    recalculate_calibration(&pitch_cal);
    init_axis_handle(get_axis_handle(axis_roll), axis_roll, &roll_cal);
    set_var_roll_is_connected(true);
    set_var_roll_axis_disabled(false);
    input_filter_init(&roll_filter, roll_cal.alpha);
    recalculate_calibration(&roll_cal);
    init_axis_handle(get_axis_handle(axis_thrust), axis_thrust, &thrust_cal);
    set_var_thrust_is_connected(true);
    set_var_thrust_axis_disabled(false);
    input_filter_init(&thrust_filter, thrust_cal.alpha);
    recalculate_calibration(&thrust_cal);
    init_axis_handle(get_axis_handle(axis_yaw), axis_yaw, &yaw_cal);
    set_var_yaw_is_connected(true);
    set_var_yaw_axis_disabled(false);
    input_filter_init(&yaw_filter, yaw_cal.alpha);
    recalculate_calibration(&yaw_cal);
}


static void print_boot_msg() {
    log_printf("\n");
	log_info("\033[0;37mBooting from internal flash...");
    uint32_t uuid[3] =  {HAL_GetUIDw0(), HAL_GetUIDw1(), HAL_GetUIDw2()}; 
    uint32_t devid = HAL_GetDEVID();
    log_info("\033[0;37mDevice family: %s, Device revision: 0x%04x", get_stm32_family_str((uint16_t)(devid & 0x0FFF)),(uint16_t)((devid >> 16) & 0xFFFF));
    log_info("\033[0;37mDevice UID: %lu%lu%lu", uuid[0], uuid[1], uuid[2]);
	RCC_ClkInitTypeDef clk;
	uint32_t flashLatency;
	HAL_RCC_GetClockConfig(&clk, &flashLatency);
	uint32_t sysclk = HAL_RCC_GetSysClockFreq();
	uint32_t hclk = HAL_RCC_GetHCLKFreq();
	uint32_t pclk1 = HAL_RCC_GetPCLK1Freq();
	uint32_t pclk2 = HAL_RCC_GetPCLK2Freq();
    log_info("\033[0;37msysclk: %lu, hclk: %lu, pclk1: %lu, pclk2: %lu, flash_latency: %lu",
                sysclk, hclk, pclk1, pclk2, flashLatency);
}

static void ts_i2c_probe()  {
    log_info("Checking I2C bus for screen...");

	uint8_t addr = 0;
	HAL_GPIO_WritePin(CTP_RST_GPIO_Port, CTP_RST_Pin, GPIO_PIN_SET);
	if ( true == checki2caddr(&addr)) {
		log_info("Found I2C screen at address: %#02x!", addr);
	}
	else {
		log_warning("No I2C devices found on bus!");
	}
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

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */


  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_I2C1_Init();
  MX_QUADSPI_Init();
  MX_USART2_UART_Init();
  MX_USART3_UART_Init();
  MX_UART4_Init();
  MX_CRC_Init();
  MX_SDMMC1_SD_Init();
  MX_SPI2_Init();
  /* USER CODE BEGIN 2 */
    print_boot_msg();
    ts_i2c_probe();
	HAL_GPIO_WritePin(DISP_SD_CS_GPIO_Port, DISP_SD_CS_Pin, GPIO_PIN_SET);
	lv_init();
	disp_init();
    axis_init();
	ui_init();
    log_info("Initialization complete, jumping to main loop");
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

	uint32_t lv_update_delay = lv_timer_handler();
	uint32_t lv_last_update = HAL_GetTick();
	uint32_t axis_update_time = HAL_GetTick();
    uint32_t full_refresh_countdown = 200;

    int32_t pval =0;
    int32_t rval = 0;
    int32_t yval = 0;
    int32_t tval = 0;
    bool pdir = true;
    bool rdir = true;
    bool ydir = true;
    bool tdir = true;

	while (1) {
		if (HAL_GetTick() - lv_last_update >= lv_update_delay) {
			ui_tick();
			lv_update_delay = lv_timer_handler();
			lv_last_update = HAL_GetTick();
            full_refresh_countdown--;
            if(full_refresh_countdown == 0) {
                lv_obj_invalidate(lv_scr_act());
                full_refresh_countdown = 200;
            }
		}
		if(HAL_GetTick()-axis_update_time >2)	{
            tval = apply_calibration(&thrust_cal, demo_axis_update(&thrust_cal,tval,&tdir));
			set_var_thrust_axis_value(tval);
            pval = apply_calibration(&pitch_cal, demo_axis_update(&pitch_cal,pval,&pdir));
			set_var_pitch_axis_value(pval);
            rval = apply_calibration(&roll_cal, demo_axis_update(&roll_cal,rval,&rdir));
			set_var_roll_axis_value(rval);
            yval = apply_calibration(&yaw_cal, demo_axis_update(&yaw_cal,yval,&ydir));
			set_var_yaw_axis_value(yval);
            action_update_cyclic_box(NULL);
			axis_update_time = HAL_GetTick();
		}

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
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
  HAL_PWREx_ConfigSupply(PWR_LDO_SUPPLY);

  /** Configure the main internal regulator output voltage
  */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE0);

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
  RCC_OscInitStruct.PLL.PLLP = 2;
  RCC_OscInitStruct.PLL.PLLQ = 5;
  RCC_OscInitStruct.PLL.PLLR = 2;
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

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
	switch (GPIO_Pin) {
	case CTP_INT_Pin:
		touch_event_received = true;
		break;
	case BTN_K1_Pin:
		break;
	default:
		break;
	}
}

static bool checki2caddr(uint8_t *address) {
	for (int i = 0; i < 0xFF; i++) {
		if (HAL_OK
		        == HAL_I2C_Mem_Write(&hi2c1, i, 0xA8, I2C_MEMADD_SIZE_8BIT,
		                             address, 1, 50)) {
			*address = i;
			return true;
		}
	}
	return false;
}

PUTCHAR_PROTOTYPE {
	/* Place your implementation of fputc here */
	/* e.g. write a character to the USART1 and Loop until the end of transmission */
	HAL_UART_Transmit(&huart2, (uint8_t*) &ch, 1, 0xFFFF);
	//CDC_Transmit_FS((uint8_t*)&ch, 1);

	return ch;
}

int _write(int fd, char *ptr, int len) {

	HAL_UART_Transmit(&huart2, (uint8_t*) ptr, len, HAL_MAX_DELAY);
	return len;
}

#ifdef USE_HAL_ERRORHANDLER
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
	while (1) {
	}
}
#endif
  /* USER CODE END Error_Handler_Debug */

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
      printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
