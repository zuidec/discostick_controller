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

extern volatile uint32_t flush_start_time;
extern volatile uint32_t flush_time;

void disp_init(void);
void disp_test(void);
void disp_test_update(void);
void disp_flush(lv_display_t*, const lv_area_t*, uint8_t*);
void touch_read(lv_indev_t*, lv_indev_data_t*);
//void dma2d_tx_cplt(DMA2D_HandleTypeDef* dma2d);

#endif /* INC_DISPLAY_H_ */
