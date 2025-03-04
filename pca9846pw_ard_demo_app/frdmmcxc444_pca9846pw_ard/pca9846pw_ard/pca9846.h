/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * PCA9846_drv.h
 */

#ifndef PCA9846_H_
#define PCA9846_H_

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#include "../interfaces/sensor_io_i2c.h"
#include "../interfaces/register_io_i2c.h"
#include "issdk_hal.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
/*! @def    PCA9846_REG_SIZE_BYTE
 *  @brief  The size of Registers of PCA9846. */

#define GET_DEVICE_INFO_COMMAND			0x7C
#define SOFTWARE_RESET_COMMAND			0x0
#define SOFTWARE_RESET_KEY				0x6
#define DEVICE_INFO_SIZE_BYTES    		(3)
#define CNTRL_REG_SIZE_BYTES    		(1)
#define CNTRL_REG_RANDOM_VALUE	    	(0xAA)

#define DEV_MAN_SHIFT					(12)
#define DEV_MAN_MASK					(0xFFF)
#define DEV_PART_SHIFT					(3)
#define DEV_PART_MASK					(0x1FF)
#define DEV_REV_SHIFT					(0)
#define DEV_REV_MASK					(0x7)

#define DISABLE							(0)
#define ENABLE							(1)

#define ONE_BIT							(1)
#define ALL_BITS						(0xFF)

#define I2C_SWITCH_CHANNEL0    			(1)
#define I2C_SWITCH_CHANNEL1    			(2)
#define I2C_SWITCH_CHANNEL2    			(4)
#define I2C_SWITCH_CHANNEL3    			(8)

#define PCA9846_CHANNEL0_ADDR			0x50
#define PCA9846_CHANNEL1_ADDR			0x51
#define PCA9846_CHANNEL2_ADDR			0x52
#define PCA9846_CHANNEL3_ADDR			0x53

#define EEPROM_SIZE_BYTES    			(1)
#define EEPROM_RANDOM_ADDRESS			(0xAA)
#define EEPROM_DUMMY_DATA				(0xDD)


#define I2C_SWITCH_CHANNEL0_MASK				I2C_SWITCH_CHANNEL0
#define I2C_SWITCH_CHANNEL1_MASK				I2C_SWITCH_CHANNEL1
#define I2C_SWITCH_CHANNEL2_MASK				I2C_SWITCH_CHANNEL2
#define I2C_SWITCH_CHANNEL3_MASK				I2C_SWITCH_CHANNEL3

#define I2C_SWITCH_CHANNEL0_SHIFT				(0)
#define I2C_SWITCH_CHANNEL1_SHIFT				(1)
#define I2C_SWITCH_CHANNEL2_SHIFT				(2)
#define I2C_SWITCH_CHANNEL3_SHIFT				(3)

#define LDO1_MUX_SEL2_SHIFT				(2)
#define LDO1_MUX_SEL1_SHIFT				(1)
#define LDO1_MUX_SEL0_SHIFT				(0)

#define MUX_SEL0						(0)
#define MUX_SEL1						(1)
#define MUX_SEL2						(2)
#define MUX_SEL3						(3)
#define MUX_SEL4						(4)
#define MUX_SEL5						(5)
#define MUX_SEL6						(6)
#define MUX_SEL7						(7)

#define LDO1_0V8						MUX_SEL0
#define LDO1_1V2						MUX_SEL1
#define LDO1_1V8						MUX_SEL2
#define LDO1_2V5						MUX_SEL3
#define LDO1_3V3						MUX_SEL4
#define LDO1_3V6						MUX_SEL5

#endif /* PCA9846_H_ */
