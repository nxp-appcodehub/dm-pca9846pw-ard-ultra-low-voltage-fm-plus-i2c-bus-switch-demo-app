/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
/**
 * @file frdmmcxn947.h
 * @brief The frdmmcxn947.h file defines GPIO pin mappings for frdmmcxn947 board
 */

#ifndef FRDM_MCXN947_H_
#define FRDM_MCXN947_H_

#include "pin_mux.h"
#include "RTE_Device.h"
#include "gpio_driver.h"
#include "clock_config.h"
#include "board.h"
#include "register_io_i2c.h"

// I2C4 Pin Handles
extern gpioHandleKSDK_t D14_SDA;
extern gpioHandleKSDK_t D15_SCL;

// UART0 Handle
extern gpioHandleKSDK_t D0;
extern gpioHandleKSDK_t D1;

extern gpioHandleKSDK_t D2;

//GPIO Handle
extern gpioHandleKSDK_t PCA9846_LDO1_MUX_S0;
extern gpioHandleKSDK_t PCA9846_LDO1_MUX_S1;
extern gpioHandleKSDK_t PCA9846_LDO1_MUX_S2;
//extern gpioHandleKSDK_t PCA9846_SDA_SINK;
//extern gpioHandleKSDK_t PCA9846_SCL_SINK;
//GPIO Config Handle
extern gpioConfigKSDK_t gpioConfigPCA9846_LDO1_MUX_S0;
extern gpioConfigKSDK_t gpioConfigPCA9846_LDO1_MUX_S1;
extern gpioConfigKSDK_t gpioConfigPCA9846_LDO1_MUX_S2;
//extern gpioConfigKSDK_t gpioConfigPCA9846_SDA_SINK;
//extern gpioConfigKSDK_t gpioConfigPCA9846_SCL_SINK;

// Internal Peripheral Pin Definitions
extern gpioHandleKSDK_t RED_LED;
extern gpioHandleKSDK_t GREEN_LED;
extern gpioHandleKSDK_t BLUE_LED;

// I2C_S1: Pin mapping and driver information for default I2C brought to shield
#define I2C_S1_SCL_PIN      D15_SCL
#define I2C_S1_SDA_PIN      D14_SDA
#define I2C_S1_DRIVER       Driver_I2C2
#define I2C_S1_DEVICE_INDEX I2C2_INDEX
#define I2C_S1_SIGNAL_EVENT I2C2_SignalEvent_t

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

/* @brief dummy arguement to Power Mode Wait Wrapper. */
#define SMC NULL

#define I2C2 LPI2C2



/* @brief Wrapper API for Power Mode Wait (Wait for Interrupt). */
status_t SMC_SetPowerModeWait(void *arg);
/* @brief Wrapper API for Power Mode VLPR (Wait for Interrupt). */
status_t SMC_SetPowerModeVlpr(void *arg);
/* @brief Wrapper API for handling all Clock related configurations. */
void BOARD_BootClockRUN(void);
#endif /* FRDM_MCXN947_H_ */
