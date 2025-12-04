/**
 ******************************************************************************
 * @file    ft6336.h
 * @author  MCD Application Team
 * @brief   This file contains all the functions prototypes for the
 *          ft6336.c IO expander driver.
 ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2015 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
 *
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef FT6336_H
#define FT6336_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "ft6336_reg.h"
#include <stddef.h>
#include "ft6336_conf.h"
  
/* Macros --------------------------------------------------------------------*/

/** @addtogroup BSP
 * @{
 */

/** @addtogroup Component
 * @{
 */

/** @addtogroup FT6336
 * @{
 */

/** @defgroup FT6336_Exported_Constants FT6336 Exported Constants
 * @{
 */
#define FT6336_OK                      (0)
#define FT6336_ERROR                   (-1)

/* Max detectable simultaneous touches */
#define FT6336_MAX_NB_TOUCH             5U
  
/* Touch FT6336 IDs */
#define FT6336_ID                        0x11U // Might have to try 0x11 if not working

/* Possible values of FT6336_DEV_MODE_REG */
#define FT6336_DEV_MODE_WORKING          0x00U
#define FT6336_DEV_MODE_FACTORY          0x04U
     
/* Possible values of FT6336_GEST_ID_REG */
#define FT6336_GEST_ID_NO_GESTURE        0x00U
#define FT6336_GEST_ID_MOVE_UP           0x10U
#define FT6336_GEST_ID_MOVE_RIGHT        0x14U
#define FT6336_GEST_ID_MOVE_DOWN         0x18U
#define FT6336_GEST_ID_MOVE_LEFT         0x1CU
#define FT6336_GEST_ID_ZOOM_IN           0x48U
#define FT6336_GEST_ID_ZOOM_OUT          0x49U
     
/* Values Pn_XH and Pn_YH related */
#define FT6336_TOUCH_EVT_FLAG_PRESS_DOWN 0x00U
#define FT6336_TOUCH_EVT_FLAG_LIFT_UP    0x01U
#define FT6336_TOUCH_EVT_FLAG_CONTACT    0x02U
#define FT6336_TOUCH_EVT_FLAG_NO_EVENT   0x03U

/* Possible values of FT6336_GMODE_REG */
#define FT6336_G_MODE_INTERRUPT_POLLING  0x00U
#define FT6336_G_MODE_INTERRUPT_TRIGGER  0x01U

/**
 * @}
 */

/* Exported types ------------------------------------------------------------*/

/** @defgroup FT6336_Exported_Types FT6336 Exported Types
 * @{
 */
typedef struct
{ 
  uint32_t  Radian;
  uint32_t  OffsetLeftRight;
  uint32_t  OffsetUpDown;
  uint32_t  DistanceLeftRight;
  uint32_t  DistanceUpDown;
  uint32_t  DistanceZoom;  
}FT6336_Gesture_Init_t;

typedef int32_t (*FT6336_Init_Func)    (void);
typedef int32_t (*FT6336_DeInit_Func)  (void);
typedef uint32_t (*FT6336_GetTick_Func) (void);
typedef int32_t (*FT6336_Delay_Func)   (uint32_t);
typedef int32_t (*FT6336_WriteReg_Func)(uint16_t, uint16_t, uint8_t*, uint16_t);
typedef int32_t (*FT6336_ReadReg_Func) (uint16_t, uint16_t, uint8_t*, uint16_t);

typedef struct
{
  FT6336_Init_Func          Init;
  FT6336_DeInit_Func        DeInit;
  uint16_t                  Address;  
  FT6336_WriteReg_Func      WriteReg;
  FT6336_ReadReg_Func       ReadReg;
  FT6336_GetTick_Func       GetTick;
} FT6336_IO_t;

typedef struct
{
  uint32_t  TouchDetected;
  uint32_t  TouchX;
  uint32_t  TouchY;
} FT6336_State_t;

typedef struct
{
  uint32_t  TouchDetected;
  uint32_t  TouchX[FT6336_MAX_NB_TOUCH];
  uint32_t  TouchY[FT6336_MAX_NB_TOUCH];
  uint32_t  TouchWeight[FT6336_MAX_NB_TOUCH];
  uint32_t  TouchEvent[FT6336_MAX_NB_TOUCH];
  uint32_t  TouchArea[FT6336_MAX_NB_TOUCH];
} FT6336_MultiTouch_State_t;

typedef struct
{
  FT6336_IO_t         IO;
  ft6336_ctx_t        Ctx;
  uint8_t             IsInitialized;
} FT6336_Object_t;

typedef struct 
{       
  uint8_t   MultiTouch;      
  uint8_t   Gesture;
  uint8_t   MaxTouch;
  uint32_t  MaxXl;
  uint32_t  MaxYl;
} FT6336_Capabilities_t;

 typedef struct
{
  int32_t ( *Init                 ) ( FT6336_Object_t *);
  int32_t ( *DeInit               ) ( FT6336_Object_t * );
  int32_t ( *GestureConfig        ) ( FT6336_Object_t *, FT6336_Gesture_Init_t* );
  int32_t ( *ReadID               ) ( FT6336_Object_t *, uint32_t * );
  int32_t ( *GetState             ) ( FT6336_Object_t *, FT6336_State_t* );
  int32_t ( *GetMultiTouchState   ) ( FT6336_Object_t *, FT6336_MultiTouch_State_t* );
  int32_t ( *GetGesture           ) ( FT6336_Object_t *, uint8_t* );
  int32_t ( *GetCapabilities      ) ( FT6336_Object_t *, FT6336_Capabilities_t * );
  int32_t ( *EnableIT             ) ( FT6336_Object_t * );
  int32_t ( *DisableIT            ) ( FT6336_Object_t * );
  int32_t ( *ClearIT              ) ( FT6336_Object_t * );
  int32_t ( *ITStatus             ) ( FT6336_Object_t * );
} FT6336_TS_Drv_t;
/**
 * @}
 */

/** @addtogroup FT6336_Exported_Variables
  * @{
  */
extern FT6336_TS_Drv_t FT6336_TS_Driver;
/**
 * @}
 */

/* Exported macro ------------------------------------------------------------*/
/* Exported functions --------------------------------------------------------*/

/** @addtogroup FT6336_Exported_Functions
 * @{
 */

int32_t FT6336_RegisterBusIO (FT6336_Object_t *pObj, FT6336_IO_t *pIO);
int32_t FT6336_Init(FT6336_Object_t *pObj);
int32_t FT6336_DeInit(FT6336_Object_t *pObj);
int32_t FT6336_GestureConfig(FT6336_Object_t *pObj, FT6336_Gesture_Init_t *GestureInit);
int32_t FT6336_ReadID(FT6336_Object_t *pObj, uint32_t *Id);
int32_t FT6336_GetState(FT6336_Object_t *pObj, FT6336_State_t *State);
int32_t FT6336_GetMultiTouchState(FT6336_Object_t *pObj, FT6336_MultiTouch_State_t *State);
int32_t FT6336_GetGesture(FT6336_Object_t *pObj, uint8_t *GestureId);
int32_t FT6336_EnableIT(FT6336_Object_t *pObj);
int32_t FT6336_DisableIT(FT6336_Object_t *pObj);
int32_t FT6336_ITStatus(FT6336_Object_t *pObj);
int32_t FT6336_ClearIT(FT6336_Object_t *pObj);
int32_t FT6336_GetCapabilities(FT6336_Object_t *pObj, FT6336_Capabilities_t *Capabilities);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif
#endif /* FT6336_H */

/**
 * @}
 */

/**
 * @}
 */

/**
 * @}
 */
/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
