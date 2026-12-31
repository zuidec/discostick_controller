/*
 * display.c
 *
 *  Created on: Nov 25, 2025
 *      Author: zuidec
 */

#include <stdio.h>
#include "main.h"
#include "lvgl/lvgl.h"
#include "display.h"
#include "lvgl/src/drivers/display/st7796/lv_st7796.h"
#include "ts.h"
#include "logger.h"

#define MY_DISP_HOR_RES      (320)
#define MY_DISP_VER_RES      (480)
#define BUS_SPI_POLL_TIMEOUT (0x20U)
#define FB_SIZE              (MY_DISP_HOR_RES * MY_DISP_VER_RES * 2 / 10)
#define TS_INSTANCE_ID       (0)

typedef struct {
    uint8_t caset;
    uint8_t raset;
    uint8_t ramwr;
    uint8_t ipxfmt;
} disp_cmds_t;

static disp_cmds_t disp_cmds = {
    .caset = 0x2A,
    .raset = 0x2B,
    .ramwr = 0x2C,
    .ipxfmt = 0x3A,
};
/*
 * Variables
 */
extern SPI_HandleTypeDef hspi2;
static lv_display_t* lcd_disp;
static volatile struct {
    bool busy;
    uint32_t dma_start_fail_count;
    uint32_t error_count;
    uint32_t last_error_code;
} lcd_spi = {0};
__attribute__((section(".ram_d2"))) static volatile uint8_t buf1[FB_SIZE] __attribute__((aligned(16)));
__attribute__((section(".ram_d3"))) static volatile uint8_t buf2[FB_SIZE] __attribute__((aligned(16)));

static lv_indev_t* lcd_touch;
extern I2C_HandleTypeDef hi2c1;
static volatile bool touch_event;
;

/*
 * Static functions
 */
static int32_t disp_io_init(void);
static void disp_send_cmd_byte(const uint8_t* cmd);
static void disp_send_cmd(lv_display_t* disp, const uint8_t* cmd,
                          size_t cmd_size, const uint8_t* param,
                          size_t param_size);
static void disp_send_color(lv_display_t* disp, const uint8_t* cmd,
                            size_t cmd_size, uint8_t* param, size_t param_size);
static void disp_set_rs_cmd(void);
static void disp_set_rs_data(void);
static void disp_cs_enable(void);
static void disp_cs_disable(void);

static void disp_cs_enable(void) {
    HAL_GPIO_WritePin(LCD_CS_GPIO_Port, LCD_CS_Pin, GPIO_PIN_RESET);
}

static void disp_cs_disable(void) {
    HAL_GPIO_WritePin(LCD_CS_GPIO_Port, LCD_CS_Pin, GPIO_PIN_SET);
}

static void disp_spi_config(uint32_t data_size, uint32_t prescaler) {
    hspi2.Init.DataSize = data_size;
    hspi2.Init.BaudRatePrescaler = prescaler;
    MODIFY_REG(hspi2.Instance->CFG1, SPI_CFG1_DSIZE | SPI_CFG1_MBR, data_size | prescaler);
}

void disp_test(void) {
    // lv_obj_t *label = lv_label_create(lv_screen_active());
    // lv_label_set_text(label, "Hello LVGL!");
    lv_obj_t* bg_screen = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(bg_screen, lv_palette_main(LV_PALETTE_ORANGE),
                              LV_STATE_DEFAULT);
    /* 2. Load this new screen */
    lv_scr_load(bg_screen);

    /* 3. Set the background color of the new screen */
}

void disp_test_update(void) {
    static uint32_t color = 0;
    lv_obj_t* scr = lv_scr_act();

    /* 2. Create and set a style for the screen */
    if(color % 2 == 0) {
        lv_obj_set_style_bg_color(scr, lv_palette_main(LV_PALETTE_GREEN),
                                  LV_STATE_DEFAULT);
    }
    else {
        lv_obj_set_style_bg_color(scr, lv_palette_main(LV_PALETTE_BLUE),
                                  LV_STATE_DEFAULT);
    }
    color++;
}

void disp_init(void) {
    lv_tick_set_cb(HAL_GetTick);
    if(disp_io_init() != HAL_OK) {
        return;
    }
    /* Create the LVGL display object and the ST7789 LCD display driver */
    lcd_disp = lv_st7796_create(MY_DISP_HOR_RES, MY_DISP_VER_RES,
                                LV_LCD_FLAG_NONE, disp_send_cmd,
                                disp_send_color);
    lv_display_set_rotation(lcd_disp, LV_DISPLAY_ROTATION_270); /* set landscape orientation */

    uint8_t data[1] = {0x5}; // Sets 16 bit RGB mode
    disp_send_cmd(lcd_disp, &disp_cmds.ipxfmt, 1, data, 1);

    uint8_t data2[2] = {0x36, 0x60 | 0x08}; // set the correct roation/mirroring in MADCTL
    disp_send_cmd(lcd_disp, &data2[0], 1, &data2[1], 1);

    uint32_t buf_size = FB_SIZE;
    lv_display_set_buffers(lcd_disp, (void*)buf1, (void*)buf2, buf_size,
                           LV_DISPLAY_RENDER_MODE_PARTIAL);

    lv_display_set_flush_cb(lcd_disp, disp_flush);

    lcd_touch = lv_indev_create();
    touch_event = false;
    lv_indev_set_type(lcd_touch, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(lcd_touch, touch_read);
}

static int32_t disp_io_init(void) {
    /* reset LCD */
    disp_set_rs_data();
    // disp_cs_disable();
    HAL_GPIO_WritePin(LCD_RST_GPIO_Port, LCD_RST_Pin, GPIO_PIN_RESET);
    HAL_Delay(100);
    HAL_GPIO_WritePin(LCD_RST_GPIO_Port, LCD_RST_Pin, GPIO_PIN_SET);
    HAL_Delay(100);
    HAL_GPIO_WritePin(CTP_RST_GPIO_Port, CTP_RST_Pin, GPIO_PIN_RESET);
    HAL_Delay(100);
    HAL_GPIO_WritePin(CTP_RST_GPIO_Port, CTP_RST_Pin, GPIO_PIN_SET);
    HAL_Delay(500);

    TS_Init_t ts_params = {.Width = MY_DISP_HOR_RES,
                           .Height = MY_DISP_VER_RES,
                           .Orientation = TS_SWAP_NONE,
                           .Accuracy = 0};

    int32_t tserror = TS_Init(TS_INSTANCE_ID, &ts_params);
    if(TS_ERROR_NONE != tserror) {
        return HAL_ERROR;
    }
    TS_EnableIT(TS_INSTANCE_ID);
    return HAL_OK;
}

static void disp_set_rs_cmd(void) {
    HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_RESET);
}

static void disp_set_rs_data(void) {
    HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_SET);
}

/* Send short command to the LCD. This function shall wait until the transaction finishes. */
static void disp_send_cmd(lv_display_t* disp, const uint8_t* cmd,
                          size_t cmd_size, const uint8_t* param,
                          size_t param_size) {
    LV_UNUSED(disp);
    while(lcd_spi.busy) {
        ;
        ;
    }
    /* Set the SPI in 8-bit mode */
    // hspi2.Init.DataSize = SPI_DATASIZE_8BIT;
    // HAL_SPI_Init(&hspi2);
    disp_spi_config(SPI_DATASIZE_8BIT, SPI_BAUDRATEPRESCALER_2);
    // disp_cs_enable();
    disp_set_rs_cmd();
    if(HAL_SPI_Transmit(&hspi2, cmd, cmd_size, BUS_SPI_POLL_TIMEOUT) == HAL_OK) {
        disp_set_rs_data();

        if(param_size >= 1) {
            HAL_SPI_Transmit(&hspi2, (uint8_t*)param, (uint16_t)param_size,
                             BUS_SPI_POLL_TIMEOUT);
        }
    }
    // disp_cs_disable();
}

static void disp_send_cmd_byte(const uint8_t* cmd) {
    while(lcd_spi.busy) {
        ;
        ;
    }
    /* Set the SPI in 8-bit mode */
    // hspi2.Init.DataSize = SPI_DATASIZE_8BIT;
    // hspi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_8;
    // HAL_SPI_Init(&hspi2);
    disp_spi_config(SPI_DATASIZE_8BIT, SPI_BAUDRATEPRESCALER_2);
    // disp_cs_enable();
    disp_set_rs_cmd();
    HAL_SPI_Transmit(&hspi2, cmd, sizeof(uint8_t), BUS_SPI_POLL_TIMEOUT);
    disp_set_rs_data();
    // disp_cs_disable();
}

/* Send large array of pixel data to the LCD. If necessary, this function has to do the byte-swapping. This function can do the transfer in the background. */
static void disp_send_color(lv_display_t* disp, const uint8_t* cmd,
                            size_t cmd_size, uint8_t* param, size_t param_size) {
    LV_UNUSED(disp);
    while(lcd_spi.busy) {
        ;
        ; /* wait until previous transfer is finished */
    }

    // hspi2.Init.DataSize = SPI_DATASIZE_8BIT;
    // HAL_SPI_Init(&hspi2);
    disp_spi_config(SPI_DATASIZE_8BIT, SPI_BAUDRATEPRESCALER_2);
    // disp_cs_enable();
    disp_set_rs_cmd();
    if(HAL_SPI_Transmit(&hspi2, cmd, cmd_size, BUS_SPI_POLL_TIMEOUT) == HAL_OK) {
        disp_set_rs_data();
        /* Set the SPI in 16-bit mode to match endianness */
        // hspi2.Init.DataSize = SPI_DATASIZE_16BIT;
        // HAL_SPI_Init(&hspi2);
        disp_spi_config(SPI_DATASIZE_16BIT, SPI_BAUDRATEPRESCALER_2);
        lcd_spi.busy = 1;
        // SCB_CleanInvalidateDCache();
        uint32_t tx_size = param_size / 2;
        if(tx_size > UINT16_MAX) {
            tx_size = UINT16_MAX;
        }
        HAL_StatusTypeDef res = HAL_SPI_Transmit_DMA(&hspi2, param,
                                                     (uint16_t)tx_size);
        if(HAL_OK != res) {
            lcd_spi.dma_start_fail_count++;
            lcd_spi.busy = 0;
            lv_display_flush_ready(lcd_disp);
        }
        /* NOTE: CS will be reset in the transfer ready callback */
    }
}

#ifdef GO_TIME
void disp_flush(lv_display_t* display, const lv_area_t* area, uint8_t* px_map) {
    uint8_t data[4];

    /*Column addresses*/
    uint16_t w = area->x2 - area->x1 + 1;
    uint16_t h = area->y2 - area->y1 + 1;

    data[0] = (area->x1 >> 8) & 0xFF;
    data[1] = area->x1 & 0xFF;
    data[2] = (area->x2 >> 8) & 0xFF;
    data[3] = area->x2 & 0xFF;

    disp_send_cmd(display, &disp_cmds.caset, sizeof(disp_cmds.caset), data,
                  sizeof(data));

    /*Page addresses*/
    data[0] = (area->y1 >> 8) & 0xFF;
    data[1] = area->y1 & 0xFF;
    data[2] = (area->y2 >> 8) & 0xFF;
    data[3] = area->y2 & 0xFF;
    disp_send_cmd(display, &disp_cmds.raset, sizeof(disp_cmds.raset), data,
                  sizeof(data));

    uint16_t size = h * w * 2;
    disp_send_color(display, &disp_cmds.ramwr, sizeof(disp_cmds.ramwr),
                    (void*)px_map, size);
    /* IMPORTANT!!!
     * Inform LVGL that flushing is complete so buffer can be modified again. */
}
#else
void disp_flush(lv_display_t* display, const lv_area_t* area, uint8_t* px_map) {

    while(lcd_spi.busy) {
        ;
        ;
    }

    lcd_spi.busy = 1;
    uint16_t w = area->x2 - area->x1 + 1;
    uint16_t h = area->y2 - area->y1 + 1;
    uint16_t size = h * w;
    uint8_t data[8];
    /*Column addresses*/
    data[0] = (area->x1 >> 8) & 0xFF;
    data[1] = area->x1 & 0xFF;
    data[2] = (area->x2 >> 8) & 0xFF;
    data[3] = area->x2 & 0xFF;
    /*Page addresses*/
    data[4] = (area->y1 >> 8) & 0xFF;
    data[5] = area->y1 & 0xFF;
    data[6] = (area->y2 >> 8) & 0xFF;
    data[7] = area->y2 & 0xFF;
    /* Set the SPI in 8-bit mode */
    // hspi2.Init.DataSize = SPI_DATASIZE_8BIT;
    // hspi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_8;
    // HAL_SPI_Init(&hspi2);
    disp_spi_config(SPI_DATASIZE_8BIT, SPI_BAUDRATEPRESCALER_2);
    // disp_cs_enable();
    disp_set_rs_cmd();
    if(HAL_SPI_Transmit(&hspi2, &disp_cmds.caset, sizeof(disp_cmds.caset), BUS_SPI_POLL_TIMEOUT) == HAL_OK) {
        disp_set_rs_data();
        HAL_SPI_Transmit(&hspi2, &data[0], sizeof(data) / 2, BUS_SPI_POLL_TIMEOUT);
    }
    else {
        log_warning("Error in SPI transmit in %s at line: %d", __FILE__, __LINE__);
    }
    //	disp_cs_disable();

    // disp_cs_enable();
    disp_set_rs_cmd();
    if(HAL_SPI_Transmit(&hspi2, &disp_cmds.raset, sizeof(disp_cmds.raset), BUS_SPI_POLL_TIMEOUT) == HAL_OK) {
        disp_set_rs_data();
        HAL_SPI_Transmit(&hspi2, &data[4], sizeof(data) / 2, BUS_SPI_POLL_TIMEOUT);
    }
    else {
        log_warning("Error in SPI transmit in %s at line: %d", __FILE__, __LINE__);
    }
    //	disp_cs_disable();

    //	disp_cs_enable();
    disp_set_rs_cmd();
    if(HAL_SPI_Transmit(&hspi2, &disp_cmds.ramwr, sizeof(disp_cmds.ramwr), BUS_SPI_POLL_TIMEOUT) == HAL_OK) {
        disp_set_rs_data();
        // SCB_CleanInvalidateDCache();

        // hspi2.Init.DataSize = SPI_DATASIZE_16BIT;
        // hspi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_4;
        // HAL_SPI_Init(&hspi2);
        disp_spi_config(SPI_DATASIZE_16BIT, SPI_BAUDRATEPRESCALER_2);
        HAL_StatusTypeDef res = HAL_SPI_Transmit_DMA(&hspi2, (uint8_t*)px_map, size);
        if(HAL_OK != res) {
            lcd_spi.dma_start_fail_count++;
            lcd_spi.busy = 0;
            lv_display_flush_ready(display);
        }
    }
    else {
        log_warning("Error in SPI transmit in %s at line: %d", __FILE__, __LINE__);
        lcd_spi.busy = 0;
        lv_display_flush_ready(display);
    }
    /* IMPORTANT!!!
     * Inform LVGL that flushing is complete so buffer can be modified again. */
}
#endif

void touch_read(lv_indev_t* dev, lv_indev_data_t* data) {
    int32_t ret;
    TS_State_t state;
    ret = TS_GetState(TS_INSTANCE_ID, &state);
    if(ret == TS_ERROR_NONE) {
        if(state.TouchDetected != 0) {
            data->state = LV_INDEV_STATE_PRESSED;
            data->point.x = state.TouchX;
            data->point.y = state.TouchY;
        }
        else {
            data->state = LV_INDEV_STATE_RELEASED;
            data->point.x = state.TouchX;
            data->point.y = state.TouchY;
        }
    }
}

void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef* hspi) {
    if(hspi == &hspi2) {
        lcd_spi.busy = 0;
        // disp_cs_disable();
        lv_display_flush_ready(lcd_disp);
    }
}

void HAL_SPI_ErrorCallback(SPI_HandleTypeDef* hspi) {
    if(hspi == &hspi2) {
        lcd_spi.error_count++;
        lcd_spi.last_error_code = hspi->ErrorCode;
        lcd_spi.busy = 0;
        lv_display_flush_ready(lcd_disp);
    }
}

disp_spi_error_stats_t disp_get_spi_error_stats(void) {
    disp_spi_error_stats_t stats;
    stats.dma_start_fail_count = lcd_spi.dma_start_fail_count;
    stats.error_count = lcd_spi.error_count;
    stats.last_error_code = lcd_spi.last_error_code;
    return stats;
}

// void dma2d_tx_cplt(DMA2D_HandleTypeDef *dma2d) {

// lv_draw_dma2d_transfer_complete_interrupt_handler();

//}
