/*
 * display.h
 *
 *  Created on: Nov 25, 2025
 *      Author: zuidec
 */

#ifndef INC_DISPLAY_H_
#define INC_DISPLAY_H_

#include "lvgl/lvgl.h"
#include "main.h"

void disp_init(void);
void disp_test(void);
void disp_test_update(void);
void disp_flush(lv_display_t*, const lv_area_t*, uint8_t*);
void touch_read(lv_indev_t*, lv_indev_data_t*);
//void dma2d_tx_cplt(DMA2D_HandleTypeDef* dma2d);

typedef struct {
	uint32_t dma_start_fail_count; /* HAL_SPI_Transmit_DMA() failed to start */
	uint32_t error_count;          /* HAL_SPI_ErrorCallback fired mid-transfer */
	uint32_t last_error_code;      /* hspi2.ErrorCode from the most recent error */
} disp_spi_error_stats_t;

disp_spi_error_stats_t disp_get_spi_error_stats(void);

#endif /* INC_DISPLAY_H_ */
