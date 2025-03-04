/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * pca9846_drv.c
 *
 * @file pca9846_drv.c
 * @brief The pca9846_drv.c file implements the PCA9846 driver interfaces.
 */

//-----------------------------------------------------------------------
// ISSDK Includes
//-----------------------------------------------------------------------
#include "../gpio_drivers/gpio_driver.h"
//-----------------------------------------------------------------------
// SDK Includes
//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
// ISSDK Includes
//-----------------------------------------------------------------------

//-----------------------------------------------------------------------
// CMSIS Includes
//-----------------------------------------------------------------------
#include "../gpio_drivers/Driver_GPIO.h"

#include "../pca9846pw_ard/pca9846pw_ard_drv.h"
#include "../pca9846pw_ard/pca9846_drv.h"
#include "../pca9846pw_ard/pca9846.h"
//-----------------------------------------------------------------------
// Global Variables
//-----------------------------------------------------------------------
GENERIC_DRIVER_GPIO *pGpioDriver = &Driver_GPIO_KSDK;
pca9846pw_ard_config 	pca9846pw_ard_config0;
pca9846_i2c_sensorhandle_t pca9846_PW_ARD_HandleChannel0;
pca9846_i2c_sensorhandle_t pca9846_PW_ARD_HandleChannel1;
pca9846_i2c_sensorhandle_t pca9846_PW_ARD_HandleChannel2;
pca9846_i2c_sensorhandle_t pca9846_PW_ARD_HandleChannel3;
registerwritelist_t I2C_Write_struct_EEPROM_Data[] = {{.writeTo = EEPROM_RANDOM_ADDRESS, .value = EEPROM_DUMMY_DATA, .mask = DISABLE}, __END_WRITE_DATA__};
registerreadlist_t I2C_Read_struct_EEPROM_Data[] = {{.readFrom = EEPROM_RANDOM_ADDRESS, .numBytes = EEPROM_SIZE_BYTES}, __END_READ_DATA__};
uint8_t arr_random_addr[16] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
uint8_t arr_random_data[16] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
//-----------------------------------------------------------------------
// Functions
//-----------------------------------------------------------------------
uint8_t pca9846pw_ard_board_init(void)
{
	uint8_t status;
	status = pca9846_i2c_comm_init(&pca9846_PW_ARD_HandleChannel0, &I2C_S_DRIVER, I2C_S_DEVICE_INDEX, PCA9846_CHANNEL0_ADDR);
	status = pca9846_i2c_comm_init(&pca9846_PW_ARD_HandleChannel1, &I2C_S_DRIVER, I2C_S_DEVICE_INDEX, PCA9846_CHANNEL1_ADDR);
	status = pca9846_i2c_comm_init(&pca9846_PW_ARD_HandleChannel2, &I2C_S_DRIVER, I2C_S_DEVICE_INDEX, PCA9846_CHANNEL2_ADDR);
	status = pca9846_i2c_comm_init(&pca9846_PW_ARD_HandleChannel3, &I2C_S_DRIVER, I2C_S_DEVICE_INDEX, PCA9846_CHANNEL3_ADDR);

	pGpioDriver->pin_init(&PCA9846_LDO1_MUX_S0, GPIO_DIRECTION_OUT, &gpioConfigPCA9846_LDO1_MUX_S0, NULL, NULL);
	pGpioDriver->pin_init(&PCA9846_LDO1_MUX_S1, GPIO_DIRECTION_OUT, &gpioConfigPCA9846_LDO1_MUX_S1, NULL, NULL);
	pGpioDriver->pin_init(&PCA9846_LDO1_MUX_S2, GPIO_DIRECTION_OUT, &gpioConfigPCA9846_LDO1_MUX_S2, NULL, NULL);
	return status;
}


uint8_t pca9846pw_ard_board_config(pca9846pw_ard_config cfg)
{
	uint8_t status;
	if(cfg.vdd1 >LDO1_3V6){
		return SENSOR_ERROR_INVALID_PARAM;
	}
	uint8_t ldo1_muxs0 = (cfg.vdd1 >> LDO1_MUX_SEL0_SHIFT)&ONE_BIT;
	uint8_t ldo1_muxs1 = (cfg.vdd1 >> LDO1_MUX_SEL1_SHIFT)&ONE_BIT;
	uint8_t ldo1_muxs2 = (cfg.vdd1 >> LDO1_MUX_SEL2_SHIFT)&ONE_BIT;
	pGpioDriver->write_pin(&PCA9846_LDO1_MUX_S0, ldo1_muxs0);
	pGpioDriver->write_pin(&PCA9846_LDO1_MUX_S1, ldo1_muxs1);
	pGpioDriver->write_pin(&PCA9846_LDO1_MUX_S2, ldo1_muxs2);
	uint8_t ldo1_muxs0_read = pGpioDriver->read_pin(&PCA9846_LDO1_MUX_S0);
	uint8_t ldo1_muxs1_read = pGpioDriver->read_pin(&PCA9846_LDO1_MUX_S1);
	uint8_t ldo1_muxs2_read = pGpioDriver->read_pin(&PCA9846_LDO1_MUX_S2);
	if( (ldo1_muxs0 != ldo1_muxs0_read) || (ldo1_muxs1 != ldo1_muxs1_read) || (ldo1_muxs2 != ldo1_muxs2_read) )
	{
		return SENSOR_ERROR_WRITE;
	}
	status = pca9846_write_control_register(cfg.ctrl_reg.reg_byte);
	return status;
}

uint8_t pca9846pw_ard_set_vdd1(uint8_t vdd1)
{
	if(vdd1 >LDO1_3V6){
		return SENSOR_ERROR_INVALID_PARAM;
	}
	uint8_t ldo1_muxs0 = (vdd1 >> LDO1_MUX_SEL0_SHIFT)&ONE_BIT;
	uint8_t ldo1_muxs1 = (vdd1 >> LDO1_MUX_SEL1_SHIFT)&ONE_BIT;
	uint8_t ldo1_muxs2 = (vdd1 >> LDO1_MUX_SEL2_SHIFT)&ONE_BIT;
	pGpioDriver->write_pin(&PCA9846_LDO1_MUX_S0, ldo1_muxs0);
	pGpioDriver->write_pin(&PCA9846_LDO1_MUX_S1, ldo1_muxs1);
	pGpioDriver->write_pin(&PCA9846_LDO1_MUX_S2, ldo1_muxs2);
	uint8_t ldo1_muxs0_read = pGpioDriver->read_pin(&PCA9846_LDO1_MUX_S0);
	uint8_t ldo1_muxs1_read = pGpioDriver->read_pin(&PCA9846_LDO1_MUX_S1);
	uint8_t ldo1_muxs2_read = pGpioDriver->read_pin(&PCA9846_LDO1_MUX_S2);
	if( (ldo1_muxs0 != ldo1_muxs0_read) || (ldo1_muxs1 != ldo1_muxs1_read) || (ldo1_muxs2 != ldo1_muxs2_read) )
	{
		return SENSOR_ERROR_WRITE;
	}
	return SENSOR_ERROR_NONE;
}

uint8_t pca9846pw_ard_Write_Data_EEPROMs(uint8_t EEPROM_Channel, uint8_t Address, uint8_t Data)
{
	uint8_t status;
	I2C_Write_struct_EEPROM_Data[0].writeTo = Address;
	I2C_Write_struct_EEPROM_Data[0].value = Data;
	switch(EEPROM_Channel)
	{
	case EEPROM_1V8:
		status = pca9846_i2c_write( &pca9846_PW_ARD_HandleChannel0, I2C_Write_struct_EEPROM_Data );
		return status;
	case EEPROM_2V5:
		status = pca9846_i2c_write( &pca9846_PW_ARD_HandleChannel1, I2C_Write_struct_EEPROM_Data );
		return status;
	case EEPROM_3V3:
		status = pca9846_i2c_write( &pca9846_PW_ARD_HandleChannel2, I2C_Write_struct_EEPROM_Data );
		return status;
	case EEPROM_3V6:
		status = pca9846_i2c_write( &pca9846_PW_ARD_HandleChannel3, I2C_Write_struct_EEPROM_Data );
		return status;
	default:
		return SENSOR_ERROR_INVALID_PARAM;
	}
}

uint8_t pca9846pw_ard_Read_Data_I2C_EEPROMs(uint8_t EEPROM_Channel, uint8_t Address, uint8_t* Data)
{
	uint8_t status;
	I2C_Read_struct_EEPROM_Data[0].readFrom = Address;
	switch(EEPROM_Channel)
	{
	case EEPROM_1V8:
		status = pca9846_i2c_read_with_offset( &pca9846_PW_ARD_HandleChannel0, I2C_Read_struct_EEPROM_Data, Data );
		return status;
	case EEPROM_2V5:
		status = pca9846_i2c_read_with_offset( &pca9846_PW_ARD_HandleChannel1, I2C_Read_struct_EEPROM_Data, Data );
		return status;
	case EEPROM_3V3:
		status = pca9846_i2c_read_with_offset( &pca9846_PW_ARD_HandleChannel2, I2C_Read_struct_EEPROM_Data, Data );
		return status;
	case EEPROM_3V6:
		status = pca9846_i2c_read_with_offset( &pca9846_PW_ARD_HandleChannel3, I2C_Read_struct_EEPROM_Data, Data );
		return status;
	default:
		return SENSOR_ERROR_INVALID_PARAM;
	}
}
