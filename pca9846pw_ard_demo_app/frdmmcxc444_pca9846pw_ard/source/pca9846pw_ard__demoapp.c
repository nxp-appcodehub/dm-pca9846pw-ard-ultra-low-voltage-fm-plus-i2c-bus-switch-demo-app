/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/**
 * @file pca9846pw_ard__demoapp.c
 * @brief The PCA9846-evb_demoapp.c file implements the ISSDK pca9846pw_ard__demoapp
 *        driver example demonstration with interrupt mode.
 */

//-----------------------------------------------------------------------
// SDK Includes
//-----------------------------------------------------------------------
#include "pin_mux.h"
#include "clock_config.h"
#include "board.h"
#include "fsl_debug_console.h"
#include "RTE_Device.h"
#include "stdio.h"
#include "frdmmcxc444.h"
//-----------------------------------------------------------------------
// ISSDK Includes
//-----------------------------------------------------------------------
#include "issdk_hal.h"
#include "../gpio_drivers/gpio_driver.h"

//-----------------------------------------------------------------------
// CMSIS Includes
//-----------------------------------------------------------------------
#include "Driver_I2C.h"
#include "../gpio_drivers/Driver_GPIO.h"

#include "../pca9846pw_ard/pca9846.h"
#include "../pca9846pw_ard/pca9846_drv.h"
#include "../pca9846pw_ard/pca9846pw_ard_drv.h"
/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define EXAMPLE_I2C_DMAMUX_BASEADDR DMAMUX0
#define EXAMPLE_I2C_DMA_BASEADDR    DMA0

#define TEST_PASS					0
//-----------------------------------------------------------------------
// Global Variables
//-----------------------------------------------------------------------
uint8_t status;
int32_t scanf_input;
/*******************************************************************************
 * Prototypes
 ******************************************************************************/
//-----------------------------------------------------------------------
// Functions
//-----------------------------------------------------------------------
static void press_enter(void)
{
	uint8_t dummy;
	PRINTF("\r\n\033[33m Press ENTER\r\n\r\n");
	do
	{
		dummy = GETCHAR();
	} while(dummy != 13);
}

static void status_check(void)
{
	if(status != SENSOR_ERROR_NONE){
		PRINTF("\033[31m  SENSOR_ERROR_");
		switch (status)
		{
		case SENSOR_ERROR_INVALID_PARAM:
			PRINTF("INVALID_PARAM\r\n\r\n");
			return;
		case SENSOR_ERROR_BAD_ADDRESS:
			PRINTF("BAD_ADDRESS\r\n\r\n");
			return;
		case SENSOR_ERROR_INIT:
			PRINTF("INIT\r\n\r\n");
			return;
		case SENSOR_ERROR_WRITE:
			PRINTF("WRITE\r\n\r\n");
			return;
		case SENSOR_ERROR_READ:
			PRINTF("READ\r\n\r\n");
			return;
		}
	}
}

static void pca9846_check_device_info(void)
{
	uint32_t device_info;
	uint32_t device_manu_id;
	uint32_t device_part_id;
	uint32_t device_rivision;
	PRINTF("\033[36m DEVICE INFORMATIONS\r\n\r\n");
	status = pca9846_get_device_info(&device_info);
	status_check();
	if(status!=SENSOR_ERROR_NONE)return;
	device_manu_id = (device_info >> DEV_MAN_SHIFT) & DEV_MAN_MASK;
	PRINTF("\033[32m Device Manufacturer ID = %d\r\n\r\n",device_manu_id);
	device_part_id = (device_info >> DEV_PART_SHIFT) & DEV_PART_MASK;
	PRINTF("\033[32m Device Part ID = %d\r\n\r\n",device_part_id);
	device_rivision = (device_info >> DEV_REV_SHIFT) & DEV_REV_MASK;
	PRINTF("\033[32m Device Revision = %d\r\n\r\n",device_rivision);
	press_enter();
}

static void pca9846_sw_reset_call(void)
{
	PRINTF("\033[36m SOFTWARE RESET CALL\r\n\r\n");
	status = pca9846_software_reset();
	status_check();
	if(status!=SENSOR_ERROR_NONE)return;
	PRINTF("\033[32m SOFTWARE RESET SUCCESS\r\n\r\n");
	press_enter();
}

static void pca9846pw_ard_set_vdd1_from_main(void)
{
	PRINTF("\033[36m SET VDD1 ON-BOARD\r\n\r\n");
	PRINTF(" \033[33m1\033[36m 0V8\r\n\r\n");
	PRINTF(" \033[33m2\033[36m LDO1_1V2\r\n\r\n");
	PRINTF(" \033[33m3\033[36m LDO1_1V8\r\n\r\n");
	PRINTF(" \033[33m4\033[36m LDO1_2V5\r\n\r\n");
	PRINTF(" \033[33m5\033[36m LDO1_3V3\r\n\r\n");
	PRINTF(" \033[33m6\033[36m LDO1_3V6\r\n\r\n");
	PRINTF(" \033[33mHint: Type your choice 1, 2, 3, 4, 5, or 6 then press ENTER\r\n\r\n");
	SCANF("%d", &scanf_input);
	switch (scanf_input)
	{
	case 1:
		status = pca9846pw_ard_set_vdd1(LDO1_0V8);
		status_check();
		if(status!=SENSOR_ERROR_NONE)return;
		PRINTF("\033[32m VDD = 0V8\r\n\r\n");
		break;
	case 2:
		status = pca9846pw_ard_set_vdd1(LDO1_1V2);
		status_check();
		if(status!=SENSOR_ERROR_NONE)return;
		PRINTF("\033[32m VDD = LDO1_1V2\r\n\r\n");
		break;
	case 3:
		status = pca9846pw_ard_set_vdd1(LDO1_1V8);
		status_check();
		if(status!=SENSOR_ERROR_NONE)return;
		PRINTF("\033[32m VDD = LDO1_1V8\r\n\r\n");
		break;
	case 4:
		status = pca9846pw_ard_set_vdd1(LDO1_2V5);
		if(status!=SENSOR_ERROR_NONE)return;
		PRINTF("\033[32m VDD = LDO1_2V5\r\n\r\n");
		break;
	case 5:
		status = pca9846pw_ard_set_vdd1(LDO1_3V3);
		if(status!=SENSOR_ERROR_NONE)return;
		PRINTF("\033[32m VDD = LDO1_3V3\r\n\r\n");
		break;
	case 6:
		status = pca9846pw_ard_set_vdd1(LDO1_3V6);
		if(status!=SENSOR_ERROR_NONE)return;
		PRINTF("\033[32m VDD = LDO1_3V6\r\n\r\n");
		break;
	default:
		PRINTF("\033[31m Invalid input\r\n\r\n");
		break;
	}
	status_check();
	press_enter();
}

static void pca9846_enable_i2c_switch_channels(void)
{
	do
	{
		PRINTF("\033[36m ENABLE I2C SWITCH CHANNELS\r\n\r\n");
		PRINTF(" \033[33m1\033[36m Enable All Channels\r\n\r\n");
		PRINTF(" \033[33m2\033[36m Enable Channel 0\r\n\r\n");
		PRINTF(" \033[33m3\033[36m Enable Channel 1\r\n\r\n");
		PRINTF(" \033[33m4\033[36m Enable Channel 2\r\n\r\n");
		PRINTF(" \033[33m5\033[36m Enable Channel 3\r\n\r\n");
		PRINTF(" \033[33m0\033[36m Exit\r\n\r\n");
		PRINTF(" \033[33mHint: Type your choice 1, 2, 3, 4, 5, or 0 then press ENTER\r\n\r\n");
		SCANF("%d", &scanf_input);
		switch (scanf_input)
		{
		case 1:
			PRINTF("\033[33m    Enable All Channels\r\n");
			status = pca9846_en_dis_i2c_switch_channel(ENABLE, I2C_SWITCH_CHANNEL0);
			PRINTF("\033[37m    Enabling channel 0...\r\n");
			status_check();
			if(status!=SENSOR_ERROR_NONE)return;
			status = pca9846_en_dis_i2c_switch_channel(ENABLE, I2C_SWITCH_CHANNEL1);
			PRINTF("\033[37m    Enabling channel 1...\r\n");
			status_check();
			if(status!=SENSOR_ERROR_NONE)return;
			status = pca9846_en_dis_i2c_switch_channel(ENABLE, I2C_SWITCH_CHANNEL2);
			PRINTF("\033[37m    Enabling channel 2...\r\n");
			status_check();
			if(status!=SENSOR_ERROR_NONE)return;
			status = pca9846_en_dis_i2c_switch_channel(ENABLE, I2C_SWITCH_CHANNEL3);
			PRINTF("\033[37m    Enabling channel 3...\r\n");
			status_check();
			if(status!=SENSOR_ERROR_NONE)return;
			PRINTF("\033[32m    All Channels Enabled\r\n\r\n");
			break;
		case 2:
			status = pca9846_en_dis_i2c_switch_channel(ENABLE, I2C_SWITCH_CHANNEL0);
			status_check();
			if(status!=SENSOR_ERROR_NONE)return;
			PRINTF("\033[32m Channel 0 Enabled\r\n\r\n");
			break;
		case 3:
			status = pca9846_en_dis_i2c_switch_channel(ENABLE, I2C_SWITCH_CHANNEL1);
			status_check();
			if(status!=SENSOR_ERROR_NONE)return;
			PRINTF("\033[32m Channel 1 Enabled\r\n\r\n");
			break;
		case 4:
			status = pca9846_en_dis_i2c_switch_channel(ENABLE, I2C_SWITCH_CHANNEL2);
			status_check();
			if(status!=SENSOR_ERROR_NONE)return;
			PRINTF("\033[32m Channel 2 Enabled\r\n\r\n");
			break;
		case 5:
			status = pca9846_en_dis_i2c_switch_channel(ENABLE, I2C_SWITCH_CHANNEL3);
			status_check();
			if(status!=SENSOR_ERROR_NONE)return;
			PRINTF("\033[32m Channel 3 Enabled\r\n\r\n");
			break;
		case 0:
			PRINTF("\033[31m Exited...\r\n\r\n");
			break;
		default:
			PRINTF("\033[31m Invalid input...Exited...\r\n\r\n");
			break;
		}
		status_check();
		press_enter();
	}while(scanf_input!=0);
}

static void pca9846_disable_i2c_switch_channels(void)
{
	do
	{
		PRINTF("\033[36m DISABLE I2C SWITCH CHANNELS\r\n\r\n");
		PRINTF(" \033[33m1\033[36m Disable All Channels\r\n\r\n");
		PRINTF(" \033[33m2\033[36m Disable Channel 0\r\n\r\n");
		PRINTF(" \033[33m3\033[36m Disable Channel 1\r\n\r\n");
		PRINTF(" \033[33m4\033[36m Disable Channel 2\r\n\r\n");
		PRINTF(" \033[33m5\033[36m Disable Channel 3\r\n\r\n");
		PRINTF(" \033[33m0\033[36m Exit\r\n\r\n");
		PRINTF(" \033[33mHint: Type your choice 1, 2, 3, 4, 5, or 0 then press ENTER\r\n\r\n");
		SCANF("%d", &scanf_input);
		switch (scanf_input)
		{
		case 1:
			PRINTF("\033[33m    Disable All Channels\r\n");
			status = pca9846_en_dis_i2c_switch_channel(DISABLE, I2C_SWITCH_CHANNEL0);
			PRINTF("\033[37m    Disabling channel 0...\r\n");
			status_check();
			if(status!=SENSOR_ERROR_NONE)return;
			status = pca9846_en_dis_i2c_switch_channel(DISABLE, I2C_SWITCH_CHANNEL1);
			PRINTF("\033[37m    Disabling channel 1...\r\n");
			status_check();
			if(status!=SENSOR_ERROR_NONE)return;
			status = pca9846_en_dis_i2c_switch_channel(DISABLE, I2C_SWITCH_CHANNEL2);
			PRINTF("\033[37m    Disabling channel 2...\r\n");
			status_check();
			if(status!=SENSOR_ERROR_NONE)return;
			status = pca9846_en_dis_i2c_switch_channel(DISABLE, I2C_SWITCH_CHANNEL3);
			PRINTF("\033[37m    Disabling channel 3...\r\n");
			status_check();
			if(status!=SENSOR_ERROR_NONE)return;
			PRINTF("\033[32m    All Channels Disabled\r\n\r\n");
			break;
		case 2:
			status = pca9846_en_dis_i2c_switch_channel(DISABLE, I2C_SWITCH_CHANNEL0);
			status_check();
			if(status!=SENSOR_ERROR_NONE)return;
			PRINTF("\033[32m Channel 0 Disabled\r\n\r\n");
			break;
		case 3:
			status = pca9846_en_dis_i2c_switch_channel(DISABLE, I2C_SWITCH_CHANNEL1);
			status_check();
			if(status!=SENSOR_ERROR_NONE)return;
			PRINTF("\033[32m Channel 1 Disabled\r\n\r\n");
			break;
		case 4:
			status = pca9846_en_dis_i2c_switch_channel(DISABLE, I2C_SWITCH_CHANNEL2);
			status_check();
			if(status!=SENSOR_ERROR_NONE)return;
			PRINTF("\033[32m Channel 2 Disabled\r\n\r\n");
			break;
		case 5:
			status = pca9846_en_dis_i2c_switch_channel(DISABLE, I2C_SWITCH_CHANNEL3);
			status_check();
			if(status!=SENSOR_ERROR_NONE)return;
			PRINTF("\033[32m Channel 3 Disabled\r\n\r\n");
			break;
		case 0:
			PRINTF("\033[31m Exited...\r\n\r\n");
			break;
		default:
			PRINTF("\033[31m Invalid input...Exited...\r\n\r\n");
			break;
		}
		status_check();
		press_enter();
	}while(scanf_input!=0);
}

static void pca9846_check_i2c_channels_status(void)
{
	uint8_t channel_status;
	PRINTF("\033[36m CHECK I2C_SWITCH CHANNELS STATUS\r\n\r\n");
	status = pca9846_check_i2c_switch_channels_status(&channel_status, I2C_SWITCH_CHANNEL0);
	status_check();
	if(status!=SENSOR_ERROR_NONE)return;
	if(channel_status == ENABLE){
		PRINTF("\033[32m Channel 0 Enabled\r\n\r\n");
	}
	else if(channel_status == DISABLE){
		PRINTF("\033[31m Channel 0 Disabled\r\n\r\n");
	}
	status = pca9846_check_i2c_switch_channels_status(&channel_status, I2C_SWITCH_CHANNEL1);
	status_check();
	status_check();
	if(status!=SENSOR_ERROR_NONE)return;
	if(channel_status == ENABLE){
		PRINTF("\033[32m Channel 1 Enabled\r\n\r\n");
	}
	else if(channel_status == DISABLE){
		PRINTF("\033[31m Channel 1 Disabled\r\n\r\n");
	}
	status = pca9846_check_i2c_switch_channels_status(&channel_status, I2C_SWITCH_CHANNEL2);
	status_check();
	status_check();
	if(status!=SENSOR_ERROR_NONE)return;
	if(channel_status == ENABLE){
		PRINTF("\033[32m Channel 2 Enabled\r\n\r\n");
	}
	else if(channel_status == DISABLE){
		PRINTF("\033[31m Channel 2 Disabled\r\n\r\n");
	}
	status = pca9846_check_i2c_switch_channels_status(&channel_status, I2C_SWITCH_CHANNEL3);
	status_check();
	status_check();
	if(status!=SENSOR_ERROR_NONE)return;
	if(channel_status == ENABLE){
		PRINTF("\033[32m Channel 3 Enabled\r\n\r\n");
	}
	else if(channel_status == DISABLE){
		PRINTF("\033[31m Channel 3 Disabled\r\n\r\n");
	}
	press_enter();
}

static void pca9846pw_ard_write_1byte_eeproms(void)
{
	uint8_t eeprom_data;
	do
	{
		PRINTF("\033[36m WRITE 1BYTE TO EEPROMS ON-BOARD\r\n\r\n");
		PRINTF(" \033[33m1\033[36m Write the 1Byte to EEPROM1V8 via channel 0\r\n\r\n");
		PRINTF(" \033[33m2\033[36m Write the 1Byte to EEPROM2V5 via channel 1\r\n\r\n");
		PRINTF(" \033[33m3\033[36m Write the 1Byte to EEPROM3V3 via channel 2\r\n\r\n");
		PRINTF(" \033[33m4\033[36m Write the 1Byte to EEPROM3V6 via channel 3\r\n\r\n");
		PRINTF(" \033[33m0\033[36m Exit\r\n\r\n");
		SCANF("%d", &scanf_input);
		switch (scanf_input)
		{
		case 1:
			PRINTF("\033[36m Enter Data to be stored. Hint: between 0 and 255 \r\n\r\n");
			SCANF("%d", &scanf_input);
			if ( (scanf_input > 255) || (scanf_input < 0) )
			{
				PRINTF("\033[33m Wrong Input\r\n\r\n");
				press_enter();
				break;
			}
			status = pca9846pw_ard_Write_Data_EEPROMs(EEPROM_1V8, EEPROM_RANDOM_ADDRESS, scanf_input);
			status_check();
			if(status!=SENSOR_ERROR_NONE)
			{
				PRINTF("\033[33m Consider enable channel\r\n\r\n");
				press_enter();
				return;
			}
			PRINTF("\033[32m Data = %d successfully sent to EEPROM1V8 via channel 0\r\n\r\n",scanf_input);
			break;
		case 2:
			PRINTF("\033[36m Enter Data to be stored. Hint: between 0 and 255 \r\n\r\n");
			SCANF("%d", &scanf_input);
			if ( (scanf_input > 255) || (scanf_input < 0) )
			{
				PRINTF("\033[33m Wrong Input\r\n\r\n");
				press_enter();
				break;
			}
			status = pca9846pw_ard_Write_Data_EEPROMs(EEPROM_2V5, EEPROM_RANDOM_ADDRESS, scanf_input);
			status_check();
			if(status!=SENSOR_ERROR_NONE)
			{
				PRINTF("\033[33m Consider enable channel\r\n\r\n");
				press_enter();
				return;
			}
			PRINTF("\033[32m Data = %d successfully sent to EEPROM2V5 via channel 1\r\n\r\n",scanf_input);
			break;
		case 3:
			PRINTF("\033[36m Enter Data to be stored. Hint: between 0 and 255 \r\n\r\n");
			SCANF("%d", &scanf_input);
			if ( (scanf_input > 255) || (scanf_input < 0) )
			{
				PRINTF("\033[33m Wrong Input\r\n\r\n");
				press_enter();
				break;
			}
			status = pca9846pw_ard_Write_Data_EEPROMs(EEPROM_3V3, EEPROM_RANDOM_ADDRESS, scanf_input);
			status_check();
			if(status!=SENSOR_ERROR_NONE)
			{
				PRINTF("\033[33m Consider enable channel\r\n\r\n");
				press_enter();
				return;
			}
			PRINTF("\033[32m Data = %d successfully sent to EEPROM3V3 via channel 2\r\n\r\n",scanf_input);
			break;
		case 4:
			PRINTF("\033[36m Enter Data to be stored. Hint: between 0 and 255 \r\n\r\n");
			SCANF("%d", &scanf_input);
			if ( (scanf_input > 255) || (scanf_input < 0) )
			{
				PRINTF("\033[33m Wrong Input\r\n\r\n");
				press_enter();
				break;
			}
			status = pca9846pw_ard_Write_Data_EEPROMs(EEPROM_3V6, EEPROM_RANDOM_ADDRESS, scanf_input);
			status_check();
			if(status!=SENSOR_ERROR_NONE)
			{
				PRINTF("\033[33m Consider enable channel\r\n\r\n");
				press_enter();
				return;
			}
			PRINTF("\033[32m Data = %d successfully sent to EEPROM3V6 via channel 3\r\n\r\n",scanf_input);
			break;
		case 0:
			PRINTF("\033[31m Exited...\r\n\r\n");
			break;
		default:
			PRINTF("\033[31m Invalid input...Exited...\r\n\r\n");
			break;
		}
		press_enter();
	}while(scanf_input!=0);
}

static void pca9846pw_ard_read_1byte_eeproms(void)
{
	uint8_t eeprom_data;
	do
	{
		PRINTF("\033[36m READ 1BYTE FROM EEPROMS ON-BOARD\r\n\r\n");
		PRINTF(" \033[33m1\033[36m Read the 1Byte from EEPROM1V8 via channel 0\r\n\r\n");
		PRINTF(" \033[33m2\033[36m Read the 1Byte from EEPROM2V5 via channel 1\r\n\r\n");
		PRINTF(" \033[33m3\033[36m Read the 1Byte from EEPROM3V3 via channel 2\r\n\r\n");
		PRINTF(" \033[33m4\033[36m Read the 1Byte from EEPROM3V6 via channel 3\r\n\r\n");
		PRINTF(" \033[33m0\033[36m Exit\r\n\r\n");
		SCANF("%d", &scanf_input);
		switch (scanf_input)
		{
		case 1:
			status = pca9846pw_ard_Read_Data_I2C_EEPROMs(EEPROM_1V8, EEPROM_RANDOM_ADDRESS, &eeprom_data);
			status_check();
			if(status!=SENSOR_ERROR_NONE)
			{
				PRINTF("\033[33m Consider enable channel\r\n\r\n");
				press_enter();
				return;
			}
			PRINTF("\033[32m Data successfully received from EEPROM1V8 via channel 0 = %d\r\n\r\n",eeprom_data);
			break;
		case 2:
			status = pca9846pw_ard_Read_Data_I2C_EEPROMs(EEPROM_2V5, EEPROM_RANDOM_ADDRESS, &eeprom_data);
			status_check();
			if(status!=SENSOR_ERROR_NONE)
			{
				PRINTF("\033[33m Consider enable channel\r\n\r\n");
				press_enter();
				return;
			}
			PRINTF("\033[32m Data successfully received from EEPROM2V5 via channel 1 = %d\r\n\r\n",eeprom_data);
			break;
		case 3:
			status = pca9846pw_ard_Read_Data_I2C_EEPROMs(EEPROM_3V3, EEPROM_RANDOM_ADDRESS, &eeprom_data);
			status_check();
			if(status!=SENSOR_ERROR_NONE)
			{
				PRINTF("\033[33m Consider enable channel\r\n\r\n");
				press_enter();
				return;
			}
			PRINTF("\033[32m Data successfully received from EEPROM3V3 via channel 2 = %d\r\n\r\n",eeprom_data);
			break;
		case 4:
			status = pca9846pw_ard_Read_Data_I2C_EEPROMs(EEPROM_3V6, EEPROM_RANDOM_ADDRESS, &eeprom_data);
			status_check();
			if(status!=SENSOR_ERROR_NONE)
			{
				PRINTF("\033[33m Consider enable channel\r\n\r\n");
				press_enter();
				return;
			}
			PRINTF("\033[32m Data successfully received from EEPROM3V6 via channel 3 = %d\r\n\r\n",eeprom_data);
			break;
		case 0:
			PRINTF("\033[31m Exited...\r\n\r\n");
			break;
		default:
			PRINTF("\033[31m Invalid input...Exited...\r\n\r\n");
			break;
		}
		press_enter();
	}while(scanf_input!=0);
}
static void delay_5ms(void){
	volatile uint32_t loop = 80000;
	while(loop--);
}
static uint8_t pca9846pw_random_addresses_test(void)
{
	PRINTF("\033[37m   Test in Progress...\r\n");
	uint8_t eeprom_data;
	uint8_t error = 0;
	for (int i = 0 ; i < ADDR_ARR_SIZE; i++)
	{
		status = pca9846pw_ard_Write_Data_EEPROMs(EEPROM_1V8, arr_random_addr[i], arr_random_data[i]);
		status_check();
		if(status!=SENSOR_ERROR_NONE)return SENSOR_ERROR_WRITE;
		delay_5ms();
		status = pca9846pw_ard_Read_Data_I2C_EEPROMs(EEPROM_1V8, arr_random_addr[i], &eeprom_data);
		status_check();
		if(status!=SENSOR_ERROR_NONE)return SENSOR_ERROR_READ;
		if(arr_random_data[i] != eeprom_data)
		{
			error++;
		}
		delay_5ms();
		status = pca9846pw_ard_Write_Data_EEPROMs(EEPROM_2V5, arr_random_addr[i], arr_random_data[i]);
		status_check();
		if(status!=SENSOR_ERROR_NONE)return SENSOR_ERROR_WRITE;
		delay_5ms();
		status = pca9846pw_ard_Read_Data_I2C_EEPROMs(EEPROM_2V5, arr_random_addr[i], &eeprom_data);
		status_check();
		if(status!=SENSOR_ERROR_NONE)return SENSOR_ERROR_READ;
		if(arr_random_data[i] != eeprom_data)
		{
			error++;
		}
		delay_5ms();
		status = pca9846pw_ard_Write_Data_EEPROMs(EEPROM_3V3, arr_random_addr[i], arr_random_data[i]);
		status_check();
		if(status!=SENSOR_ERROR_NONE)return SENSOR_ERROR_WRITE;
		delay_5ms();
		status = pca9846pw_ard_Read_Data_I2C_EEPROMs(EEPROM_3V3, arr_random_addr[i], &eeprom_data);
		status_check();
		if(status!=SENSOR_ERROR_NONE)return SENSOR_ERROR_READ;
		if(arr_random_data[i] != eeprom_data)
		{
			error++;
		}
		delay_5ms();
		status = pca9846pw_ard_Write_Data_EEPROMs(EEPROM_3V6, arr_random_addr[i], arr_random_data[i]);
		status_check();
		if(status!=SENSOR_ERROR_NONE)return SENSOR_ERROR_WRITE;
		delay_5ms();
		status = pca9846pw_ard_Read_Data_I2C_EEPROMs(EEPROM_3V6, arr_random_addr[i], &eeprom_data);
		status_check();
		if(status!=SENSOR_ERROR_NONE)return SENSOR_ERROR_READ;
		if(arr_random_data[i] != eeprom_data)
		{
			error++;
		}
		delay_5ms();
	}
	return error;
}

int main(void)
{
#if RTE_I2C1_DMA_EN
	/*  Enable DMA clock. */
	DMAMUX_Init(EXAMPLE_I2C_DMAMUX_BASEADDR);
	DMA_Init(EXAMPLE_I2C_DMA_BASEADDR);
	NVIC_EnableIRQ(DMA0_IRQn);
#endif
	BOARD_InitPins();
	BOARD_InitBootClocks();
	BOARD_InitDebugConsole();
	status = pca9846pw_ard_board_init();
	status_check();
	status = pca9846_init();
	status_check();
	pca9846pw_ard_config board_config = {.vdd1 = LDO1_3V3};
	board_config.ctrl_reg.reg_bits.en_channel0 = ENABLE;
	board_config.ctrl_reg.reg_bits.en_channel1 = DISABLE;
	board_config.ctrl_reg.reg_bits.en_channel2 = DISABLE;
	board_config.ctrl_reg.reg_bits.en_channel3 = DISABLE;
	status = pca9846pw_ard_board_config(board_config);
	status_check();
	/* Command Line Interface Begins from Here */
	while (1)
	{
		/* Forever loop */
		PRINTF("\r\n\033[32m MAIN PAGE - PCA9846 PW ARD - I2C SWITCH / REPEATER\r\n\r\n");
		PRINTF(" \033[33m1\033[36m READ DEVICE INFO\r\n\r\n");
		PRINTF(" \033[33m2\033[36m SOFTWARE RESET CALL\r\n\r\n");
		PRINTF(" \033[33m3\033[36m ENABLE I2C SWITCH CHANNELS\r\n\r\n");
		PRINTF(" \033[33m4\033[36m DISABLE I2C SWITCH CHANNELS\r\n\r\n");
		PRINTF(" \033[33m5\033[36m CHECK I2C SWITCH CHANNELS STATUS\r\n\r\n");
		PRINTF(" \033[33m6\033[36m SET VDD1 ON-BOARD\r\n\r\n");
		PRINTF(" \033[33m7\033[36m WRITE 1BYTE TO EEPROM SLAVES ON-BOARD\r\n\r\n");
		PRINTF(" \033[33m8\033[36m READ 1BYTE FROM EEPROM SLAVES ON-BOARD\r\n\r\n");
		PRINTF(" \033[33m9\033[36m READ WRITE RANDOM BYTES TEST\r\n\r\n");
		PRINTF(" \033[33mHint: Type your choice 1, 2, 3, 4, 5, 6, or 7 then press ENTER\r\n\r\n");
		SCANF("%d", &scanf_input);
		switch (scanf_input)
		{
		case 1:
			pca9846_check_device_info();
			break;
		case 2:
			pca9846_sw_reset_call();
			break;
		case 3:
			pca9846_enable_i2c_switch_channels();
			break;
		case 4:
			pca9846_disable_i2c_switch_channels();
			break;
		case 5:
			pca9846_check_i2c_channels_status();
			break;
		case 6:
			pca9846pw_ard_set_vdd1_from_main();
			break;
		case 7:
			pca9846pw_ard_write_1byte_eeproms();
			break;
		case 8:
			pca9846pw_ard_read_1byte_eeproms();
			break;
		case 9:
			PRINTF("\033[36m   READ WRITE RANDOM BYTES TEST BEGIN...\r\n\r\n");
			PRINTF("\033[33m   0. Enable All Channels\r\n");
			status = pca9846_en_dis_i2c_switch_channel(ENABLE, I2C_SWITCH_CHANNEL0);
			PRINTF("\033[37m   Enabling channel 0...\r\n");
			status_check();
			if(status!=SENSOR_ERROR_NONE)break;
			status = pca9846_en_dis_i2c_switch_channel(ENABLE, I2C_SWITCH_CHANNEL1);
			PRINTF("\033[37m   Enabling channel 1...\r\n");
			status_check();
			if(status!=SENSOR_ERROR_NONE)break;
			status = pca9846_en_dis_i2c_switch_channel(ENABLE, I2C_SWITCH_CHANNEL2);
			PRINTF("\033[37m   Enabling channel 2...\r\n");
			status_check();
			if(status!=SENSOR_ERROR_NONE)break;
			status = pca9846_en_dis_i2c_switch_channel(ENABLE, I2C_SWITCH_CHANNEL3);
			PRINTF("\033[37m   Enabling channel 3...\r\n");
			status_check();
			if(status!=SENSOR_ERROR_NONE)break;
			PRINTF("\033[32m   All Channels Enabled\r\n\r\n");
			PRINTF("\033[33m   1. Testing with VDD1 = LDO1_0V8\r\n");
			status = pca9846pw_ard_set_vdd1(LDO1_0V8);
			PRINTF("\033[37m   Setting VDD1 as LDO1_0V8...\r\n");
			status_check();
			if(status!=SENSOR_ERROR_NONE)
			{
				PRINTF("\033[31m   Setting VDD1 as LDO1_0V8 Failed...\r\n");
				PRINTF("\033[31m   Test Aborted...\r\n");
				break;
			}
			else{
				PRINTF("\033[37m   Setting VDD1 as LDO1_0V8 Success...\r\n");
				PRINTF("\033[37m   Test Begin...\r\n");
			}
			status = pca9846pw_random_addresses_test();
			if(status != TEST_PASS)
			{
				PRINTF("\033[31m   Test Failed\r\n\r\n");
			}
			else{
				PRINTF("\033[32m   Test Passed\r\n\r\n");
			}

			PRINTF("\033[33m   2. Testing with VDD1 = LDO1_1V2\r\n");
			status = pca9846pw_ard_set_vdd1(LDO1_1V2);
			PRINTF("\033[37m   Setting VDD1 as LDO1_1V2...\r\n");
			status_check();
			if(status!=SENSOR_ERROR_NONE)
			{
				PRINTF("\033[31m   Setting VDD1 as LDO1_1V2 Failed...\r\n");
				PRINTF("\033[31m   Test Aborted...\r\n");
				break;
			}
			else{
				PRINTF("\033[37m   Setting VDD1 as LDO1_1V2 Success...\r\n");
				PRINTF("\033[37m   Test Begin...\r\n");
			}
			status = pca9846pw_random_addresses_test();
			if(status != TEST_PASS)
			{
				PRINTF("\033[31m   Test Failed\r\n\r\n");
			}
			else{
				PRINTF("\033[32m   Test Passed\r\n\r\n");
			}

			PRINTF("\033[33m   3. Testing with VDD1 = LDO1_1V8\r\n");
			status = pca9846pw_ard_set_vdd1(LDO1_1V8);
			PRINTF("\033[37m   Setting VDD1 as LDO1_1V8...\r\n");
			status_check();
			if(status!=SENSOR_ERROR_NONE)
			{
				PRINTF("\033[31m   Setting VDD1 as LDO1_1V8 Failed...\r\n");
				PRINTF("\033[31m   Test Aborted...\r\n");
				break;
			}
			else{
				PRINTF("\033[37m   Setting VDD1 as LDO1_1V8 Success...\r\n");
				PRINTF("\033[37m   Test Begin...\r\n");
			}
			status = pca9846pw_random_addresses_test();
			if(status != TEST_PASS)
			{
				PRINTF("\033[31m   Test Failed\r\n\r\n");
			}
			else{
				PRINTF("\033[32m   Test Passed\r\n\r\n");
			}

			PRINTF("\033[33m   4. Testing with VDD1 = LDO1_2V5\r\n");
			status = pca9846pw_ard_set_vdd1(LDO1_2V5);
			PRINTF("\033[37m   Setting VDD1 as LDO1_2V5...\r\n");
			status_check();
			if(status!=SENSOR_ERROR_NONE)
			{
				PRINTF("\033[31m   Setting VDD1 as LDO1_2V5 Failed...\r\n");
				PRINTF("\033[31m   Test Aborted...\r\n");
				break;
			}
			else{
				PRINTF("\033[37m   Setting VDD1 as LDO1_2V5 Success...\r\n");
				PRINTF("\033[37m   Test Begin...\r\n");
			}
			status = pca9846pw_random_addresses_test();
			if(status != TEST_PASS)
			{
				PRINTF("\033[31m   Test Failed\r\n\r\n");
			}
			else{
				PRINTF("\033[32m   Test Passed\r\n\r\n");
			}

			PRINTF("\033[33m   5. Testing with VDD1 = LDO1_3V3\r\n");
			status = pca9846pw_ard_set_vdd1(LDO1_3V3);
			PRINTF("\033[37m   Setting VDD1 as LDO1_3V3...\r\n");
			status_check();
			if(status!=SENSOR_ERROR_NONE)
			{
				PRINTF("\033[31m   Setting VDD1 as LDO1_3V3 Failed...\r\n");
				PRINTF("\033[31m   Test Aborted...\r\n");
				break;
			}
			else{
				PRINTF("\033[37m   Setting VDD1 as LDO1_3V3 Success...\r\n");
				PRINTF("\033[37m   Test Begin...\r\n");
			}
			status = pca9846pw_random_addresses_test();
			if(status != TEST_PASS)
			{
				PRINTF("\033[31m   Test Failed\r\n\r\n");
			}
			else{
				PRINTF("\033[32m   Test Passed\r\n\r\n");
			}

			PRINTF("\033[33m   6. Testing with VDD1 = LDO1_3V6\r\n");
			status = pca9846pw_ard_set_vdd1(LDO1_3V3);
			PRINTF("\033[37m   Setting VDD1 as LDO1_3V6...\r\n");
			status_check();
			if(status!=SENSOR_ERROR_NONE)
			{
				PRINTF("\033[31m   Setting VDD1 as LDO1_3V6 Failed...\r\n");
				PRINTF("\033[31m   Test Aborted...\r\n");
				break;
			}
			else{
				PRINTF("\033[37m   Setting VDD1 as LDO1_3V6 Success...\r\n");
				PRINTF("\033[37m   Test Begin...\r\n");
			}
			status = pca9846pw_random_addresses_test();
			if(status != TEST_PASS)
			{
				PRINTF("\033[31m   Test Failed\r\n\r\n");
			}
			else{
				PRINTF("\033[32m   Test Passed\r\n\r\n");
			}
			PRINTF("\033[36m   READ WRITE RANDOM BYTES TEST END...\r\n\r\n");
			press_enter();
			break;
		default:
			PRINTF("\033[31m Invalid input\r\n\r\n");
			break;
		}
	}
}
