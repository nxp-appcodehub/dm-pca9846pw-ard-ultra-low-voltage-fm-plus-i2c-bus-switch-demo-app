/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file PCA9846_drv.h
 * @brief The pca9846pw_ard_drv.h file describes the PCA9846 PMIC driver interface and structures.
 */

#ifndef PCA9846PW_ARD_DRV_H_
#define PCA9846PW_ARD_DRV_H_
typedef struct pca9846_ctrl
{
	uint8_t en_channel0 : 1;
	uint8_t en_channel1 : 1;
	uint8_t en_channel2 : 1;
	uint8_t en_channel3 : 1;
	uint8_t unused_bits : 4;
}pca9846_ctrl;

typedef union pca9846_ctrl_reg
{
	pca9846_ctrl reg_bits;
	uint8_t	reg_byte;
}pca9846_ctrl_reg;

typedef struct pca9846pw_ard_config
{
	pca9846_ctrl_reg ctrl_reg;
	uint8_t vdd1;
}pca9846pw_ard_config;
/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define EEPROM_1V8						I2C_SWITCH_CHANNEL0
#define EEPROM_2V5						I2C_SWITCH_CHANNEL1
#define EEPROM_3V3						I2C_SWITCH_CHANNEL2
#define EEPROM_3V6						I2C_SWITCH_CHANNEL3

#define ADDR_ARR_SIZE					16
#define DATA_ARR_SIZE					ADDR_ARR_SIZE

extern uint8_t arr_random_addr[ADDR_ARR_SIZE];
extern uint8_t arr_random_data[DATA_ARR_SIZE];
/*******************************************************************************
 * APIs
 ******************************************************************************/

/*! @brief       The interface function to initialize the pca9846pw_ard.
 *  @details     This function initialize pca9846_i2c_comm_init for 3 i2c handles essential for the board
 *  @param[in]   void
 *  @constraints This can be called any number of times only after pca9846_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No

 *  @return      ::pca9846pw_ard_board_init() returns the status .*/
uint8_t pca9846pw_ard_board_init(void);

/*! @brief       This function is to set vdd1 on board
 *  @details     This function is to set vdd1 on board
 *  @param[out]	 vdd1
 *  @constraints This can be called any number of times only after pca9846_i2c_comm_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::pca9846pw_ard_set_vdd1() returns the status .*/
uint8_t pca9846pw_ard_set_vdd1(uint8_t vdd1);

/*! @brief       This function is to configure board in one shot
 *  @details     This function sets vdd1 as well as initialize channles in single shot
 *  @param[in]	 cfg
 *  @constraints This can be called any number of times only after pca9846_i2c_comm_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::pca9846pw_ard_board_config() returns the status .*/
uint8_t pca9846pw_ard_board_config(pca9846pw_ard_config cfg);

/*! @brief       This function is to write EEPROM Slaves single byte
 *  @details     This function is to write EEPROM Slaves single byte
 *  @param[in]	 EEPROM_Channel
 *  @param[in]	 Address
 *  @param[in]	 Data
 *  @constraints This can be called any number of times only after pca9846_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::pca9846_write_control_register() returns the status .*/
uint8_t pca9846pw_ard_Write_Data_EEPROMs(uint8_t EEPROM_Channel, uint8_t Address, uint8_t Data);

/*! @brief       This function is to read EEPROM Slaves single byte
 *  @details     This function is to read EEPROM Slaves single byte
 *  @param[in]	 EEPROM_Channel
 *  @param[in]	 Address
 *  @param[out]	 Data
 *  @constraints This can be called any number of times only after pca9846_init().
 *               Application has to ensure that previous instances of these APIs have exited before invocation.
 *  @reeentrant  No
 *  @return      ::pca9846_read_control_register() returns the status .*/
uint8_t pca9846pw_ard_Read_Data_I2C_EEPROMs(uint8_t EEPROM_Channel, uint8_t Address, uint8_t* Data);
#endif /* PCA9846_H_ */
