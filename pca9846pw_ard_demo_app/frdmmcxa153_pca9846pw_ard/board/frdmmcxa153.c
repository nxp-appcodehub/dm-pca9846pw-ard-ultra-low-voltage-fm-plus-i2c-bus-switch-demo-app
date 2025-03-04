/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file frdmmcxa153.c
 * @brief The frdmmcxa153.c file defines GPIO pins and I2C CMSIS utilities for frdmmcxa153 board.
 */

#include <frdmmcxa153.h>

// I2C0 Pin Handles
gpioHandleKSDK_t I2C0_SCL = {.base = GPIO1, .pinNumber = 9, .mask = 1 << (9), .clockName = kCLOCK_GateGPIO1, .portNumber = 1};
gpioHandleKSDK_t I2C0_SDA = {.base = GPIO1, .pinNumber = 8, .mask = 1 << (8), .clockName = kCLOCK_GateGPIO1, .portNumber = 1};
//GPIO Pin Handles
gpioHandleKSDK_t PCA9846_LDO1_MUX_S0 = {.base = GPIO1, .pinNumber = 4, .mask = 1 << (4), .clockName = kCLOCK_GateGPIO1, .portNumber = 1};
gpioHandleKSDK_t PCA9846_LDO1_MUX_S1 = {.base = GPIO1, .pinNumber = 5, .mask = 1 << (5), .clockName = kCLOCK_GateGPIO1, .portNumber = 1};
gpioHandleKSDK_t PCA9846_LDO1_MUX_S2 = {.base = GPIO2, .pinNumber = 4, .mask = 1 << (4), .clockName = kCLOCK_GateGPIO2, .portNumber = 2};
//GPIO Pin Configs
gpioConfigKSDK_t gpioConfigPCA9846_LDO1_MUX_S0 = {.pinConfig = {kGPIO_DigitalOutput, 0}, .portPinConfig = {0}};
gpioConfigKSDK_t gpioConfigPCA9846_LDO1_MUX_S1 = {.pinConfig = {kGPIO_DigitalOutput, 0}, .portPinConfig = {0}};
gpioConfigKSDK_t gpioConfigPCA9846_LDO1_MUX_S2 = {.pinConfig = {kGPIO_DigitalOutput, 0}, .portPinConfig = {0}};


/*!
 * @brief Configures the system to WAIT power mode.
 *        API name used from Kinetis family to maintain compatibility.
 *
 * @param Power peripheral base address (dummy).
 * @return Configuration error code.
 */
status_t SMC_SetPowerModeWait(void *arg)
{
    // POWER_EnterSleep();

    return kStatus_Success;
}

/*!
 * @brief Configures the system to VLPR power mode.
 *        API name used from Kinetis family to maintain compatibility.
 *
 * @param Power peripheral base address (dummy).
 * @return Configuration error code.
 */
status_t SMC_SetPowerModeVlpr(void *arg)
{
    // POWER_EnterSleep();

    return kStatus_Success;
}

/*! @brief       Determines the Clock Frequency feature.
 *  @details     The Clock Frequecny computation API required by fsl_uart_cmsis.c.
 *  @param[in]   void
 *  @Constraints None
 *  @Reentrant   Yes
 *  @return      uint32_t Returns the clock frequency .
 */
uint32_t LPUART0_GetFreq(void)
{
    return CLOCK_GetLpuartClkFreq(0u);
}

/*! @brief       Determines the Clock Frequency feature.
 *  @details     The Clock Frequecny computation API required by fsl_i2c_cmsis.c.
 *  @param[in]   void
 *  @Constraints None
 *  @Reentrant   Yes
 *  @return      uint32_t Returns the clock frequency .
 */
uint32_t LPI2C0_GetFreq(void)
{
    /* Attach peripheral clock */
    CLOCK_SetClockDiv(kCLOCK_DivLPI2C0, 1u);
    CLOCK_AttachClk(kFRO12M_to_LPI2C0);

    return CLOCK_GetLpi2cClkFreq();
}
