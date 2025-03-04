/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
/**
 * @file frdmMCXA153.h
 * @brief The frdmMCXA153.h file defines GPIO pin mappings for frdmMCXA153 board
 */
/*******************************************************************************
 * Definitions
 ******************************************************************************/
#if (RTE_I2C0_DMA_EN)
#define EXAMPLE_DMA_BASEADDR (DMA0)
#define EXAMPLE_DMA_CLOCK    kCLOCK_GateDMA
#endif

//-----------------------------------------------------------------------
// Macros
//-----------------------------------------------------------------------

#ifndef FRDM_MCXA153_H_
#define FRDM_MCXA153_H_

/* @brief dummy arguement to Power Mode Wait Wrapper. */
#define SMC NULL
#define I2C0 LPI2C0

#include "pin_mux.h"
#include "RTE_Device.h"
#include "gpio_driver.h"
#include "clock_config.h"
#include "board.h"
#include "register_io_i2c.h"

// I2C0 Pin Handles
extern gpioHandleKSDK_t I2C0_SCL;
extern gpioHandleKSDK_t I2C0_SDA;

//GPIO Handle
extern gpioHandleKSDK_t PCA9846_LDO1_MUX_S0;
extern gpioHandleKSDK_t PCA9846_LDO1_MUX_S1;
extern gpioHandleKSDK_t PCA9846_LDO1_MUX_S2;

//GPIO Config Handle
extern gpioConfigKSDK_t gpioConfigPCA9846_LDO1_MUX_S0;
extern gpioConfigKSDK_t gpioConfigPCA9846_LDO1_MUX_S1;
extern gpioConfigKSDK_t gpioConfigPCA9846_LDO1_MUX_S2;

// UART0 Handle
extern gpioHandleKSDK_t D0;
extern gpioHandleKSDK_t D1;
extern gpioHandleKSDK_t D2;

// LPCXpresso54114 Internal Peripheral Pin Definitions

// I2C_S1: Pin mapping and driver information for default I2C brought to shield
#define I2C_S1_SCL_PIN      I2C0_SCL
#define I2C_S1_SDA_PIN      I2C0_SDA
#define I2C_S1_DRIVER       Driver_I2C0
#define I2C_S1_DEVICE_INDEX I2C0_INDEX
#define I2C_S1_SIGNAL_EVENT	I2C0_SignalEvent_t

// UART: Driver information for default UART to communicate with HOST PC.
#define HOST_S_DRIVER       Driver_USART0
#define HOST_S_SIGNAL_EVENT HOST_SignalEvent_t
#define HOST_B_DRIVER       Driver_USART1
#define HOST_B_SIGNAL_EVENT HOST_SignalEvent_t

/* @brief  Ask use input to resume after specified samples have been processed. */
#define ASK_USER_TO_RESUME(x)                                                          \
    static bool askResume            = true;                                           \
    static uint16_t samplesToProcess = x - 1;                                          \
    if (askResume && !samplesToProcess--)                                              \
    {                                                                                  \
        PRINTF("\r\n Specified samples processed, press any key to continue... \r\n"); \
        GETCHAR();                                                                     \
        askResume = false;                                                             \
    }



/* @brief Kinetis style Wrapper API for Power Mode Wait (Wait for Interrupt). */
status_t SMC_SetPowerModeWait(void *arg);
/* @brief Kinetis style Wrapper API for Power Mode VLPR (Wait for Interrupt). */
status_t SMC_SetPowerModeVlpr(void *arg);
/* @brief Kinetis style Wrapper API for handling all Clock related configurations. */
void BOARD_BootClockRUN(void);
#endif /* FRDM_MCXA153_H_ */
