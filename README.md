# STM32 IMX296 Camera Firmware & Driver (via CSI-2 → Parallel Bridge)

> **Targets:** STM32H7 (e.g., STM32H743/STM32H747), DCMI + DMA, I2C1, external SDRAM (recommended)  
> **Sensor:** Sony IMX296 (Global Shutter, RAW10)  
> **Bridge:** MIPI CSI-2 → Parallel (e.g., Toshiba **TC358746** or similar)  
> **Output to STM32:** 8/10/12/16-bit parallel + HSYNC/VSYNC/PIXCLK (connected to DCMI)  

This repo is a **production-style firmware + driver scaffold** to capture RAW frames from an IMX296-based camera into STM32 memory using the **DCMI** interface. Because STM32 MCUs do **not** have a CSI-2 receiver, we convert MIPI to parallel using a bridge (e.g., **TC358746**).

It is designed to be easy to bring up: HAL-only, clear APIs, double-buffer DMA capture, and a thin abstraction for sensor/bridge configuration.

---

## Hardware Overview

- **Sensor (IMX296):** I²C control + MIPI CSI-2 data.  
- **Bridge (TC358746 or similar):** Converts CSI-2 → Parallel (8/10/12/16 data lines) with HSYNC/VSYNC/PIXCLK. Exposes I²C for configuration.  
- **STM32 (H7):**
  - **I²C1** (or any) → control **IMX296** and **bridge**.
  - **DCMI** → receives parallel data + syncs.
  - **DMA** → moves DCMI FIFO to memory (double-buffer).
  - **SDRAM** (recommended) for full-frame buffers (IMX296 ~ 1440×1080 ≈ ~2.2MB @ 16bpp).  
    Without SDRAM, stream via USB CDC/UART or downscale region-of-interest.

**Pin Summary (example):**  
- DCMI_D0..D9 (10-bit) to bridge D[0..9]  
- DCMI_HSYNC ← bridge HSYNC  
- DCMI_VSYNC ← bridge VSYNC  
- DCMI_PCLK  ← bridge PCLK  
- I²C1_SCL/SDA to both sensor & bridge control busses  
- Optional GPIOs: RESET lines, STANDBY, POWER_EN

---

## Project Structure

```
Inc/
  camera_driver.h       # DCMI + DMA control and capture API
  camera_imx296.h       # IMX296 register API + mode tables (TODO: fill from datasheet)
  tc358746.h            # TC358746 bridge configuration API
  camera_platform.h     # Board-specific pins, clocks, delays
Src/
  camera_driver.c
  camera_imx296.c
  tc358746.c
  camera_platform.c
  main.c                # Example: init, configure, capture, and example frame callback
```

---

## Build

Use STM32CubeIDE or your preferred CMake/Makefile setup. Add HAL drivers for: **GPIO**, **RCC**, **I2C**, **DCMI**, **DMA**, **CORTEX**, and **SDRAM/MDMA** if used. Enable compiler flags for your MCU (e.g., `-mcpu=cortex-m7 -mfpu=fpv5-d16 -mfloat-abi=hard`).

---

## Configure & Wire

1. **I²C addresses:** Set in `camera_imx296.h` and `tc358746.h` (verify your boards).  
2. **Bridge Output:** Configure TC358746 to **RAW10 unpack to 16-bit** (or 10-bit) parallel. This simplifies DCMI capture (use 16-bit mode on DCMI).  
3. **DCMI Width:** Match to bridge output (e.g., 10-bit → D0..D9; or 16-bit → D0..D15).  
4. **Clocking:** Ensure PCLK (bridge output) is within STM32 DCMI limits (typically ≤ 100–125 MHz on H7; check datasheet).  
5. **Memory:** For full frame capture, use **external SDRAM** (FMC) or stream over USB/SDMMC. This example allocates two full-frame buffers via `__attribute__((section(".sdram")))` (adjust linker).

---

## What’s Complete vs TODO

- ✅ HAL-based **capture pipeline** (DCMI + DMA, double-buffer, callbacks).  
- ✅ Clean C API to configure **bridge** and **sensor**.  
- ✅ Stubs for IMX296 **mode table** and TC358746 **registers**.  
- ❗ **Populate the IMX296 register modes** and **bridge register settings** from your hardware’s datasheet/app notes. Addresses/bits vary by module revision.  
- ❗ Wire **GPIO reset** pins correctly in `camera_platform.c`.  
- ❗ If you need file writes, integrate **FatFs** and SDMMC; or stream via UART/USB.

---

## Example: Capture Flow

1. `CAM_PLAT_InitClocksAndPins()` — board clocks + GPIOs.  
2. `CAM_PLAT_I2C_Init()` — I²C controller.  
3. `TC358746_InitAndConfigure()` — bring-up bridge, set parallel RAW output width and sync polarity.  
4. `IMX296_InitAndConfigure()` — sensor mode (resolution, RAW10, exposure, gain, frame rate).  
5. `CAM_Driver_InitDCMIandDMA()` — set DCMI capture, configure DMA in **double-buffer** mode.  
6. `CAM_Driver_StartContinuous()` — start streaming; frames arrive in callbacks.  
7. In `CAM_Driver_FrameReadyCallback()` — process/save/stream current buffer.

---

## Performance Notes

- IMX296 (~1440×1080):  
  - RAW10 ~ 1.56 MP → **~1.95 MB** per frame (10 bits).  
  - As 16bpp in memory (unpacked/bridge expanded): **~3.0 MB** per frame.  
- For 60 FPS, memory bandwidth is significant → consider **region-of-interest**, decimation, or lower FPS unless SDRAM and careful DMA/MDMA are used.

---

## Disclaimer

Register values for **IMX296** and **TC358746** are **module/datasheet-specific**. This repo provides a *ready wiring + code scaffold* with the exact places to paste those tables. Always verify electrical and timing constraints.
