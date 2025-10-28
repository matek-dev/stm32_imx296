#include "stm32h7xx_hal.h"
#include "camera_platform.h"
#include "camera_driver.h"
#include "camera_imx296.h"
#include "tc358746.h"

#define FRAME_W 1440
#define FRAME_H 1080

__attribute__((section(".sdram"))) static uint16_t frameA[FRAME_W * FRAME_H];
__attribute__((section(".sdram"))) static uint16_t frameB[FRAME_W * FRAME_H];

I2C_HandleTypeDef hi2c1;
DCMI_HandleTypeDef hdcmi;
DMA_HandleTypeDef hdma_dcmi;

static void SystemClock_Config(void);

static void on_frame(uint16_t *buf, uint32_t w, uint32_t h, void *user)
{
    (void)user;
    volatile uint32_t sum = 0;
    for (uint32_t i = 0; i < w * h; i += 256)
        sum += buf[i];
    (void)sum;
}

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    CAM_PLAT_InitClocksAndPins();

    CAM_PLAT_I2C_Init(&hi2c1);

    CAM_PLAT_BridgeReset(true);
    HAL_Delay(5);
    CAM_PLAT_BridgeReset(false);
    CAM_PLAT_SensorReset(true);
    HAL_Delay(5);
    CAM_PLAT_SensorReset(false);

    if (TC358746_Init(&hi2c1) != HAL_OK)
        Error_Handler();
    TC358746_OutputCfg out = {16, 1, 1, 1, 72000000u};
    if (TC358746_ConfigureOutput(&hi2c1, &out) != HAL_OK)
        Error_Handler();

    if (IMX296_Init(&hi2c1) != HAL_OK)
        Error_Handler();
    IMX296_SetExposure(&hi2c1, 8000);
    IMX296_SetGain(&hi2c1, 1.0f);

    CAM_PLAT_DCMI_DMA_Init(&hdcmi, &hdma_dcmi);

    CAM_FrameBuffers fb = {frameA, frameB, FRAME_W, FRAME_H};
    if (CAM_Driver_InitDCMIandDMA(&hdcmi, &hdma_dcmi, &fb, on_frame, NULL) != HAL_OK)
        Error_Handler();

    if (TC358746_Start(&hi2c1) != HAL_OK)
        Error_Handler();
    if (IMX296_StartStream(&hi2c1) != HAL_OK)
        Error_Handler();

    if (CAM_Driver_StartContinuous() != HAL_OK)
        Error_Handler();

    while (1)
    {
    }
}

static void SystemClock_Config(void)
{
    // TODO: Configure system & FMC clocks (CubeMX)
}

void Error_Handler(void)
{
    __disable_irq();
    while (1)
    {
    }
}
