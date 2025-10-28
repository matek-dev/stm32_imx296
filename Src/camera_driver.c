#include "camera_driver.h"
#include <string.h>

static DCMI_HandleTypeDef *s_hdcmi;
static DMA_HandleTypeDef *s_hdma;
static CAM_FrameBuffers s_fb;
static CAM_FrameReadyCB s_cb;
static void *s_user;

static volatile uint8_t s_active = 0;
static volatile uint8_t s_useA = 1;

HAL_StatusTypeDef CAM_Driver_InitDCMIandDMA(DCMI_HandleTypeDef *hdcmi, DMA_HandleTypeDef *hdma,
                                            CAM_FrameBuffers *fb, CAM_FrameReadyCB cb, void *user)
{
    if (!hdcmi || !hdma || !fb || !fb->bufA || !fb->bufB || !cb)
        return HAL_ERROR;
    s_hdcmi = hdcmi;
    s_hdma = hdma;
    s_fb = *fb;
    s_cb = cb;
    s_user = user;

    s_hdcmi->Instance = DCMI;
    s_hdcmi->Init.SynchroMode = DCMI_SYNCHRO_HARDWARE;
    s_hdcmi->Init.PCKPolarity = DCMI_PCKPOLARITY_RISING;
    s_hdcmi->Init.VSPolarity = DCMI_VSPOLARITY_HIGH;
    s_hdcmi->Init.HSPolarity = DCMI_HSPOLARITY_HIGH;
    s_hdcmi->Init.CaptureRate = DCMI_CR_ALL_FRAME;
    s_hdcmi->Init.ExtendedDataMode = DCMI_EXTEND_DATA_14B; // adjust to wiring (8/10/12/14)
    s_hdcmi->Init.JPEGMode = DCMI_JPEG_DISABLE;

    if (HAL_DCMI_Init(s_hdcmi) != HAL_OK)
        return HAL_ERROR;
    return HAL_OK;
}

HAL_StatusTypeDef CAM_Driver_StartContinuous(void)
{
    if (s_active)
        return HAL_OK;
    s_useA = 1;
    uint32_t frameWords = s_fb.width * s_fb.height;
    HAL_StatusTypeDef st = HAL_DCMI_Start_DMA(s_hdcmi, DCMI_MODE_CONTINUOUS,
                                              (uint32_t)(s_fb.bufA),
                                              frameWords);
    if (st == HAL_OK)
        s_active = 1;
    return st;
}

HAL_StatusTypeDef CAM_Driver_Stop(void)
{
    s_active = 0;
    return HAL_DCMI_Stop(s_hdcmi);
}

void HAL_DCMI_FrameEventCallback(DCMI_HandleTypeDef *hdcmi)
{
    (void)hdcmi;
}

void HAL_DCMI_LineEventCallback(DCMI_HandleTypeDef *hdcmi)
{
    (void)hdcmi;
}

void HAL_DCMI_VsyncEventCallback(DCMI_HandleTypeDef *hdcmi)
{
    (void)hdcmi;
}

void HAL_DCMI_ErrorCallback(DCMI_HandleTypeDef *hdcmi)
{
    (void)hdcmi;
}

void HAL_DCMI_MspInit(DCMI_HandleTypeDef *hdcmi)
{
    (void)hdcmi;
    // Implement GPIO/clock/DMA links in camera_platform.c or CubeMX msp
}

void CAM_Driver_OnHalfTransfer(void)
{
    // Optional: for half-buffer processing
}

void CAM_Driver_OnTransferComplete(void)
{
    if (!s_active)
        return;
    if (s_cb)
    {
        uint16_t *buf = s_useA ? s_fb.bufA : s_fb.bufB;
        s_cb(buf, s_fb.width, s_fb.height, s_user);
    }
    s_useA ^= 1;
    uint16_t *nextBuf = s_useA ? s_fb.bufA : s_fb.bufB;
    uint32_t frameWords = s_fb.width * s_fb.height;
    (void)HAL_DCMI_Stop(s_hdcmi);
    (void)HAL_DCMI_Start_DMA(s_hdcmi, DCMI_MODE_CONTINUOUS, (uint32_t)nextBuf, frameWords);
}
