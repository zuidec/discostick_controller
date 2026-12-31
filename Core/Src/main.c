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
#include "tim.h"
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
#include "axis_control.h"
#include "logger.h"
#include "input_filter.h"
#include "dev_id_strings.h"
#include "uart.h"
#include "com_packet.h"
#include "fifo.h"
#include "lfs_conf.h"
#include "bus.h"
#include "qspi_bus.h"
#include "axis_control.h"
#include "com_port.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
#define CONSOLE_CONFIG_VERSION (1)
struct config_t {
    uint8_t version;
    uint8_t log_uart;
    uint8_t bus_uart;
    uint8_t logging_enabled;
} __attribute__((packed));

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#define LOG_PREFIX        "[console]"
#define ROLL_ALPHA        0.3f
#define PITCH_ALPHA       0.3f
#define CFG_FILENAME      "console_config"
const uint8_t dev_com_addr = COM_ADDR_CTRL;
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

// These two are extern variables used and set in the UI module
input_filter_t pitch_filter, roll_filter, thrust_filter, yaw_filter;
axis_handle_t pitch, roll, yaw, thrust;

typedef struct {
    axis_handle_t* handle;
    com_addr_t addr;
    uint16_t axis_raw;
    union {
        uint8_t* raw;
        cyclic_report_t* cyclic;
        collective_report_t* collective;
        pedal_report_t* pedal;
    } report;
} axis_union_t;

axis_union_t pitch_axis, roll_axis, yaw_axis, thrust_axis;

static uint8_t stdout_buf[128] = {0};
struct config_t console_config = {0};

lv_display_t* disp;
static bool touch_event_received = false;

static uart_handle_t uart_4;
static uart_handle_t uart_3;
static uart_handle_t uart_2;

static cyclic_report_t cyclic_report = {0};
static collective_report_t coll_report = {0};
static pedal_report_t pedal_report = {0};

// bool collective_connected, pedals_connected, cyclic_connected= false;

bus_t f_handle;
qspi_bus_ctx_t qspi_ctx = {&hqspi, 100};
uart_handle_t *uart_coll, *uart_aux, *uart_log = (uart_handle_t*)NULL;
com_port_t coll_port, log_port;

// Callback declarations
com_response_t command_cb(com_packet_t* cmd, com_packet_t* reply);
void data_cb(com_packet_t* packet);
const com_port_cfg_t cp_config = {
    .addr = dev_com_addr,
    .get_addr_port = NULL,
    .command_cb = command_cb,
    .receive_cb = data_cb};

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

static bool checki2caddr(uint8_t*);
static void ts_i2c_probe(void);
static void print_boot_msg(void);
uint32_t crc_cb(uint32_t* buffer, uint32_t size);

// void init_gpio_state(void);
void init_filesystem(void);
void init_com_packets(void);
void init_axis(axis_union_t*, axis_t, bool);

void get_connected_devices(void);
void set_axis_calibrations(com_packet_t*);
void request_calibrations(com_port_t* port);
static void poll_calibration(void);
static void set_axis_values(axis_union_t*);
static void set_axis_connection(axis_t, bool);
static com_addr_t get_axis_addr(uint8_t axis);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
 * @brief  The application entry point.
 * @retval int
 */
int main(void) {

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
    MX_SDMMC1_SD_Init();
    MX_SPI2_Init();
    MX_USART3_UART_Init();
    MX_UART4_Init();
    MX_CRC_Init();
    MX_TIM6_Init();
    MX_USART2_UART_Init();
    /* USER CODE BEGIN 2 */
    // UARTS: Collective: 2, Aux: 3
    setvbuf(stdout, stdout_buf, _IOLBF, sizeof(stdout_buf));
    print_boot_msg();
    uart_coll = &uart_2;
    uart_log = &uart_3;
    // uart_coll->huart->ReceptionType = HAL_UART_RECEPTION_TOIDLE;
    // uart_log->huart->ReceptionType = HAL_UART_RECEPTION_TOIDLE;
    if(UART_OK != uart_init(uart_log, &huart3)) {
        if(UART_OK != uart_init(uart_log, &huart3)) {
            // Fall back to plain HAL_UART function
            uart_log = NULL;
            log_error("%sFailed to initialize log UART", LOG_PREFIX);
        }
    }

    if(UART_OK != uart_init(uart_coll, &huart2)) {
        if(UART_OK != uart_init(uart_coll, &huart2)) {
            log_error("%sFailed to initialize collective UART", LOG_PREFIX);
        }
    }
    init_com_packets();
    com_port_init(&coll_port, uart_coll, &cp_config);

    // init_gpio_state();
    if(GPIO_PIN_SET == HAL_GPIO_ReadPin(RS232_EN_GPIO_Port, RS232_EN_Pin)) {
        // collective_connected = true;
        log_info("%sCollective connected", LOG_PREFIX);
    }

    init_filesystem();
    ts_i2c_probe();
    HAL_GPIO_WritePin(DISP_SD_CS_GPIO_Port, DISP_SD_CS_Pin, GPIO_PIN_SET);
    lv_init();
    disp_init();
    init_axis(&pitch_axis, axis_pitch, false);
    init_axis(&roll_axis, axis_roll, false);
    init_axis(&yaw_axis, axis_yaw, false);
    init_axis(&thrust_axis, axis_thrust, false);
    get_connected_devices();
    set_var_discostick_bus_uart(console_config.bus_uart);
    set_var_log_bus_uart(console_config.log_uart);
    set_var_log_bus_enabled(console_config.logging_enabled);
    ui_init();

    log_info("%sAll initialization complete, jumping to main program loop", LOG_PREFIX);
    /* USER CODE END 2 */

    /* Infinite loop */
    /* USER CODE BEGIN WHILE */

    uint32_t lv_update_delay = lv_timer_handler();
    uint32_t lv_last_update = HAL_GetTick();
    uint32_t axis_update_time = HAL_GetTick();
    uint32_t full_refresh_countdown = 200;

    int32_t pval = 0;
    int32_t rval = 0;
    int32_t yval = 0;
    int32_t tval = 0;

    while(1) {
        if(HAL_GetTick() - lv_last_update >= lv_update_delay) {
            ui_tick();
            lv_update_delay = lv_timer_handler();
            lv_last_update = HAL_GetTick();
            full_refresh_countdown--;
            if(full_refresh_countdown == 0) {
                lv_obj_invalidate(lv_scr_act());
                full_refresh_countdown = 200;
            }
        }
        if(HAL_GetTick() - axis_update_time > 1000) {
            tval = coll_report.thrust;
            set_var_thrust_axis_value(tval);
            pval = cyclic_report.pitch;
            set_var_pitch_axis_value(pval);
            rval = cyclic_report.roll;
            set_var_roll_axis_value(rval);
            yval = pedal_report.yaw;
            set_var_yaw_axis_value(yval);
            action_update_cyclic_box(NULL);
            axis_update_time = HAL_GetTick();
        }

        com_port_update(&coll_port);
        uart_update(uart_log);
        poll_calibration();
        /* USER CODE END WHILE */

        /* USER CODE BEGIN 3 */
    }
    /* USER CODE END 3 */
}

/**
 * @brief System Clock Configuration
 * @retval None
 */
void SystemClock_Config(void) {
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    /** Supply configuration update enable
     */
    HAL_PWREx_ConfigSupply(PWR_LDO_SUPPLY);

    /** Configure the main internal regulator output voltage
     */
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE0);

    while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {
    }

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
    if(HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
        Error_Handler();
    }

    /** Initializes the CPU, AHB and APB buses clocks
     */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2 | RCC_CLOCKTYPE_D3PCLK1 | RCC_CLOCKTYPE_D1PCLK1;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
    RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;

    if(HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK) {
        Error_Handler();
    }
}

/* USER CODE BEGIN 4 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
    switch(GPIO_Pin) {
        case CTP_INT_Pin:
            touch_event_received = true;
            break;
        case BTN_K1_Pin:
            break;
        default:
            break;
    }
}

static void print_boot_msg(void) {
    log_printf("\n");
    log_info("\033[0;37mBooting from internal flash...");
    uint32_t uuid[3] = {HAL_GetUIDw0(), HAL_GetUIDw1(), HAL_GetUIDw2()};
    uint32_t devid = HAL_GetDEVID();
    log_info("\033[0;37mDevice family: %s, Device revision: 0x%04x", get_stm32_family_str((uint16_t)(devid & 0x0FFF)), (uint16_t)((devid >> 16) & 0xFFFF));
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

static void ts_i2c_probe(void) {
    log_info("Checking I2C bus for screen...");

    uint8_t addr = 0;
    HAL_GPIO_WritePin(CTP_RST_GPIO_Port, CTP_RST_Pin, GPIO_PIN_SET);
    if(true == checki2caddr(&addr)) {
        log_info("%sFound I2C screen at address: %#02x!", LOG_PREFIX, addr);
    }
    else {
        log_warning("%sNo I2C devices found on bus!", LOG_PREFIX);
    }
}

static bool checki2caddr(uint8_t* address) {
    for(int i = 0; i < 0xFF; i++) {
        if(HAL_OK == HAL_I2C_Mem_Write(&hi2c1, i, 0xA8, I2C_MEMADD_SIZE_8BIT,
                                       address, 1, 50)) {
            *address = i;
            return true;
        }
    }
    return false;
}

uint32_t crc_cb(uint32_t* buffer, uint32_t size) {
    return HAL_CRC_Calculate(&hcrc, buffer, size);
}

void init_com_packets(void) {
    if(false == com_packet_init(dev_com_addr, crc_cb, HAL_GetTick)) {
        log_error("%sFailed to initialize com packet interface", LOG_PREFIX);
    }
    else {
        com_packet_logger_cb(log_error);
    }
}

static void set_axis_connection(axis_t axis, bool connected) {
    switch(axis) {
        case axis_pitch:
        case axis_roll:
            set_var_pitch_is_connected(connected);
            set_var_pitch_axis_disabled(!connected);
            pitch.is_connected = connected;
            set_var_roll_is_connected(connected);
            set_var_roll_axis_disabled(!connected);
            roll.is_connected = connected;
            break;
        case axis_thrust:
            set_var_thrust_is_connected(connected);
            set_var_thrust_axis_disabled(!connected);
            thrust.is_connected = connected;
            break;
        case axis_yaw:
            set_var_yaw_is_connected(connected);
            set_var_yaw_axis_disabled(!connected);
            yaw.is_connected = connected;
            break;
        default:
            break;
    }
}

void init_axis(axis_union_t* handle, axis_t axis, bool connected) {
    handle->handle = get_axis_handle(axis);
    init_ui_axis_handle(handle->handle, axis);
    switch(axis) {
        case axis_pitch:
        case axis_roll:
            set_axis_connection(axis, connected);
            handle->addr = COM_ADDR_CYCLIC;
            handle->report.cyclic = &cyclic_report;
            handle->axis_raw = 0;
            break;
        case axis_thrust:
            set_axis_connection(axis, connected);
            handle->addr = COM_ADDR_COLL;
            handle->report.collective = &coll_report;
            handle->axis_raw = 0;
            break;
        case axis_yaw:
            set_axis_connection(axis, connected);
            handle->addr = COM_ADDR_PEDAL;
            handle->report.pedal = &pedal_report;
            handle->axis_raw = 0;
            break;
        default:
            break;
    }
}

void init_filesystem(void) {
    HAL_Delay(10); // Give flash module some time to come up
    qspi_bus_init(&f_handle, &qspi_ctx);
    int32_t result = init_flashfs(&f_handle);
    if(result == W25Q_ERR_BADID) {
        log_error("%sWrong flash chip or config. Cannot continue, halting execution.", LOG_PREFIX);
        HARDFAULT_HANDLING_ASM();
    }
    else if(result == W25Q_ERR_TIMEOUT) {
        log_error("%sTimed out during flash init. Cannot continue, halting execution.", LOG_PREFIX);
        HARDFAULT_HANDLING_ASM();
    }
    else if(result < 0) {
        log_error("%sFailed to initialize filesystem. It may need to be reformatted.\nReformat now? [y/n]:", LOG_PREFIX);
        HAL_Delay(10);
        uint8_t response[1] = {0};
        HAL_UART_AbortReceive(&huart3);
        HAL_UART_Receive(&huart3, response, 1, 10000);
        if(response[0] == 'y' || response[0] == 'Y') {
            log_warning("%sReformatting filesystem...", LOG_PREFIX);
            format_flashfs(&f_handle);
            if(init_flashfs(&f_handle) < 0) {
                log_error("%sFailed to initialize filesystem after reformatting. Cannot continue, halting execution.", LOG_PREFIX);
                HARDFAULT_HANDLING_ASM();
            }
        }
        else {
            log_warning("%sNot reformatting. Attempting to restart filesystem again...", LOG_PREFIX);
            if(init_flashfs(&f_handle) < 0) {
                log_error("%sFailed to initialize filesystem on second attempt. Cannot continue, halting execution.", LOG_PREFIX);
                HARDFAULT_HANDLING_ASM();
            }
        }
    }
    log_info("%sFilesystem initialized", LOG_PREFIX);

    uint8_t temp[sizeof(struct config_t)] = {0};
    console_config.version = 1;
    result = read_file(CFG_FILENAME, temp, sizeof(temp));
    if(result == -2) { // LFS_ERR_NO_ENT defined in lfs.h
        log_warning("%sNo entry when opening console configuration, attempting to create file now...", LOG_PREFIX);
        console_config.log_uart = uart_selector_UART3;
        console_config.bus_uart = uart_selector_UART2;
        console_config.logging_enabled = 1;
        result = save_file(CFG_FILENAME, (uint8_t*)&console_config, sizeof(console_config));
        if(result < 0) {
            log_error("%sCreation of configuration file failed with error: %d", LOG_PREFIX, result);
        }
        else {
            log_warning("%sSuccess!", LOG_PREFIX);
        }
    }
    else if(result < 0) {
        log_error("%sError opening console configuration: %d", LOG_PREFIX, result);
    }
    else {
        log_info("%sLoaded configuration file", LOG_PREFIX);
        // check version
        if(temp[0] == CONSOLE_CONFIG_VERSION) {
            memcpy(&console_config, temp, sizeof(console_config));
        }
        else {
            log_warning("%sConfiguration version mismatch!", LOG_PREFIX);
            // todo: implement an automatic migration?
        }
    }
}

void get_connected_devices(void) {
    /*
    com_packet_clear(special_packet);
    uint8_t axis = axis_pitch;
    com_packet_create_cmd(special_packet, COM_ADDR_CYCLIC, CMD_GET_POS, &axis, sizeof(axis));
    uart_write_packet(uart_coll, special_packet);

    com_packet_clear(special_packet);
    axis = axis_roll;
    com_packet_create_cmd(special_packet, COM_ADDR_CYCLIC, CMD_GET_POS, &axis, sizeof(axis));
    uart_write_packet(uart_coll, special_packet);

    com_packet_clear(special_packet);
    axis = axis_yaw;
    com_packet_create_cmd(special_packet, COM_ADDR_PEDAL, CMD_GET_POS, &axis, sizeof(axis));
    uart_write_packet(uart_coll, special_packet);

    com_packet_clear(special_packet);
    axis = axis_thrust;
    com_packet_create_cmd(special_packet, COM_ADDR_COLL, CMD_GET_POS, &axis, sizeof(axis));
    uart_write_packet(uart_coll, special_packet);
    */
}

void set_axis_values(axis_union_t* handle) {
    switch(handle->addr) {
        case COM_ADDR_CYCLIC:
            set_var_pitch_axis_value(handle->report.cyclic->pitch);
            set_var_roll_axis_value(handle->report.cyclic->roll);
            break;
        case COM_ADDR_COLL:
            set_var_thrust_axis_value(handle->report.collective->thrust);
            break;
        case COM_ADDR_PEDAL:
            set_var_yaw_axis_value(handle->report.pedal->yaw);
            break;
        default:
            return;
    }
}

void set_axis_calibrations(com_packet_t* packet) {
    uint8_t axis = packet->payload[COM_PACKET_AXIS_OFFSET];
    switch(axis) {
        case axis_pitch:
            set_calibration(&pitch.calibration, &packet->payload[COM_PACKET_DATA_OFFSET], sizeof(axis_calibration_factors_t));
            log_info("%sPitch calibration received: min %d, max %d, zero %d", LOG_PREFIX, pitch.calibration.physical_min, pitch.calibration.physical_max, pitch.calibration.zero);
            break;
        case axis_roll:
            set_calibration(&roll.calibration, &packet->payload[COM_PACKET_DATA_OFFSET], sizeof(axis_calibration_factors_t));
            log_info("%sRoll calibration received: min %d, max %d, zero %d", LOG_PREFIX, roll.calibration.physical_min, roll.calibration.physical_max, roll.calibration.zero);
            break;
        case axis_yaw:
            set_calibration(&yaw.calibration, &packet->payload[COM_PACKET_DATA_OFFSET], sizeof(axis_calibration_factors_t));
            log_info("%sYaw calibration received: min %d, max %d, zero %d", LOG_PREFIX, yaw.calibration.physical_min, yaw.calibration.physical_max, yaw.calibration.zero);
            break;
        case axis_thrust:
            set_calibration(&thrust.calibration, &packet->payload[COM_PACKET_DATA_OFFSET], sizeof(axis_calibration_factors_t));
            log_info("%sThrust calibration received: min %d, max %d, zero %d", LOG_PREFIX, thrust.calibration.physical_min, thrust.calibration.physical_max, thrust.calibration.zero);
            break;
    }
}

com_response_t command_cb(com_packet_t* command, com_packet_t* reply) {
    com_response_t response = COM_RESP_NACK;
    switch(com_packet_get_cmd(command)) {
        case CMD_GET_POS:
        case CMD_GET_CAL:
        case CMD_SET_CAL:
        case CMD_GET_DEVS:
        case CMD_GET_ALPHA:
        case CMD_SET_ALPHA:
        case CMD_STEP_ON:
        case CMD_STEP_OFF:
        case CMD_CDR_EN:
        case CMD_CDR_DS:
        case CMD_BAD_CMD:
            response = COM_RESP_NACK;
            break;
    }
    return response;
}

static com_addr_t get_axis_addr(uint8_t axis) {
    switch(axis) {
        case axis_pitch:
        case axis_roll:
            return COM_ADDR_CYCLIC;
        case axis_yaw:
            return COM_ADDR_PEDAL;
        case axis_thrust:
            return COM_ADDR_COLL;
        default:
            return COM_ADDR_NONE;
    }
}

static void request_calibration(axis_union_t* axis) {

    if(axis->addr != COM_ADDR_CYCLIC) {
        set_axis_connection(axis->handle->axis, true);
        com_port_send_cmd(&coll_port, axis->addr, CMD_GET_CAL, &axis->handle->axis, sizeof(axis->handle->axis));
    }
    else {
        uint8_t temp = pitch.axis;
        com_port_send_cmd(&coll_port, axis->addr, CMD_GET_CAL, &temp, sizeof(temp));
        temp = roll.axis;
        com_port_send_cmd(&coll_port, axis->addr, CMD_GET_CAL, &temp, sizeof(temp));
    }
}

void upload_calibration_factors(axis_handle_t* handle) {
    com_addr_t dest = get_axis_addr(handle->axis);
    if(dest == COM_ADDR_NONE) {
        return;
    }
    uint8_t data[sizeof(axis_calibration_factors_t) + sizeof(uint8_t)];
    data[COM_PACKET_AXIS_OFFSET] = handle->axis;
    memcpy(&data[COM_PACKET_DATA_OFFSET], &handle->calibration, sizeof(axis_calibration_factors_t));
    com_port_send_cmd(&coll_port, dest, CMD_SET_CAL, data, sizeof(data));
}

static void poll_calibration(void) {
    static uint32_t last_request = 0;
    if(!calibration_is_active() || coll_port.cmd.is_pending || HAL_GetTick() - last_request < 50) {
        return;
    }
    uint8_t axis = get_var_selected_axis();
    com_addr_t dest = get_axis_addr(axis);
    if(dest == COM_ADDR_NONE) {
        return;
    }
    last_request = HAL_GetTick();
    com_port_send_cmd(&coll_port, dest, CMD_GET_POS, &axis, sizeof(axis));
}

void data_cb(com_packet_t* packet) {

    axis_union_t* axis = NULL;
    packet_type_t type = packet->packet_type;
    // find handle by addr if normal
    if(type == COM_PACKET_NORMAL) {
        switch(packet->src_addr) {
            case COM_ADDR_CYCLIC:
                axis = &pitch_axis;
                break;
            case COM_ADDR_COLL:
                axis = &thrust_axis;
                break;
            case COM_ADDR_PEDAL:
                axis = &yaw_axis;
                break;
            default:
                return;
        }
    }
    // take care of ack/nack/timeout since theres no axis
    else if(type == COM_PACKET_ACK || type == COM_PACKET_NACK || type == COM_PACKET_TIMEOUT) {
        if(com_packet_get_cmd(&coll_port.cmd.packet) == CMD_SET_CAL) {
            uint8_t axis = coll_port.cmd.packet.payload[COM_PACKET_CMD_AXIS_OFFSET];
            bool saved = (packet->packet_type == COM_PACKET_ACK);
            log_info("%sCalibration %s", LOG_PREFIX, saved ? "saved successfully" : "save failed");
            com_port_send_cmd(&coll_port, get_axis_addr(axis), CMD_GET_CAL, &axis, sizeof(axis));
        }
        return;
    }
    // otherwise find handle by axis
    else {
        switch(packet->payload[COM_PACKET_AXIS_OFFSET]) {
            case axis_pitch:
                axis = &pitch_axis;
                break;
            case axis_roll:
                axis = &roll_axis;
                break;
            case axis_thrust:
                axis = &thrust_axis;
                break;
            case axis_yaw:
                axis = &yaw_axis;
                break;
            default:
                return;
        }
    }
    switch(type) {
        case COM_PACKET_NORMAL:
            if(false == axis->handle->is_connected) {
                set_axis_connection(axis->handle->axis, true);
                request_calibration(axis);
            }
            memcpy(axis->report.raw, packet->payload, packet->payload_length - packet->padding);
            set_axis_values(axis);
            break;
        case COM_PACKET_POS:
            if(false == axis->handle->is_connected) {
                set_axis_connection(axis->handle->axis, true);
                request_calibration(axis);
            }
            if(packet->payload_length - packet->padding >= COM_PACKET_DATA_OFFSET + sizeof(axis->axis_raw)) {
                memcpy(&axis->axis_raw, &packet->payload[COM_PACKET_DATA_OFFSET], sizeof(axis->axis_raw));
                calibration_raw_received(axis->handle->axis, axis->axis_raw);
            }
            else {
                log_warning("%sPayload too small for POS from addr: 0x%02X, skipped", LOG_PREFIX, packet->src_addr);
            }
            break;
        case COM_PACKET_CAL_FACTOR:
            set_axis_calibrations(packet);
            break;
        case COM_PACKET_DEVICES:
            break;
        default:
            break;
    }
}

/*
    if (uart_update(port->uart) == UART_RX_FAIL) {
        return;
    }
    if(port->uart->unread_bytes > 0)	{
        uint8_t temp[RX_BUFFER_SIZE] = {0};
        uint32_t bytes_read =  fifo_peek_continuous(&port->uart->rx_fifo, temp, port->uart->unread_bytes, sizeof(temp));
        com_packet_result_t result = com_packet_parse(port->cpacket,temp,bytes_read);
        if(result.type == COM_PACKET_FALSE)	{
            return;
        }
        com_addr_t recv_addr = port->cpacket->src_addr;

        if(port->cpacket->dest_addr == dev_com_addr)    {
            switch(result.type)  {
              case COM_PACKET_NORMAL:
                fifo_push_read_index(&port->uart->rx_fifo, result.bytes_consumed);
                set_axis_value(port->cpacket);
                send_ack(recv_addr,port->uart);
                break;
            case COM_PACKET_POS:
                fifo_push_read_index(&port->uart->rx_fifo, result.bytes_consumed);
                set_axis_value(port->cpacket);
                send_ack(recv_addr,port->uart);
                break;
            case COM_PACKET_CAL_FACTOR:
                fifo_push_read_index(&port->uart->rx_fifo, result.bytes_consumed);
                set_axis_calibrations(port->cpacket);
                break;
          case COM_PACKET_CMD:
              fifo_push_read_index(&port->uart->rx_fifo, result.bytes_consumed);
              send_ack(recv_addr,port->uart);
              break;
          case COM_PACKET_ACK:
              fifo_push_read_index(&port->uart->rx_fifo, result.bytes_consumed);
              com_packet_clear(port->cpacket);
              break;
          case COM_PACKET_NACK:
              fifo_push_read_index(&port->uart->rx_fifo, result.bytes_consumed);
              uart_write_packet(port->uart, port->lpacket);
              break;
          default:
              fifo_push_read_index(&port->uart->rx_fifo, result.bytes_consumed);
              break;
                }
        }
        else if (port->cpacket->dest_addr == COM_ADDR_PEDAL)   {
            fifo_push_read_index(&port->uart->rx_fifo, result.bytes_consumed);
            uart_write_packet(uart_coll, port->cpacket);
        }
        else if (port->cpacket->dest_addr == COM_ADDR_COLL)    {
            fifo_push_read_index(&port->uart->rx_fifo, result.bytes_consumed);
            uart_write_packet(uart_coll, port->cpacket);
        }
        else if (port->cpacket->dest_addr == COM_ADDR_CYCLIC)    {
            fifo_push_read_index(&port->uart->rx_fifo, result.bytes_consumed);
            uart_write_packet(uart_coll, port->cpacket);
        }
        memcpy(port->lpacket, port->cpacket, sizeof(com_packet_t));
    }
}
*/

PUTCHAR_PROTOTYPE {
    /* Place your implementation of fputc here */
    /* e.g. write a character to the USART1 and Loop until the end of transmission */
    HAL_UART_Transmit(&huart3, (uint8_t*)&ch, 1, 0xFFFF);
    // CDC_Transmit_FS((uint8_t*)&ch, 1);

    return ch;
}

int _write(int fd, char* ptr, int len) {

    if(uart_log != NULL) {
        uart_write(uart_log, (uint8_t*)ptr, len);
    }
    else {
        HAL_UART_Transmit(&huart3, (uint8_t*)ptr, len, HAL_MAX_DELAY);
    }
    return len;
}

#ifdef USE_HAL_ERRORHANDLER
/* USER CODE END 4 */

/**
 * @brief  This function is executed in case of error occurrence.
 * @retval None
 */
void Error_Handler(void) {
    /* USER CODE BEGIN Error_Handler_Debug */
    /* User can add his own implementation to report the HAL error return state */
    __disable_irq();
    while(1) {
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
void assert_failed(uint8_t* file, uint32_t line) {
    /* USER CODE BEGIN 6 */
    /* User can add his own implementation to report the file name and line number,
        printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
    /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
