#pragma once
#include "stm32h7xx_hal.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

#ifndef TC358746_I2C_ADDR
#define TC358746_I2C_ADDR (0x0F) // verify on your board
#endif

    typedef struct
    {
        uint8_t parallel_width_bits; // 8/10/12/16
        uint8_t vsync_polarity;
        uint8_t hsync_polarity;
        uint8_t pclk_polarity;
        uint32_t pclk_target_hz;
    } TC358746_OutputCfg;

    HAL_StatusTypeDef TC358746_Init(I2C_HandleTypeDef *hi2c);
    HAL_StatusTypeDef TC358746_ConfigureOutput(I2C_HandleTypeDef *hi2c, const TC358746_OutputCfg *cfg);
    HAL_StatusTypeDef TC358746_Start(I2C_HandleTypeDef *hi2c);
    HAL_StatusTypeDef TC358746_Stop(I2C_HandleTypeDef *hi2c);

#ifdef __cplusplus
}
#endif
