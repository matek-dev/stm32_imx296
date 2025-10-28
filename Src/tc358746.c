#include "tc358746.h"

static HAL_StatusTypeDef wr8(I2C_HandleTypeDef *hi2c, uint16_t reg, uint8_t val)
{
    uint8_t buf[3] = {(uint8_t)(reg >> 8), (uint8_t)(reg & 0xFF), val};
    if (HAL_I2C_Master_Transmit(hi2c, (TC358746_I2C_ADDR << 1), buf, 3, 20) != HAL_OK)
        return HAL_ERROR;
    return HAL_OK;
}

HAL_StatusTypeDef TC358746_Init(I2C_HandleTypeDef *hi2c)
{
    HAL_Delay(5);
    // TODO: reset, PLL, CSI lane config
    return HAL_OK;
}

HAL_StatusTypeDef TC358746_ConfigureOutput(I2C_HandleTypeDef *hi2c, const TC358746_OutputCfg *cfg)
{
    (void)hi2c;
    (void)cfg;
    // TODO: set parallel width, RAW10 unpack to 16b, sync polarities, PCLK divider
    return HAL_OK;
}

HAL_StatusTypeDef TC358746_Start(I2C_HandleTypeDef *hi2c)
{
    (void)hi2c;
    // TODO: enable stream
    return HAL_OK;
}

HAL_StatusTypeDef TC358746_Stop(I2C_HandleTypeDef *hi2c)
{
    (void)hi2c;
    // TODO: disable stream
    return HAL_OK;
}
