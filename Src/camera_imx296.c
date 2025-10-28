#include "camera_imx296.h"

static HAL_StatusTypeDef wr8(I2C_HandleTypeDef *hi2c, uint16_t reg, uint8_t val)
{
    uint8_t buf[3] = {(uint8_t)(reg >> 8), (uint8_t)(reg & 0xFF), val};
    if (HAL_I2C_Master_Transmit(hi2c, (IMX296_I2C_ADDR << 1), buf, 3, 20) != HAL_OK)
        return HAL_ERROR;
    return HAL_OK;
}

HAL_StatusTypeDef IMX296_Init(I2C_HandleTypeDef *hi2c)
{
    // TODO: ensure sensor reset/power sequencing via platform GPIO.
    HAL_Delay(5);
    // TODO: initial control regs (standby, clocking, MIPI related (handled by bridge), etc.)
    return HAL_OK;
}

HAL_StatusTypeDef IMX296_ApplyMode(I2C_HandleTypeDef *hi2c, const IMX296_Mode *mode)
{
    if (!mode || !mode->table)
        return HAL_ERROR;
    for (uint32_t i = 0; i < mode->table_len; i++)
    {
        if (wr8(hi2c, mode->table[i].reg, mode->table[i].val) != HAL_OK)
            return HAL_ERROR;
    }
    return HAL_OK;
}

HAL_StatusTypeDef IMX296_SetExposure(I2C_HandleTypeDef *hi2c, uint32_t exposure_us)
{
    (void)hi2c;
    (void)exposure_us;
    // TODO: convert to coarse/fine integration registers
    return HAL_OK;
}

HAL_StatusTypeDef IMX296_SetGain(I2C_HandleTypeDef *hi2c, float analogue_gain)
{
    (void)hi2c;
    (void)analogue_gain;
    // TODO: map to analog gain register
    return HAL_OK;
}

HAL_StatusTypeDef IMX296_StartStream(I2C_HandleTypeDef *hi2c)
{
    (void)hi2c;
    // TODO: set streaming bit
    return HAL_OK;
}

HAL_StatusTypeDef IMX296_StopStream(I2C_HandleTypeDef *hi2c)
{
    (void)hi2c;
    // TODO: clear streaming bit
    return HAL_OK;
}

HAL_StatusTypeDef IMX296_ReadID(I2C_HandleTypeDef *hi2c, uint16_t *id)
{
    (void)hi2c;
    (void)id;
    // TODO: read chip ID registers
    return HAL_ERROR;
}
