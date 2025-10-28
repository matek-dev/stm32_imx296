#include "camera_platform.h"

void CAM_PLAT_InitClocksAndPins(void)
{
    // TODO: RCC enables, GPIO alternate functions for DCMI/I2C pins
}

void CAM_PLAT_I2C_Init(I2C_HandleTypeDef *hi2c)
{
    hi2c->Instance = I2C1;
    hi2c->Init.Timing = 0x00C0216C; // example 400kHz
    hi2c->Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
    hi2c->Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
    hi2c->Init.OwnAddress1 = 0;
    hi2c->Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
    hi2c->Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
    HAL_I2C_Init(hi2c);
}

void CAM_PLAT_DCMI_DMA_Init(DCMI_HandleTypeDef *hdcmi, DMA_HandleTypeDef *hdma)
{
    __HAL_LINKDMA(hdcmi, DMA_Handle, *hdma);
    // TODO: Configure DMA stream/MDMA in CubeMX and provide MSP init
}

void CAM_PLAT_SensorReset(bool asserted)
{
    (void)asserted;
    // TODO: drive sensor reset pin
}

void CAM_PLAT_BridgeReset(bool asserted)
{
    (void)asserted;
    // TODO: drive bridge reset pin
}
