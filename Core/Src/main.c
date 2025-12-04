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
#include "dma.h"
#include "dma2d.h"
#include "i2c.h"
#include "quadspi.h"
#include "sdmmc.h"
#include "spi.h"
#include "usart.h"
#include "usb_device.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "lvgl/lvgl.h"
#include "display.h"
#ifdef RUN_BENCHMARK
	#include "lvgl/demos/lv_demos.h"
#endif
#include "ts.h"
#include "ui.h"
#include "vars.h"
//#include "usbd_cdc_if.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef struct __attribute__((packed)) {
	int16_t physical_max;
	int16_t physical_min;
	int16_t physical_range;
	int16_t logical_max;
	int16_t logical_min;
	int16_t logical_range;
	int16_t zero;
	float step_size;
	uint8_t is_reversed;
	uint8_t is_symmetric;
} axis_calibration_factors_t;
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
extern volatile uint32_t flush_start_time;
extern volatile uint32_t flush_time;
static bool touch_event_received = false;
volatile axis_calibration_factors_t thrust_cal = { .physical_max = 2047,
                                          .physical_min = 0,
                                          .logical_max = 2047,
                                          .logical_min = 0,
                                          .zero = 2045,
                                          .physical_range = 2047,
                                          .logical_range = 2047,
                                          .step_size = 0,
                                          .is_reversed = 0,
                                          .is_symmetric = 0 };
volatile axis_calibration_factors_t pitch_cal = { .physical_max = 1023,
                                         .physical_min = -1023,
                                         .logical_max = 1023,
                                         .logical_min = -1023,
                                         .zero = 0,
                                         .physical_range = 2047,
                                         .logical_range = 2047,
                                         .step_size = 0,
                                         .is_reversed = 0,
                                         .is_symmetric = 1 };
volatile axis_calibration_factors_t roll_cal = { .physical_max = 1023,
                                        .physical_min = -1023,
                                        .logical_max = 1023,
                                        .logical_min = -1023,
                                        .zero = 0,
                                        .physical_range = 2047,
                                        .logical_range = 2047,
                                        .step_size = 0,
                                        .is_reversed = 0,
                                        .is_symmetric = 0 };
volatile axis_calibration_factors_t yaw_cal = { .physical_max = 1023,
                                       .physical_min = -1023,
                                       .logical_max = 1023,
                                       .logical_min = -1023,
                                       .zero = 0,
                                       .physical_range = 2047,
                                       .logical_range = 2047,
                                       .step_size = 0,
                                       .is_reversed = 0,
                                       .is_symmetric = 1 };

lv_display_t *disp;
static uint32_t lv_time_log[100] = {0};
static uint32_t flush_time_log[100] = {0};
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
//void _Error_Handler(const char* file, int line);
static bool checki2caddr(uint8_t*);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
int32_t demo_axis_update(volatile axis_calibration_factors_t* cal) {
	if(cal->is_symmetric)	{
		if(cal->zero + 2 > cal->logical_max)	{
			cal->is_symmetric = 0;
		}
		else	{
			cal->zero += 2;
		}
	}
	else	{
		if(cal->zero - 2 < cal->logical_min)	{
			cal->is_symmetric = 1;
		}
		else	{
			cal->zero -= 2;
		}
	}
	return cal->zero;
}

void update_average(uint32_t lvtime, uint32_t flushtime)	{
	static uint32_t log_idx = 0;
	lv_time_log[log_idx] = lvtime;
	flush_time_log[log_idx] = flushtime;
	log_idx++;
	if(log_idx >= 100)	{
		log_idx = 0;
	}
}
uint32_t get_lv_avg(void)	{
	uint32_t avg = 0;
	for(int i=0;i<100;i++){
		avg += lv_time_log[i];
	}
	avg = avg/100;
	return avg;
}
uint32_t get_flush_avg(void)	{
	uint32_t avg = 0;
	for(int i=0;i<100;i++){
		avg += flush_time_log[i];
	}
	avg = avg/100;
	return avg;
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

	// USART2 kernel clock:
	// uint32_t usart2_clk = HAL_RCCEx_GetPeriphCLKFreq(RCC_PERIPHCLK_USART2);
  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */
	RCC_ClkInitTypeDef clk;
	uint32_t flashLatency;
	HAL_RCC_GetClockConfig(&clk, &flashLatency);

	uint32_t sysclk = HAL_RCC_GetSysClockFreq();
	uint32_t hclk = HAL_RCC_GetHCLKFreq();
	uint32_t pclk1 = HAL_RCC_GetPCLK1Freq();
	uint32_t pclk2 = HAL_RCC_GetPCLK2Freq();
	printf("[Info]\tsysclk: %lu,\thclk: %lu,\tpclk1: %lu,\tpclk2: %lu,\tflash_latency: %lu\n",
	       sysclk, hclk, pclk1, pclk2, flashLatency);

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_QUADSPI_Init();
  MX_SDMMC1_SD_Init();
  MX_I2C1_Init();
  MX_SPI2_Init();
  MX_USB_DEVICE_Init();
  MX_DMA2D_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */
	// USART2 kernel clock:
	printf("\n");
	printf("[Info]\tChecking I2C addresses for match...\n");
	uint8_t addr = 0;
	HAL_GPIO_WritePin(CTP_RST_GPIO_Port, CTP_RST_Pin, GPIO_PIN_SET);
	if ( true == checki2caddr(&addr)) {
		printf("[Info]\tFound I2C device at address: %#02x!\n", addr);
	}
	else {
		printf("[Info]\tNo I2C devices found on bus!\n");
	}

	lv_init();
	disp_init();
	//disp_test();
	ui_init();
	/*
	 disp = lv_st7796_create(320, 480, LV_LCD_FLAG_NONE, disp_send_cmd,
	 disp_send_color);
	 lv_display_set_rotation(disp, LV_DISPLAY_ROTATION_90);
	 lv_display_set_buffers(disp, fb, NULL, sizeof(fb),
	 LV_DISPLAY_RENDER_MODE_DIRECT);
	 lv_display_set_flush_cb(disp, disp_flush);
	 */

	//ui_init(disp);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
	//disp_test();
#ifdef RUN_BENCHMARK
	int argc = 3;
	char *argv[3] = { "null\0", "benchmark\0", "1\0" };
	//char *argv[3] = { "null\0", "widgets\0", "1\0" };
	if (!lv_demos_create(&argv[1], argc - 1)) {
		lv_demos_show_help();
	}
#endif
	uint32_t touchtimer = HAL_GetTick();
	uint32_t lv_update_time = 0;
	uint32_t log_time = HAL_GetTick();
	uint32_t lv_update_delay = lv_timer_handler();
	uint32_t lv_last_update = HAL_GetTick();

	while (1) {
		// if(touch_event_received)    {
		if (HAL_GetTick() - touchtimer >= 5) {

			touch_event_received = false;
			TS_State_t state;
			int32_t ret = TS_GetState(0, &state);
			if (ret == TS_ERROR_NONE && state.TouchDetected == true) {
				//printf("[Info]\tTouch event received! Coordinates: \tX:%lu \tY:%lu, Touch detected: %s\n",state.TouchX, state.TouchY,state.TouchDetected ? "true" : "false");
			}
			touchtimer = HAL_GetTick();
		}
		if (HAL_GetTick() - lv_last_update >= lv_update_delay) {
			lv_update_time = HAL_GetTick();
			ui_tick();
			//disp_test_update();
			lv_update_delay = lv_timer_handler();
			lv_last_update = HAL_GetTick();

			lv_update_time = HAL_GetTick()-lv_update_time;
			update_average(lv_update_time, flush_time);
		}
		if(HAL_GetTick() - log_time > 200)	{
			uint32_t lv_avg = get_lv_avg();
			uint32_t flush_avg = get_flush_avg();
			//printf("[Info]\tLVGL average time: %lums,\tFlush average time: %lums\n", lv_avg,flush_avg);
			log_time = HAL_GetTick();
		}
		set_var_thrust_axis_value(demo_axis_update(&thrust_cal));
		set_var_pitch_axis_value(demo_axis_update(&pitch_cal));
		set_var_roll_axis_value(demo_axis_update(&roll_cal));
		set_var_yaw_axis_value(demo_axis_update(&yaw_cal));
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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI48|RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSI48State = RCC_HSI48_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 5;
  RCC_OscInitStruct.PLL.PLLN = 192;
  RCC_OscInitStruct.PLL.PLLP = 2;
  RCC_OscInitStruct.PLL.PLLQ = 10;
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

#else
void _Error_Handler(const char *file, int line) {
	__disable_irq();
	printf("[Error]\tSoft fault reached at line %d in file %s\n", line, file);
	__BKPT();
	while (1) {
		;;
	}
#endif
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
