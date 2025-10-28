#pragma once
#include "stm32h7xx_hal.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C"
{
#endif

    void CAM_PLAT_InitClocksAndPins(void);
    void CAM_PLAT_I2C_Init(I2C_HandleTypeDef *hi2c);
    void CAM_PLAT_DCMI_DMA_Init(DCMI_HandleTypeDef *hdcmi, DMA_HandleTypeDef *hdma);

    void CAM_PLAT_SensorReset(bool asserted);
    void CAM_PLAT_BridgeReset(bool asserted);

#ifdef __cplusplus
}
#endif
