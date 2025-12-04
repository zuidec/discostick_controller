/*
 * ts.h
 *
 *  Created on: Dec 1, 2025
 *      Author: zuidec
 */

#ifndef INC_TS_H_
#define INC_TS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

typedef struct {
	int32_t (*Init)(void*);
	int32_t (*DeInit)(void*);
	int32_t (*GestureConfig)(void*, void*);
	int32_t (*ReadID)(void*, uint32_t*);
	int32_t (*GetState)(void*, void*);
	int32_t (*GetMultiTouchState)(void*, void*);
	int32_t (*GetGesture)(void*, void*);
	int32_t (*GetCapabilities)(void*, void*);
	int32_t (*EnableIT)(void*);
	int32_t (*DisableIT)(void*);
	int32_t (*ClearIT)(void*);
	int32_t (*ITStatus)(void*);
} TS_Drv_t;

/* TS defines */
#define USE_TS_GESTURE                      1U
#define USE_TS_MULTI_TOUCH                  1U
#define TS_TOUCH_NBR                        2U
#define TS_TIMEOUT                  50U
// Can get rid of this??
#define TS_IT_PRIORITY                  15U

#define TS_INSTANCES_NBR            1

#define TS_MAX_WIDTH                320U     /* Touchscreen pad max width   */
#define TS_MAX_HEIGHT               480U     /* Touchscreen pad max height  */

#define TS_SWAP_NONE                0x01U
#define TS_SWAP_X                   0x02U
#define TS_SWAP_Y                   0x04U
#define TS_SWAP_XY                  0x08U

//#define TS_I2C_ADDRESS_BACK         0x28U

#define TS_I2C_ADDRESS					0x70

#define TS_INT_PIN                   GPIO_PIN_5
#define TS_INT_GPIO_PORT             GPIOB

#define TS_INT_EXTI_IRQn             EXTI2_IRQn
#define TS_EXTI_LINE                 EXTI_LINE_5

typedef struct {
	uint32_t Width; /* Screen Width */
	uint32_t Height; /* Screen Height */
	uint32_t Orientation; /* Touch Screen orientation from the upper left position  */
	uint32_t Accuracy; /* Expressed in pixel and means the x or y difference vs old
	 position to consider the new values valid */
} TS_Init_t;

typedef struct {
	uint32_t Width;
	uint32_t Height;
	uint32_t Orientation;
	uint32_t Accuracy;
	uint32_t MaxX;
	uint32_t MaxY;
	uint32_t PreviousX[TS_TOUCH_NBR];
	uint32_t PreviousY[TS_TOUCH_NBR];
} TS_Ctx_t;

typedef struct {
	uint8_t MultiTouch;
	uint8_t Gesture;
	uint8_t MaxTouch;
	uint32_t MaxXl;
	uint32_t MaxYl;
} TS_Capabilities_t;

typedef struct {
	uint32_t TouchDetected;
	uint32_t TouchX;
	uint32_t TouchY;
} TS_State_t;

typedef struct {
	uint32_t TouchDetected;
	uint32_t TouchX[TS_TOUCH_NBR];
	uint32_t TouchY[TS_TOUCH_NBR];
	uint32_t TouchWeight[TS_TOUCH_NBR];
	uint32_t TouchEvent[TS_TOUCH_NBR];
	uint32_t TouchArea[TS_TOUCH_NBR];
} TS_MultiTouch_State_t;

#if (USE_TS_GESTURE > 0)

#define GESTURE_ID_NO_GESTURE   0x00U /*!< Gesture not defined / recognized */
#define GESTURE_ID_MOVE_UP      0x01U /*!< Gesture Move Up */
#define GESTURE_ID_MOVE_RIGHT   0x02U /*!< Gesture Move Right */
#define GESTURE_ID_MOVE_DOWN    0x03U /*!< Gesture Move Down */
#define GESTURE_ID_MOVE_LEFT    0x04U /*!< Gesture Move Left */
#define GESTURE_ID_ZOOM_IN      0x05U /*!< Gesture Zoom In */
#define GESTURE_ID_ZOOM_OUT     0x06U /*!< Gesture Zoom Out */
#define GESTURE_ID_NB_MAX       0x07U /*!< max number of gesture id */

typedef struct {
	uint32_t Radian;
	uint32_t OffsetLeftRight;
	uint32_t OffsetUpDown;
	uint32_t DistanceLeftRight;
	uint32_t DistanceUpDown;
	uint32_t DistanceZoom;
} TS_Gesture_Config_t;

#endif /* (USE_TS_GESTURE > 0) */

typedef enum {
	TOUCH_EVENT_NO_EVT = 0x00, /*!< Touch Event : undetermined */
	TOUCH_EVENT_PRESS_DOWN = 0x01, /*!< Touch Event Press Down */
	TOUCH_EVENT_LIFT_UP = 0x02, /*!< Touch Event Lift Up */
	TOUCH_EVENT_CONTACT = 0x03, /*!< Touch Event Contact */
	TOUCH_EVENT_NB_MAX = 0x04 /*!< max number of touch events kind */
} TS_TouchEventTypeDef;

extern void *Ts_CompObj[];
extern EXTI_HandleTypeDef hts_exti[];
extern TS_Ctx_t Ts_Ctx[];

int32_t TS_Init(uint32_t Instance, TS_Init_t *TS_Init);
int32_t TS_DeInit(uint32_t Instance);
int32_t TS_EnableIT(uint32_t Instance);
int32_t TS_DisableIT(uint32_t Instance);
int32_t TS_GetState(uint32_t Instance, TS_State_t *TS_State);
#if (USE_TS_MULTI_TOUCH == 1)
int32_t TS_Get_MultiTouchState(uint32_t Instance,
                               TS_MultiTouch_State_t *TS_State);
#endif /* USE_TS_MULTI_TOUCH == 1 */
#if (USE_TS_GESTURE == 1)
int32_t TS_GestureConfig(uint32_t Instance, TS_Gesture_Config_t *GestureConfig);
int32_t TS_GetGestureId(uint32_t Instance, uint32_t *GestureId);
#endif /* (USE_TS_GESTURE == 1) */
int32_t TS_Set_Orientation(uint32_t Instance, uint32_t Orientation);
int32_t TS_Get_Orientation(uint32_t Instance, uint32_t *Orientation);
int32_t TS_GetCapabilities(uint32_t Instance, TS_Capabilities_t *Capabilities);
void TS_Callback(uint32_t Instance);
void TS_IRQHandler(uint32_t Instance);
int32_t FT6336_Probe(uint32_t Instance);

int32_t TS_IO_Init(void) ;
int32_t TS_IO_DeInit(void) ;
int32_t TS_IsReady(uint16_t DevAddr, uint32_t Trials);
int32_t TS_WriteReg(uint16_t DevAddr, uint16_t Reg, uint8_t *pData,
                    uint16_t Length) ;
int32_t TS_ReadReg(uint16_t DevAddr, uint16_t Reg, uint8_t *pData,
                   uint16_t Length) ;
int32_t TS_WriteReg16(uint16_t DevAddr, uint16_t Reg, uint8_t *pData,
                      uint16_t Length) ;
int32_t TS_ReadReg16(uint16_t DevAddr, uint16_t Reg, uint8_t *pData,
                     uint16_t Length) ;


/* Common Error codes */
#define TS_ERROR_NONE                    0
#define TS_ERROR_NO_INIT                -1
#define TS_ERROR_WRONG_PARAM            -2
#define TS_ERROR_BUSY                   -3
#define TS_ERROR_PERIPH_FAILURE         -4
#define TS_ERROR_COMPONENT_FAILURE      -5
#define TS_ERROR_UNKNOWN_FAILURE        -6
#define TS_ERROR_UNKNOWN_COMPONENT      -7
#define TS_ERROR_BUS_FAILURE            -8
#define TS_ERROR_CLOCK_FAILURE          -9
#define TS_ERROR_MSP_FAILURE            -10
#define TS_ERROR_FEATURE_NOT_SUPPORTED  -11

#define TS_ERROR_TS_TOUCH_NOT_DETECTED   -30

#define TS_ERROR_BUS_TRANSACTION_FAILURE    -100
#define TS_ERROR_BUS_ARBITRATION_LOSS       -101
#define TS_ERROR_BUS_ACKNOWLEDGE_FAILURE    -102
#define TS_ERROR_BUS_PROTOCOL_FAILURE       -103
#define TS_ERROR_BUS_MODE_FAULT             -104
#define TS_ERROR_BUS_FRAME_ERROR            -105
#define TS_ERROR_BUS_CRC_ERROR              -106
#define TS_ERROR_BUS_DMA_FAILURE            -107

#ifdef __cplusplus
}
#endif

#endif /* INC_TS_H_ */
