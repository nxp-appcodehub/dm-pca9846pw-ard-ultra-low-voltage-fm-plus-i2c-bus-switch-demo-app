/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file pca9846_drv.h
 * @brief The pca9846_drv.h file describes the pca9846 PMIC driver interface and structures.
 */

#ifndef pca9846_DRV_H_
#define pca9846_DRV_H_

/* Standard C Includes */
#include <stdint.h>

/* ISSDK Includes */
#include "../interfaces/sensor_io_i2c.h"
#include "../interfaces/register_io_i2c.h"

#include "../pca9846pw_ard/pca9846.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*!
 * @brief This defines the sensor specific information for I2C.
 */
typedef struct
{
	registerDeviceInfo_t deviceInfo;	/*!< I2C device context >!*/
	ARM_DRIVER_I2C *pCommDrv;			/*!< Pointer to the i2c driver >!*/
	bool isInitialized;					/*!< Sensor Initialization >!*/
	uint16_t slaveAddress;				/*!< slave address >!*/
}  pca9846_i2c_sensorhandle_t;

extern ARM_DRIVER_I2C *pDriverI2C;

/*******************************************************************************
 * APIs
 ******************************************************************************/
/*! @brief       The interface function to initialize i2c handle.
 *  @details     The interface function to initialize i2c handle.
 *  @param[in]   pSensorHandle  handle to the PMIC.
 *  @param[in]   pBus           pointer to the CMSIS API compatible I2C bus object.
 *  @param[in]   index          the I2C device number.
 *  @param[in]   sAddress       slave address of the device on the bus.
 *  @constraints This should be the first API to be called.
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::pca9846_i2c_comm_init() returns the status .*/
uint8_t pca9846_i2c_comm_init(pca9846_i2c_sensorhandle_t *pSensorHandle, ARM_DRIVER_I2C *pBus, uint8_t index, uint16_t sAddress);

/*! @brief       The interface function to initialize the pca9846.
 *  @details     This function initialize pca9846_i2c_comm_init for 3 i2c handles essential for the ic
 *  @param[in]   void
 *  @reeentrant  No
 *  @return      ::pca9846_init() returns the status .*/
uint8_t pca9846_init(void);

/*! @brief       The interface function to write Commands and write with offset address
 *  @details     The interface function to write Commands and write with offset address
 *  @param[in]   pSensorHandle  handle to the PMIC.
 *  @param[in]   pRegWriteList  register Write List Structure.
 *  @constraints This can be called any number of times only after pca9846_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::pca9846_i2c_write() returns the status .*/
uint8_t pca9846_i2c_write(pca9846_i2c_sensorhandle_t *pSensorHandle, const registerwritelist_t *pRegWriteList);

/*! @brief       The interface function to write Commands and write without offset address and mask
 *  @details     The interface function to write Commands and write without offset address and mask
 *  @param[in]   pSensorHandle  handle to the PMIC.
 *  @param[in]   pRegWriteList  register Write List Structure.
 *  @constraints This can be called any number of times only after pca9846_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::pca9846_i2c_write_without_offset_mask() returns the status .*/
uint8_t pca9846_i2c_write_without_offset_mask(pca9846_i2c_sensorhandle_t *pSensorHandle, const registerwritelist_t *pRegWriteList);

/*! @brief       This function is to read from the offset register
 *  @details     This function is to read from the offset register
 *  @param[in]   pSensorHandle  handle to the PMIC.
 *  @param[in]   pReadList  register Read List Structure.
 *  @param[out]  pBuffer  Data out to be stored here.
 *  @constraints This can be called any number of times only after pca9846_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::pca9846_i2c_read_with_offset() returns the status .*/
uint8_t pca9846_i2c_read_with_offset(pca9846_i2c_sensorhandle_t *pSensorHandle, const registerreadlist_t *pReadList, uint8_t *pBuffer);

/*! @brief       This function is to read the device info
 *  @details     This function is to read the device info
 *  @param[out]	 Reg_Data  			Register Data get updated in this variable.
 *  @constraints This can be called any number of times only after pca9846_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::pca9846_get_device_info() returns the status .*/
uint8_t pca9846_get_device_info(uint32_t* Reg_Data);

/*! @brief       This function is to perform software reset
 *  @details     This function is to perform software reset
 *  @param[in]   void
 *  @constraints This can be called any number of times only after pca9846_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::pca9846_software_reset() returns the status .*/
uint8_t pca9846_software_reset(void);

/*! @brief       This function is to read control register
 *  @details     This function is to read control register
 *  @param[out]	 Reg_Data  			Register Data get updated in this variable.
 *  @constraints This can be called any number of times only after pca9846_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::pca9846_read_control_register() returns the status .*/
uint8_t pca9846_read_control_register(uint8_t *RegData);

/*! @brief       This function is to write control register
 *  @details     This function is to write control register
 *  @param[in]	 Reg_Data  			Register Data to be wwritten.
 *  @constraints This can be called any number of times only after pca9846_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::pca9846_write_control_register() returns the status .*/
uint8_t pca9846_write_control_register(uint8_t RegData);

/*! @brief       This function is to enable and disable i2c switch channels
 *  @details     This function is to enable and disable i2c switch channels
 *  @param[in]	 EnableDisable
 *  @param[in]	 I2C_Channel
 *  @constraints This can be called any number of times only after pca9846_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::pca9846_en_dis_i2c_switch_channel() returns the status .*/
uint8_t pca9846_en_dis_i2c_switch_channel(uint8_t EnableDisable, uint8_t I2C_Channel);

/*! @brief       This function is to chack the i2c switch channel status.
 *  @details     This function is to chack the i2c switch channel status.
 *  @param[out]	 Status  			Status Data get updated in this variable.
 *  @param[in]	 I2C_Channel
 *  @constraints This can be called any number of times only after pca9846_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::pca9846_check_i2c_switch_channels_status() returns the status .*/
uint8_t pca9846_check_i2c_switch_channels_status(uint8_t *Status, uint8_t I2C_Channel);

#endif /* pca9846_H_ */
