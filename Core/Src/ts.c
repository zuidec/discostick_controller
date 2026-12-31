/*
 * ts.c
 *
 *  Created on: Dec 1, 2025
 *      Author: zuidec
 */

#include "ft6336.h"
#include "ts.h"
typedef void (*BSP_EXTI_LineCallback)(void);

/**
 * @}
 */

/** @defgroup STM32H735G_DK_TS_Private_Defines TS Private Types Defines
 * @{
 */
/**
 * @}
 */

/** @defgroup STM32H735G_DK_TS_Private_Macros TS Private Macros
 * @{
 */
#define TS_MIN(a, b) ((a > b) ? b : a)
/**
 * @}
 */
/** @defgroup STM32H735G_DK_TS_Private_Function_Prototypes TS Private Function Prototypes
 * @{
 */
static void TS_EXTI_Callback(void);
/**
 * @}
 */

/** @defgroup STM32H735G_DK_TS_Privates_Variables TS Privates Variables
 * @{
 */
static TS_Drv_t* Ts_Drv = NULL;
/**
 * @}
 */

/** @defgroup STM32H735G_DK_TS_Exported_Variables TS Exported Variables
 * @{
 */
EXTI_HandleTypeDef hts_exti[TS_INSTANCES_NBR] = {0};
void* Ts_CompObj[TS_INSTANCES_NBR] = {0};
TS_Ctx_t Ts_Ctx[TS_INSTANCES_NBR] = {0};

extern I2C_HandleTypeDef hi2c1;
/**
 * @}
 */

/** @addtogroup STM32H735G_DK_TS_Exported_Functions
 * @{
 */

/**
 * @brief  Initializes and configures the touch screen functionalities and
 *         configures all necessary hardware resources (GPIOs, I2C, clocks..).
 * @param  Instance TS instance. Could be only 0.
 * @param  TS_Init  TS Init structure
 * @retval BSP status
 */
int32_t TS_Init(uint32_t Instance, TS_Init_t* TS_Init) {
    int32_t ret = TS_ERROR_NONE;

    if((Instance >= TS_INSTANCES_NBR) || (TS_Init->Width == 0U) || (TS_Init->Width > TS_MAX_WIDTH) || (TS_Init->Height == 0U) || (TS_Init->Height > TS_MAX_HEIGHT) || (TS_Init->Accuracy > TS_MIN((TS_Init->Width), (TS_Init->Height)))) {
        ret = TS_ERROR_WRONG_PARAM;
    }
    else {
        if(FT6336_Probe(Instance) != TS_ERROR_NONE) {
            ret = TS_ERROR_NO_INIT;
        }

        if(ret == TS_ERROR_NONE) {
            TS_Capabilities_t Capabilities;
            uint32_t i;
            /* Store parameters on TS context */
            Ts_Ctx[Instance].Width = TS_Init->Width;
            Ts_Ctx[Instance].Height = TS_Init->Height;
            Ts_Ctx[Instance].Orientation = TS_Init->Orientation;
            Ts_Ctx[Instance].Accuracy = TS_Init->Accuracy;
            /* Get capabilities to retrieve maximum values of X and Y */
            if(Ts_Drv->GetCapabilities(Ts_CompObj[Instance], &Capabilities) < 0) {
                ret = TS_ERROR_COMPONENT_FAILURE;
            }
            else {
                /* Store maximum X and Y on context */
                Ts_Ctx[Instance].MaxX = Capabilities.MaxXl;
                Ts_Ctx[Instance].MaxY = Capabilities.MaxYl;
                /* Initialize previous position in order to always detect first touch */
                for(i = 0; i < TS_TOUCH_NBR; i++) {
                    Ts_Ctx[Instance].PreviousX[i] = TS_Init->Width + TS_Init->Accuracy + 1U;
                    Ts_Ctx[Instance].PreviousY[i] = TS_Init->Height + TS_Init->Accuracy + 1U;
                }
            }
        }
    }

    return ret;
}

/**
 * @brief  De-Initializes the touch screen functionalities
 * @param  Instance TS instance. Could be only 0.
 * @retval BSP status
 */
int32_t TS_DeInit(uint32_t Instance) {
    int32_t ret = TS_ERROR_NONE;

    if(Instance >= TS_INSTANCES_NBR) {
        ret = TS_ERROR_WRONG_PARAM;
    }
    else {
        if(Ts_Drv->DeInit(Ts_CompObj[Instance]) < 0) {
            ret = TS_ERROR_COMPONENT_FAILURE;
        }
    }

    return ret;
}

/**
 * @brief  Get Touch Screen instance capabilities
 * @param  Instance Touch Screen instance
 * @param  Capabilities pointer to Touch Screen capabilities
 * @retval BSP status
 */
int32_t TS_GetCapabilities(uint32_t Instance, TS_Capabilities_t* Capabilities) {
    int32_t ret = TS_ERROR_NONE;

    if(Instance >= TS_INSTANCES_NBR) {
        ret = TS_ERROR_WRONG_PARAM;
    }
    else {
        (void)Ts_Drv->GetCapabilities(Ts_CompObj[Instance], Capabilities);
    }

    return ret;
}

/**
 * @brief  Configures and enables the touch screen interrupts.
 * @param  Instance TS instance. Could be only 0.
 * @retval BSP status
 */
int32_t TS_EnableIT(uint32_t Instance) {
    int32_t ret = TS_ERROR_NONE;

    if(Instance >= TS_INSTANCES_NBR) {
        ret = TS_ERROR_WRONG_PARAM;
    }
    else {

        if(Ts_Drv->DisableIT(Ts_CompObj[Instance]) < 0) {
            ret = TS_ERROR_COMPONENT_FAILURE;
        }
        /*else {
            if (HAL_EXTI_GetHandle(&hts_exti[Instance], TS_EXTI_LINE)
                    != HAL_OK) {
                ret = TS_ERROR_PERIPH_FAILURE;
            }
            else if (HAL_EXTI_RegisterCallback(&hts_exti[Instance],
                                               HAL_EXTI_COMMON_CB_ID,
                                               TS_EXTI_Callback) != HAL_OK) {
                ret = TS_ERROR_PERIPH_FAILURE;
            }
            else {
                HAL_NVIC_SetPriority((IRQn_Type) (TS_INT_EXTI_IRQn),
                                     TS_IT_PRIORITY, 0x00);
                HAL_NVIC_EnableIRQ((IRQn_Type) (TS_INT_EXTI_IRQn));
            }
        }*/
    }

    return ret;
}

/**
 * @brief  Disables the touch screen interrupts.
 * @param  Instance TS instance. Could be only 0.
 * @retval BSP status
 */
int32_t TS_DisableIT(uint32_t Instance) {
    int32_t ret = TS_ERROR_NONE;

    if(Instance >= TS_INSTANCES_NBR) {
        ret = TS_ERROR_WRONG_PARAM;
    }
    else {

        /* Disable the TS in interrupt mode */
        /* In that case the INT output of FT6336 when new touch is available */
        /* is active on low level and directed on EXTI */
        if(Ts_Drv->DisableIT(Ts_CompObj[Instance]) < 0) {
            ret = TS_ERROR_COMPONENT_FAILURE;
        }
    }

    return ret;
}

/**
 * @brief  This function handles TS interrupt request.
 * @param  Instance TS instance
 * @retval None
 */
void TS_IRQHandler(uint32_t Instance) {
    HAL_EXTI_IRQHandler(&hts_exti[Instance]);
}

/**
 * @brief  BSP TS Callback.
 * @retval None.
 */
__weak void TS_Callback(uint32_t Instance) {
    /* This function should be implemented by the user application.
     It is called into this driver when an event on TS touch detection */
}

/**
 * @brief  Returns positions of a single touch screen.
 * @param  Instance  TS instance. Could be only 0.
 * @param  TS_State  Pointer to touch screen current state structure
 * @retval TS status
 */
int32_t TS_GetState(uint32_t Instance, TS_State_t* TS_State) {
    int32_t ret = TS_ERROR_NONE;
    uint32_t x_oriented, y_oriented;
    uint32_t x_diff, y_diff;

    if(Instance >= TS_INSTANCES_NBR) {
        ret = TS_ERROR_WRONG_PARAM;
    }
    else {
        TS_State_t state;

        /* Get each touch coordinates */
        if(Ts_Drv->GetState(Ts_CompObj[Instance], &state) < 0) {
            ret = TS_ERROR_COMPONENT_FAILURE;
        } /* Check and update the number of touches active detected */
        else if(state.TouchDetected != 0U) {
            x_oriented = state.TouchX;
            y_oriented = state.TouchY;

            if((Ts_Ctx[Instance].Orientation & TS_SWAP_XY) == TS_SWAP_XY) {
                x_oriented = state.TouchY;
                y_oriented = state.TouchX;
            }

            if((Ts_Ctx[Instance].Orientation & TS_SWAP_X) == TS_SWAP_X) {
                x_oriented = Ts_Ctx[Instance].MaxX - state.TouchX - 1UL;
            }

            if((Ts_Ctx[Instance].Orientation & TS_SWAP_Y) == TS_SWAP_Y) {
                y_oriented = Ts_Ctx[Instance].MaxY - state.TouchY;
            }

            /* Apply boundary */
            TS_State->TouchX = (x_oriented * Ts_Ctx[Instance].Width) / Ts_Ctx[Instance].MaxX;
            TS_State->TouchY = (y_oriented * Ts_Ctx[Instance].Height) / Ts_Ctx[Instance].MaxY;
            /* Store Current TS state */
            TS_State->TouchDetected = state.TouchDetected;

            /* Check accuracy */
            x_diff =
                (TS_State->TouchX > Ts_Ctx[Instance].PreviousX[0]) ? (TS_State->TouchX - Ts_Ctx[Instance].PreviousX[0]) : (Ts_Ctx[Instance].PreviousX[0] - TS_State->TouchX);

            y_diff =
                (TS_State->TouchY > Ts_Ctx[Instance].PreviousY[0]) ? (TS_State->TouchY - Ts_Ctx[Instance].PreviousY[0]) : (Ts_Ctx[Instance].PreviousY[0] - TS_State->TouchY);

            if((x_diff > Ts_Ctx[Instance].Accuracy) || (y_diff > Ts_Ctx[Instance].Accuracy)) {
                /* New touch detected */
                Ts_Ctx[Instance].PreviousX[0] = TS_State->TouchX;
                Ts_Ctx[Instance].PreviousY[0] = TS_State->TouchY;
            }
            else {
                TS_State->TouchX = Ts_Ctx[Instance].PreviousX[0];
                TS_State->TouchY = Ts_Ctx[Instance].PreviousY[0];
            }
        }
        else {
            TS_State->TouchDetected = 0U;
            TS_State->TouchX = Ts_Ctx[Instance].PreviousX[0];
            TS_State->TouchY = Ts_Ctx[Instance].PreviousY[0];
        }
    }

    return ret;
}

#if (USE_TS_MULTI_TOUCH > 0)
/**
 * @brief  Returns positions of multi touch screen.
 * @param  Instance  TS instance. Could be only 0.
 * @param  TS_State  Pointer to touch screen current state structure
 * @retval TS status
 */
int32_t TS_Get_MultiTouchState(uint32_t Instance,
                               TS_MultiTouch_State_t* TS_State) {
    int32_t ret = TS_ERROR_NONE;
    uint32_t index;
    uint32_t x_oriented, y_oriented;
    uint32_t x_diff, y_diff;

    if(Instance >= TS_INSTANCES_NBR) {
        ret = TS_ERROR_WRONG_PARAM;
    }
    else {
        TS_MultiTouch_State_t state;

        /* Get each touch coordinates */
        if(Ts_Drv->GetMultiTouchState(Ts_CompObj[Instance], &state) < 0) {
            ret = TS_ERROR_COMPONENT_FAILURE;
        }
        else {
            /* Check and update the number of touches active detected */
            if(state.TouchDetected != 0U) {
                for(index = 0; index < state.TouchDetected; index++) {
                    x_oriented = state.TouchX[index];
                    y_oriented = state.TouchY[index];

                    if((Ts_Ctx[Instance].Orientation & TS_SWAP_XY) == TS_SWAP_XY) {
                        x_oriented = state.TouchY[index];
                        y_oriented = state.TouchX[index];
                    }

                    if((Ts_Ctx[Instance].Orientation & TS_SWAP_X) == TS_SWAP_X) {
                        x_oriented = Ts_Ctx[Instance].MaxX - state.TouchX[index] - 1UL;
                    }

                    if((Ts_Ctx[Instance].Orientation & TS_SWAP_Y) == TS_SWAP_Y) {
                        y_oriented = Ts_Ctx[Instance].MaxY - state.TouchY[index];
                    }

                    /* Apply boundary */
                    TS_State->TouchX[index] = (x_oriented * Ts_Ctx[Instance].Width) / Ts_Ctx[Instance].MaxX;
                    TS_State->TouchY[index] = (y_oriented * Ts_Ctx[Instance].Height) / Ts_Ctx[Instance].MaxY;
                    /* Store Current TS state */
                    TS_State->TouchDetected = state.TouchDetected;

                    /* Check accuracy */
                    x_diff =
                        (TS_State->TouchX[index] > Ts_Ctx[Instance].PreviousX[index]) ? (TS_State->TouchX[index] - Ts_Ctx[Instance].PreviousX[index]) : (Ts_Ctx[Instance].PreviousX[index] - TS_State->TouchX[index]);

                    y_diff =
                        (TS_State->TouchY[index] > Ts_Ctx[Instance].PreviousY[index]) ? (TS_State->TouchY[index] - Ts_Ctx[Instance].PreviousY[index]) : (Ts_Ctx[Instance].PreviousY[index] - TS_State->TouchY[index]);

                    if((x_diff > Ts_Ctx[Instance].Accuracy) || (y_diff > Ts_Ctx[Instance].Accuracy)) {
                        /* New touch detected */
                        Ts_Ctx[Instance].PreviousX[index] =
                            TS_State->TouchX[index];
                        Ts_Ctx[Instance].PreviousY[index] =
                            TS_State->TouchY[index];
                    }
                    else {
                        TS_State->TouchX[index] =
                            Ts_Ctx[Instance].PreviousX[index];
                        TS_State->TouchY[index] =
                            Ts_Ctx[Instance].PreviousY[index];
                    }
                }
            }
            else {
                TS_State->TouchDetected = 0U;
                for(index = 0; index < TS_TOUCH_NBR; index++) {
                    TS_State->TouchX[index] = Ts_Ctx[Instance].PreviousX[index];
                    TS_State->TouchY[index] = Ts_Ctx[Instance].PreviousY[index];
                }
            }
        }
    }

    return ret;
}

#endif /* USE_TS_MULTI_TOUCH == 1 */

#if (USE_TS_GESTURE == 1)
/**
 * @brief  Update gesture Id following a touch detected.
 * @param  Instance      TS instance. Could be only 0.
 * @param  GestureConfig Pointer to gesture configuration structure
 * @retval TS status
 */
int32_t TS_GestureConfig(uint32_t Instance, TS_Gesture_Config_t* GestureConfig) {
    int32_t ret = TS_ERROR_NONE;

    if(Instance >= TS_INSTANCES_NBR) {
        ret = TS_ERROR_WRONG_PARAM;
    }
    else {
        if(Ts_Drv->GestureConfig(Ts_CompObj[Instance], GestureConfig) < 0) {
            ret = TS_ERROR_COMPONENT_FAILURE;
        }
    }

    return ret;
}

/**
 * @brief  Update gesture Id following a touch detected.
 * @param  Instance   TS instance. Could be only 0.
 * @param  GestureId  Pointer to gesture ID
 * @retval TS status
 */
int32_t TS_GetGestureId(uint32_t Instance, uint32_t* GestureId) {
    int32_t ret = TS_ERROR_NONE;
    uint8_t tmp = 0;

    if(Instance >= TS_INSTANCES_NBR) {
        ret = TS_ERROR_WRONG_PARAM;
    } /* Get gesture Id */
    else if(Ts_Drv->GetGesture(Ts_CompObj[Instance], &tmp) < 0) {
        ret = TS_ERROR_COMPONENT_FAILURE;
    }
    else {
        /* Remap gesture Id to a TS_Gesture_Id_t value */
        switch(tmp) {
            case FT6336_GEST_ID_NO_GESTURE:
                *GestureId = GESTURE_ID_NO_GESTURE;
                break;
            case FT6336_GEST_ID_MOVE_UP:
                *GestureId = GESTURE_ID_MOVE_UP;
                break;
            case FT6336_GEST_ID_MOVE_RIGHT:
                *GestureId = GESTURE_ID_MOVE_RIGHT;
                break;
            case FT6336_GEST_ID_MOVE_DOWN:
                *GestureId = GESTURE_ID_MOVE_DOWN;
                break;
            case FT6336_GEST_ID_MOVE_LEFT:
                *GestureId = GESTURE_ID_MOVE_LEFT;
                break;
            case FT6336_GEST_ID_ZOOM_IN:
                *GestureId = GESTURE_ID_ZOOM_IN;
                break;
            case FT6336_GEST_ID_ZOOM_OUT:
                *GestureId = GESTURE_ID_ZOOM_OUT;
                break;
            default:
                *GestureId = GESTURE_ID_NO_GESTURE;
                break;
        }
    }

    return ret;
}
#endif /* USE_TS_GESTURE == 1 */

/**
 * @brief  Set TS orientation
 * @param  Instance TS instance. Could be only 0.
 * @param  Orientation Orientation to be set
 * @retval TS status
 */
int32_t TS_Set_Orientation(uint32_t Instance, uint32_t Orientation) {
    Ts_Ctx[Instance].Orientation = Orientation;
    return TS_ERROR_NONE;
}

/**
 * @brief  Get TS orientation
 * @param  Instance TS instance. Could be only 0.
 * @param  Orientation Current Orientation to be returned
 * @retval TS status
 */
int32_t TS_Get_Orientation(uint32_t Instance, uint32_t* Orientation) {
    *Orientation = Ts_Ctx[Instance].Orientation;
    return TS_ERROR_NONE;
}

int32_t FT6336_Probe(uint32_t Instance) {
    int32_t ret = TS_ERROR_NONE;
    FT6336_IO_t IOCtx;
    static FT6336_Object_t FT6336Obj;
    uint32_t ft6336_id = 0;

    /* Configure the touch screen driver */
    IOCtx.Address = TS_I2C_ADDRESS;
    IOCtx.Init = TS_IO_Init;
    IOCtx.DeInit = TS_IO_DeInit;
    IOCtx.ReadReg = TS_ReadReg;
    IOCtx.WriteReg = TS_WriteReg;
    IOCtx.GetTick = HAL_GetTick;

    if(FT6336_RegisterBusIO(&FT6336Obj, &IOCtx) != FT6336_OK) {
        ret = TS_ERROR_BUS_FAILURE;
    }
    else if(FT6336_ReadID(&FT6336Obj, &ft6336_id) != FT6336_OK) {
        ret = TS_ERROR_COMPONENT_FAILURE;
    }
    else if(ft6336_id != FT6336_ID) {
        ret = TS_ERROR_UNKNOWN_COMPONENT;
    }
    else {
        Ts_CompObj[Instance] = &FT6336Obj;
        Ts_Drv = (TS_Drv_t*)&FT6336_TS_Driver;

        if(Ts_Drv->Init(Ts_CompObj[Instance]) != FT6336_OK) {
            ret = TS_ERROR_COMPONENT_FAILURE;
        }
    }

    return ret;
}

static void TS_EXTI_Callback(void) {
    TS_Callback(0);

    /* Clear interrupt on TS driver */
    if(Ts_Drv->ClearIT(Ts_CompObj) < 0) {
        /* Nothing to do */
    }
}

int32_t TS_IO_Init(void) {
    int32_t ret = TS_ERROR_NONE;
    if(hi2c1.ErrorCode != HAL_OK) {
        ret = TS_ERROR_NO_INIT;
    }
    return ret;
}

int32_t TS_IO_DeInit(void) {

    int32_t ret = TS_ERROR_NONE;
    if(hi2c1.ErrorCode != HAL_OK) {
        ret = TS_ERROR_NO_INIT;
    }
    return ret;
}

int32_t TS_WriteReg(uint16_t DevAddr, uint16_t Reg, uint8_t* pData,
                    uint16_t Length) {
    int32_t ret = TS_ERROR_NONE;
    if(HAL_OK != HAL_I2C_Mem_Write(&hi2c1, DevAddr, Reg, I2C_MEMADD_SIZE_8BIT, pData, Length, TS_TIMEOUT)) {
        if(HAL_I2C_GetError(&hi2c1) == HAL_I2C_ERROR_AF) {
            ret = TS_ERROR_PERIPH_FAILURE;
        }
        else {
            ret = TS_ERROR_BUS_FAILURE;
        }
    }

    return ret;
}

int32_t TS_ReadReg(uint16_t DevAddr, uint16_t Reg, uint8_t* pData,
                   uint16_t Length) {

    int32_t ret = TS_ERROR_NONE;
    if(HAL_OK != HAL_I2C_Mem_Read(&hi2c1, DevAddr, Reg, I2C_MEMADD_SIZE_8BIT, pData, Length, TS_TIMEOUT)) {
        if(HAL_I2C_ERROR_TIMEOUT == HAL_I2C_GetError(&hi2c1)) {
            ret = TS_ERROR_BUS_TRANSACTION_FAILURE;
        }
        else {
            ret = TS_ERROR_UNKNOWN_FAILURE;
        }
    }
    return ret;
}

int32_t TS_WriteReg16(uint16_t DevAddr, uint16_t Reg, uint8_t* pData,
                      uint16_t Length) {

    int32_t ret = TS_ERROR_NONE;
    if(HAL_OK != HAL_I2C_Mem_Write(&hi2c1, DevAddr, Reg, I2C_MEMADD_SIZE_16BIT, pData, Length, TS_TIMEOUT)) {
        if(HAL_I2C_GetError(&hi2c1) == HAL_I2C_ERROR_AF) {
            ret = TS_ERROR_PERIPH_FAILURE;
        }
        else {
            ret = TS_ERROR_BUS_FAILURE;
        }
    }

    return ret;
}

int32_t TS_ReadReg16(uint16_t DevAddr, uint16_t Reg, uint8_t* pData,
                     uint16_t Length) {
    int32_t ret = TS_ERROR_NONE;
    if(HAL_OK != HAL_I2C_Mem_Read(&hi2c1, DevAddr, Reg, I2C_MEMADD_SIZE_16BIT, pData, Length, TS_TIMEOUT)) {
        if(HAL_I2C_ERROR_TIMEOUT == HAL_I2C_GetError(&hi2c1)) {
            ret = TS_ERROR_BUS_TRANSACTION_FAILURE;
        }
        else {
            ret = TS_ERROR_UNKNOWN_FAILURE;
        }
    }
    return ret;
}

int32_t TS_IsReady(uint16_t DevAddr, uint32_t Trials) {
    int32_t ret = TS_ERROR_NONE;
    if(HAL_OK != HAL_I2C_IsDeviceReady(&hi2c1, DevAddr, Trials, TS_TIMEOUT)) {
        ret = TS_ERROR_BUSY;
    }
    return ret;
}
