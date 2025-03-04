/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * pca9846_drv.c
 *
 * @file pca9846_drv.c
 * @brief The pca9846_drv.c file implements the pca9846 driver interfaces.
 */

//-----------------------------------------------------------------------
// ISSDK Includes
//-----------------------------------------------------------------------
#include "../pca9846pw_ard/pca9846_drv.h"
#include "../pca9846pw_ard/pca9846pw_ard_drv.h"
#include "../pca9846pw_ard/pca9846.h"

#include "../gpio_drivers/gpio_driver.h"
#include "fsl_debug_console.h"
//-----------------------------------------------------------------------
// SDK Includes
//-----------------------------------------------------------------------
#include "pin_mux.h"
#include "clock_config.h"
#include "board.h"
#include "RTE_Device.h"
//-----------------------------------------------------------------------
// ISSDK Includes
//-----------------------------------------------------------------------
#include "issdk_hal.h"
//-----------------------------------------------------------------------
// CMSIS Includes
//-----------------------------------------------------------------------
#include "Driver_I2C.h"
#include "../gpio_drivers/Driver_GPIO.h"
//-----------------------------------------------------------------------
// Global Variables
//-----------------------------------------------------------------------

#define DUMMY_VALUE			0

ARM_DRIVER_I2C *pDriverI2C = &I2C_S_DRIVER;

pca9846_i2c_sensorhandle_t pca9846_HandleDeviceInfo;
pca9846_i2c_sensorhandle_t pca9846_HandleSwReset;
pca9846_i2c_sensorhandle_t pca9846_HandleCtrlReg;

registerreadlist_t I2C_Read_struct_Device_Info[] = {{.readFrom = PCA9846_8BIT_I2C_SLAVE_ADDR, .numBytes = DEVICE_INFO_SIZE_BYTES}, __END_READ_DATA__};
registerwritelist_t I2C_Write_struct_Software_Reset[] = {{.writeTo = DUMMY_VALUE, .value = SOFTWARE_RESET_KEY, .mask = DISABLE}, __END_WRITE_DATA__};
registerreadlist_t I2C_Read_struct_Control_Register[] = {{.readFrom = PCA9846_8BIT_I2C_SLAVE_ADDR, .numBytes = CNTRL_REG_SIZE_BYTES}, __END_READ_DATA__};
registerwritelist_t I2C_Write_struct_Control_Register[] = {{.writeTo = DUMMY_VALUE, .value = CNTRL_REG_RANDOM_VALUE, .mask = DISABLE}, __END_WRITE_DATA__};

//-----------------------------------------------------------------------
// Functions
//-----------------------------------------------------------------------

uint8_t pca9846_i2c_comm_init(pca9846_i2c_sensorhandle_t *pSensorHandle, ARM_DRIVER_I2C *pBus, uint8_t index, uint16_t sAddress)
{
	uint8_t status;
	static uint8_t comm_init = 0;
	/*! Check the input parameters. */
	if ((pSensorHandle == NULL) || (pBus == NULL)){
		return SENSOR_ERROR_INVALID_PARAM;
	}
	pSensorHandle-> deviceInfo.deviceInstance = index;
	pSensorHandle-> deviceInfo.functionParam = NULL;
	pSensorHandle-> deviceInfo.idleFunction = NULL;
	/*! Initialize the Comm. */
	pSensorHandle-> pCommDrv = pBus;
	pSensorHandle-> slaveAddress = sAddress;
	pSensorHandle-> isInitialized = true;

	if(comm_init == 0)
	{
		/*!< Initialize the I2C_S_SIGNAL_EVENT. */
		status = pDriverI2C->Initialize(I2C_S_SIGNAL_EVENT);
		if (ARM_DRIVER_OK != status){
			PRINTF("\033[31mI2C Initialization Failed\r\n");
			return -1;
		}
		/*!< Set the Power mode. */
		status = pDriverI2C->PowerControl(ARM_POWER_FULL);
		if (ARM_DRIVER_OK != status){
			PRINTF("\033[31mDriver Power Mode setting Failed\r\n");
			return -1;
		}
		/*!< Set the speed. */
		status = pDriverI2C->Control(ARM_I2C_BUS_SPEED, ARM_I2C_BUS_SPEED_FAST);
		if (ARM_DRIVER_OK != status){
			PRINTF("\033[31mDriver Control Mode setting Failed\r\n");
			return -1;
		}
		comm_init = 1;
	}
	return SENSOR_ERROR_NONE;
}

uint8_t pca9846_init(void)
{
	uint8_t status;
	status = pca9846_i2c_comm_init(&pca9846_HandleDeviceInfo, &I2C_S_DRIVER, I2C_S_DEVICE_INDEX, GET_DEVICE_INFO_COMMAND);
	status = pca9846_i2c_comm_init(&pca9846_HandleSwReset, &I2C_S_DRIVER, I2C_S_DEVICE_INDEX, SOFTWARE_RESET_COMMAND);
	status = pca9846_i2c_comm_init(&pca9846_HandleCtrlReg, &I2C_S_DRIVER, I2C_S_DEVICE_INDEX, PCA9846_7BIT_I2C_SLAVE_ADDR);
	return status;
}
uint8_t pca9846_i2c_read_without_offset(pca9846_i2c_sensorhandle_t *pSensorHandle, const registerreadlist_t *pReadList, uint8_t *pBuffer)
{
	uint8_t status;
	/*! Validate for the correct handle and register read list.*/
	if ((pSensorHandle == NULL) || (pReadList == NULL) || (pBuffer == NULL)){
		return SENSOR_ERROR_INVALID_PARAM;
	}
	/*! Check whether sensor handle is initialized before reading sensor data.*/
	if (pSensorHandle-> isInitialized != true){
		return SENSOR_ERROR_INIT;
	}
	/*! Parse through the read list and read the data one by one. */
	status = Sensor_I2C_Read_Without_Offset(pSensorHandle-> pCommDrv, & pSensorHandle-> deviceInfo, pSensorHandle-> slaveAddress, pReadList, pBuffer);
	if (ARM_DRIVER_OK != status){
		return SENSOR_ERROR_READ;
	}
	return SENSOR_ERROR_NONE;
}

uint8_t pca9846_i2c_read_with_offset(pca9846_i2c_sensorhandle_t *pSensorHandle, const registerreadlist_t *pReadList, uint8_t *pBuffer)
{
	uint8_t status;
	/*! Validate for the correct handle and register read list.*/
	if ((pSensorHandle == NULL) || (pReadList == NULL) || (pBuffer == NULL)){
		return SENSOR_ERROR_INVALID_PARAM;
	}
	/*! Check whether sensor handle is initialized before reading sensor data.*/
	if (pSensorHandle-> isInitialized != true){
		return SENSOR_ERROR_INIT;
	}
	/*! Parse through the read list and read the data one by one. */
	status = Sensor_I2C_Read(pSensorHandle-> pCommDrv, & pSensorHandle-> deviceInfo, pSensorHandle-> slaveAddress, pReadList, pBuffer);
	if (ARM_DRIVER_OK != status){
		return SENSOR_ERROR_READ;
	}
	return SENSOR_ERROR_NONE;
}

uint8_t pca9846_i2c_write(pca9846_i2c_sensorhandle_t *pSensorHandle, const registerwritelist_t *pRegWriteList)
{
	int32_t status;
	/*! Validate for the correct handle and register write list.*/
	if ((pSensorHandle == NULL) || (pRegWriteList == NULL)){
		return SENSOR_ERROR_INVALID_PARAM;
	}
	/*! Check whether sensor handle is initialized before applying configuration.*/
	if (pSensorHandle-> isInitialized != true){
		return SENSOR_ERROR_INIT;
	}
	/*! Apply the Sensor Configuration based on the Register Write List */
	status = Sensor_I2C_Write(pSensorHandle-> pCommDrv, & pSensorHandle-> deviceInfo, pSensorHandle-> slaveAddress, pRegWriteList);
	if (ARM_DRIVER_OK != status){
		return SENSOR_ERROR_WRITE;
	}
	return SENSOR_ERROR_NONE;
}

uint8_t pca9846_i2c_write_without_offset_mask(pca9846_i2c_sensorhandle_t *pSensorHandle, const registerwritelist_t *pRegWriteList)
{
	int32_t status;
	/*! Validate for the correct handle and register write list.*/
	if ((pSensorHandle == NULL) || (pRegWriteList == NULL)){
		return SENSOR_ERROR_INVALID_PARAM;
	}
	/*! Check whether sensor handle is initialized before applying configuration.*/
	if (pSensorHandle-> isInitialized != true){
		return SENSOR_ERROR_INIT;
	}
	/*! Apply the Sensor Configuration based on the Register Write List */
	status = Sensor_I2C_Write_without_offset_mask(pSensorHandle-> pCommDrv, & pSensorHandle-> deviceInfo, pSensorHandle-> slaveAddress, pRegWriteList);
	if (ARM_DRIVER_OK != status){
		return SENSOR_ERROR_WRITE;
	}
	return SENSOR_ERROR_NONE;
}
uint8_t pca9846_get_device_info(uint32_t* Reg_Data)
{
	uint8_t status;
	uint8_t I2C_Data_Buff_MCU[3] = {0, 0, 0};
	status = pca9846_i2c_read_with_offset( & pca9846_HandleDeviceInfo, I2C_Read_struct_Device_Info, (uint8_t*) & I2C_Data_Buff_MCU[0] );
	*Reg_Data = ((uint32_t) I2C_Data_Buff_MCU[0]) << 16;
	*Reg_Data = *Reg_Data | ((uint32_t) I2C_Data_Buff_MCU[1]) << 8;
	*Reg_Data = *Reg_Data | ((uint32_t) I2C_Data_Buff_MCU[2]) << 0;
	return status;
}

uint8_t pca9846_software_reset(void)
{
	uint8_t status;
	status = pca9846_i2c_write_without_offset_mask( & pca9846_HandleSwReset, I2C_Write_struct_Software_Reset );
	return status;
}

uint8_t pca9846_read_control_register(uint8_t *RegData)
{
	uint8_t status;
	status = pca9846_i2c_read_without_offset( & pca9846_HandleCtrlReg, I2C_Read_struct_Control_Register, RegData );
	return status;
}

uint8_t pca9846_write_control_register(uint8_t RegData)
{
	uint8_t status;

	I2C_Write_struct_Control_Register[0].writeTo = RegData;
	I2C_Write_struct_Control_Register[0].value = RegData;
	status = pca9846_i2c_write_without_offset_mask( & pca9846_HandleCtrlReg, I2C_Write_struct_Control_Register );
	return status;
}

uint8_t pca9846_en_dis_i2c_switch_channel(uint8_t EnableDisable, uint8_t I2C_Switch_Channel)
{
	uint8_t status;
	uint8_t RegData;
	uint8_t shift;

	if( ( EnableDisable > ENABLE ) || ( I2C_Switch_Channel > I2C_SWITCH_CHANNEL3 ) )
	{
		return SENSOR_ERROR_INVALID_PARAM;
	}

	pca9846_read_control_register( &RegData );
	switch(I2C_Switch_Channel)
	{
	case I2C_SWITCH_CHANNEL0:
		shift = I2C_SWITCH_CHANNEL0_SHIFT;
		break;
	case I2C_SWITCH_CHANNEL1:
		shift = I2C_SWITCH_CHANNEL1_SHIFT;
		break;
	case I2C_SWITCH_CHANNEL2:
		shift = I2C_SWITCH_CHANNEL2_SHIFT;
		break;
	case I2C_SWITCH_CHANNEL3:
		shift = I2C_SWITCH_CHANNEL3_SHIFT;
	default:
		break;
	}
	if ( EnableDisable == DISABLE ){
		RegData &= ~( ONE_BIT << shift );
	}
	else{
		RegData |= ( ONE_BIT << shift );
	}
	status = pca9846_write_control_register( RegData );
	return status;
}

uint8_t pca9846_check_i2c_switch_channels_status(uint8_t *ChannelStatus, uint8_t I2C_Switch_Channel)
{
	uint8_t status;
	uint8_t shift;
	uint8_t mask;
	status = pca9846_read_control_register(ChannelStatus);
	switch(I2C_Switch_Channel)
	{
	case I2C_SWITCH_CHANNEL0:
		shift = I2C_SWITCH_CHANNEL0_SHIFT;
		mask = I2C_SWITCH_CHANNEL0_MASK;
		break;
	case I2C_SWITCH_CHANNEL1:
		shift = I2C_SWITCH_CHANNEL1_SHIFT;
		mask = I2C_SWITCH_CHANNEL1_MASK;
		break;
	case I2C_SWITCH_CHANNEL2:
		shift = I2C_SWITCH_CHANNEL2_SHIFT;
		mask = I2C_SWITCH_CHANNEL2_MASK;
		break;
	case I2C_SWITCH_CHANNEL3:
		shift = I2C_SWITCH_CHANNEL3_SHIFT;
		mask = I2C_SWITCH_CHANNEL3_MASK;
		break;
	}
	if ( (*ChannelStatus & mask) >> shift ){
		*ChannelStatus = ENABLE;
	}
	else{
		*ChannelStatus = DISABLE;
	}
	return status;
}
