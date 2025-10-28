#pragma once
#include "stm32h7xx_hal.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

#ifndef IMX296_I2C_ADDR
#define IMX296_I2C_ADDR (0x1A) // 7-bit; verify on your board
#endif

    typedef struct
    {
        uint16_t reg;
        uint8_t val;
    } IMX296_Reg8;

    typedef struct
    {
        uint16_t width;
        uint16_t height;
        uint32_t pixel_clock_hz;
        uint32_t line_length_pck;
        uint32_t frame_length_lines;
        const IMX296_Reg8 *table;
        uint32_t table_len;
    } IMX296_Mode;

    HAL_StatusTypeDef IMX296_Init(I2C_HandleTypeDef *hi2c);
    HAL_StatusTypeDef IMX296_ApplyMode(I2C_HandleTypeDef *hi2c, const IMX296_Mode *mode);
    HAL_StatusTypeDef IMX296_SetExposure(I2C_HandleTypeDef *hi2c, uint32_t exposure_us);
    HAL_StatusTypeDef IMX296_SetGain(I2C_HandleTypeDef *hi2c, float analogue_gain);
    HAL_StatusTypeDef IMX296_StartStream(I2C_HandleTypeDef *hi2c);
    HAL_StatusTypeDef IMX296_StopStream(I2C_HandleTypeDef *hi2c);
    HAL_StatusTypeDef IMX296_ReadID(I2C_HandleTypeDef *hi2c, uint16_t *id);

#ifdef __cplusplus
}
#endif
