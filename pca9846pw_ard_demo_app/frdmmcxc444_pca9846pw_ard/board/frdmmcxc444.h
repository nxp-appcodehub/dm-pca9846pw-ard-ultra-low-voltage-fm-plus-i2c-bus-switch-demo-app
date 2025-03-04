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
#ifndef FRDM_MCXC444_H_
#define FRDM_MCXC444_H_
//
#include "pin_mux.h"
#include "RTE_Device.h"
#include "MCXC444_COMMON.h"
#include "../gpio_drivers/gpio_driver.h"
#include "../gpio_drivers/Driver_GPIO.h"
#include "clock_config.h"
#include "board.h"
#include "../interfaces/register_io_i2c.h"
//

// I2C0 Pin Handles
extern gpioHandleKSDK_t MCXC_I2C1_SDA;
extern gpioHandleKSDK_t MCXC_I2C1_SCL;

//GPIO Handle
extern gpioHandleKSDK_t PCA9846_LDO1_MUX_S0;
extern gpioHandleKSDK_t PCA9846_LDO1_MUX_S1;
extern gpioHandleKSDK_t PCA9846_LDO1_MUX_S2;

//GPIO Config Handle
extern gpioConfigKSDK_t gpioConfigPCA9846_LDO1_MUX_S0;
extern gpioConfigKSDK_t gpioConfigPCA9846_LDO1_MUX_S1;
extern gpioConfigKSDK_t gpioConfigPCA9846_LDO1_MUX_S2;

// I2C_S1: Pin mapping and driver information for default I2C brought to shield
#define I2C_S1_SCL_PIN      I2C1_SCL
#define I2C_S1_SDA_PIN      I2C1_SDA
#define I2C_S1_DRIVER       Driver_I2C1
#define I2C_S1_DEVICE_INDEX I2C1_INDEX
#define I2C_S1_SIGNAL_EVENT I2C1_SignalEvent_t


#endif
