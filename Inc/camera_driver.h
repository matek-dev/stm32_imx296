#pragma once
#include "stm32h7xx_hal.h"
#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C"
{
#endif

    typedef struct
    {
        uint16_t *bufA;
        uint16_t *bufB;
        uint32_t width;
        uint32_t height;
    } CAM_FrameBuffers;

    typedef void (*CAM_FrameReadyCB)(uint16_t *buf, uint32_t width, uint32_t height, void *user);

    HAL_StatusTypeDef CAM_Driver_InitDCMIandDMA(DCMI_HandleTypeDef *hdcmi, DMA_HandleTypeDef *hdma,
                                                CAM_FrameBuffers *fb, CAM_FrameReadyCB cb, void *user);

    HAL_StatusTypeDef CAM_Driver_StartContinuous(void);
    HAL_StatusTypeDef CAM_Driver_Stop(void);

    void CAM_Driver_OnHalfTransfer(void);
    void CAM_Driver_OnTransferComplete(void);

#ifdef __cplusplus
}
#endif
