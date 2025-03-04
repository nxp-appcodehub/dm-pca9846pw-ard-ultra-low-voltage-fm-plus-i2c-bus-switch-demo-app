/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file frdmmcxa153.c
 * @brief The frdmmcxa153.c file defines GPIO pins and I2C CMSIS utilities for frdmmcxa153 board.
 */
#include "frdmmcxc444.h"
// I2C1 Pin Handles
//gpioHandleKSDK_t I2C1_SDA = {.base=GPIOE,.portBase = PORTE, .pinNumber = 0, .mask = 1 << (0), .clockName = kCLOCK_PortE, .portNumber = PORTE_NUM };
//gpioHandleKSDK_t I2C1_SCL = {.base=GPIOE,.portBase = PORTE, .pinNumber = 1, .mask = 1 << (1), .clockName = kCLOCK_PortE, .portNumber = PORTE_NUM };

gpioHandleKSDK_t I2C1_SCL = {.base=GPIOC,.portBase = PORTC, .pinNumber = 1, .mask = 1 << (1), .clockName = kCLOCK_PortC, .portNumber = PORTC_NUM };
gpioHandleKSDK_t I2C1_SDA = {.base=GPIOC,.portBase = PORTC, .pinNumber = 2, .mask = 1 << (2), .clockName = kCLOCK_PortC, .portNumber = PORTC_NUM };

//GPIO Pin Handles
gpioHandleKSDK_t PCA9846_LDO1_MUX_S0 = {.base = GPIOA, .portBase = PORTA, .pinNumber = 12, .mask = 1 << (12), .clockName = kCLOCK_PortA, .portNumber = PORTA_NUM };
gpioHandleKSDK_t PCA9846_LDO1_MUX_S1 = {.base = GPIOA, .portBase = PORTA, .pinNumber = 4, .mask = 1 << (4), .clockName = kCLOCK_PortA, .portNumber = PORTA_NUM };
gpioHandleKSDK_t PCA9846_LDO1_MUX_S2 = {.base = GPIOA, .portBase = PORTA, .pinNumber = 5, .mask = 1 << (5), .clockName = kCLOCK_PortA, .portNumber = PORTA_NUM };
//GPIO Pin Configs
gpioConfigKSDK_t gpioConfigPCA9846_LDO1_MUX_S0 = {.pinConfig = {kGPIO_DigitalOutput, 0}, .portPinConfig = {0}};
gpioConfigKSDK_t gpioConfigPCA9846_LDO1_MUX_S1 = {.pinConfig = {kGPIO_DigitalOutput, 0}, .portPinConfig = {0}};
gpioConfigKSDK_t gpioConfigPCA9846_LDO1_MUX_S2 = {.pinConfig = {kGPIO_DigitalOutput, 0}, .portPinConfig = {0}};
