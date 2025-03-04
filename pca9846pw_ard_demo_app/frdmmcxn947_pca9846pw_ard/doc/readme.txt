Hardware requirements
===================
- C USB cable
- FRDM-MCXN947 board
- FRDM-MCXA153 board
- FRDM-MCXC444 board
- PCA9846PW-ARD board (https://www.nxp.com/part/PCA9846PW-ARD#/)

Prepare the Demo
===============
1.  Connect a USB cable between the host PC and the OpenSDA USB port on the target board.
2.  Open a serial terminal with the following settings:
    - 115200 baud rate
    - 8 data bits
    - No parity
    - One stop bit
    - No flow control
3.  Download the program to the target board.
4.  Either press the reset button on your board or launch the debugger in your IDE to begin running the demo.

NOTE2: By default I2C controller operates in Interrupt mode. For I2C controller to operate in EDMA mode, Define
#define RTE_I2C2_DMA_EN 1 in RTE_Device.h file under the board directory.

Board settings
============
J12 - Connect (5-3)
J13 - Connect (5-3)

Keep 

#define PCA9846_7BIT_I2C_SLAVE_ADDR				PCA9846_7BIT_I2C_SLAVE_ADDR_SEL_1
#define PCA9846_8BIT_I2C_SLAVE_ADDR				PCA9846_8BIT_I2C_SLAVE_ADDR_SEL_1


Chnage this Selection whenever there is a change in J12 and J13 Please refer the data sheet for further

inside the file frdm_stbi_PCA9846_shield.h 
===============
When the demo runs successfully, you can see the logs printed on the terminal. 

LOGS:
===============


 MAIN PAGE - PCA9846 PW ARD - I2C SWITCH / REPEATER

 1 READ DEVICE INFO

 2 SOFTWARE RESET CALL

 3 ENABLE I2C SWITCH CHANNELS

 4 DISABLE I2C SWITCH CHANNELS

 5 CHECK I2C SWITCH CHANNELS STATUS

 6 SET VDD1 ON-BOARD

 7 WRITE 1BYTE TO EEPROM SLAVES ON-BOARD

 8 READ 1BYTE FROM EEPROM SLAVES ON-BOARD

 9 READ WRITE RANDOM BYTES TEST

 Hint: Type your choice 1, 2, 3, 4, 5, 6, or 7 then press ENTER

 DEVICE INFORMATIONS

 Device Manufacturer ID = 0

 Device Part ID = 267

 Device Revision = 0


 Press ENTER


 MAIN PAGE - PCA9846 PW ARD - I2C SWITCH / REPEATER

 1 READ DEVICE INFO

 2 SOFTWARE RESET CALL

 3 ENABLE I2C SWITCH CHANNELS

 4 DISABLE I2C SWITCH CHANNELS

 5 CHECK I2C SWITCH CHANNELS STATUS

 6 SET VDD1 ON-BOARD

 7 WRITE 1BYTE TO EEPROM SLAVES ON-BOARD

 8 READ 1BYTE FROM EEPROM SLAVES ON-BOARD

 9 READ WRITE RANDOM BYTES TEST

 Hint: Type your choice 1, 2, 3, 4, 5, 6, or 7 then press ENTER

 SOFTWARE RESET CALL

 SOFTWARE RESET SUCCESS


 Press ENTER


 MAIN PAGE - PCA9846 PW ARD - I2C SWITCH / REPEATER

 1 READ DEVICE INFO

 2 SOFTWARE RESET CALL

 3 ENABLE I2C SWITCH CHANNELS

 4 DISABLE I2C SWITCH CHANNELS

 5 CHECK I2C SWITCH CHANNELS STATUS

 6 SET VDD1 ON-BOARD

 7 WRITE 1BYTE TO EEPROM SLAVES ON-BOARD

 8 READ 1BYTE FROM EEPROM SLAVES ON-BOARD

 9 READ WRITE RANDOM BYTES TEST

 Hint: Type your choice 1, 2, 3, 4, 5, 6, or 7 then press ENTER

 ENABLE I2C SWITCH CHANNELS

 1 Enable All Channels

 2 Enable Channel 0

 3 Enable Channel 1

 4 Enable Channel 2

 5 Enable Channel 3

 0 Exit

 Hint: Type your choice 1, 2, 3, 4, 5, or 0 then press ENTER

 All Channels Enabled


 Press ENTER

 ENABLE I2C SWITCH CHANNELS

 1 Enable All Channels

 2 Enable Channel 0

 3 Enable Channel 1

 4 Enable Channel 2

 5 Enable Channel 3

 0 Exit

 Hint: Type your choice 1, 2, 3, 4, 5, or 0 then press ENTER

 Invalid input


 Press ENTER


 MAIN PAGE - PCA9846 PW ARD - I2C SWITCH / REPEATER

 1 READ DEVICE INFO

 2 SOFTWARE RESET CALL

 3 ENABLE I2C SWITCH CHANNELS

 4 DISABLE I2C SWITCH CHANNELS

 5 CHECK I2C SWITCH CHANNELS STATUS

 6 SET VDD1 ON-BOARD

 7 WRITE 1BYTE TO EEPROM SLAVES ON-BOARD

 8 READ 1BYTE FROM EEPROM SLAVES ON-BOARD

 9 READ WRITE RANDOM BYTES TEST

 Hint: Type your choice 1, 2, 3, 4, 5, 6, or 7 then press ENTER

 DISABLE I2C SWITCH CHANNELS

 1 Disable All Channels

 2 Disable Channel 0

 3 Disable Channel 1

 4 Disable Channel 2

 5 Disable Channel 3

 0 Exit

 Hint: Type your choice 1, 2, 3, 4, 5, or 0 then press ENTER

 All Channels Disbled


 Press ENTER

 DISABLE I2C SWITCH CHANNELS

 1 Disable All Channels

 2 Disable Channel 0

 3 Disable Channel 1

 4 Disable Channel 2

 5 Disable Channel 3

 0 Exit

 Hint: Type your choice 1, 2, 3, 4, 5, or 0 then press ENTER

 Invalid input


 Press ENTER


 MAIN PAGE - PCA9846 PW ARD - I2C SWITCH / REPEATER

 1 READ DEVICE INFO

 2 SOFTWARE RESET CALL

 3 ENABLE I2C SWITCH CHANNELS

 4 DISABLE I2C SWITCH CHANNELS

 5 CHECK I2C SWITCH CHANNELS STATUS

 6 SET VDD1 ON-BOARD

 7 WRITE 1BYTE TO EEPROM SLAVES ON-BOARD

 8 READ 1BYTE FROM EEPROM SLAVES ON-BOARD

 9 READ WRITE RANDOM BYTES TEST

 Hint: Type your choice 1, 2, 3, 4, 5, 6, or 7 then press ENTER

 CHECK I2C_SWITCH CHANNELS STATUS

 Channel 0 Disbled

 Channel 1 Disbled

 Channel 2 Disbled

 Channel 3 Disbled


 Press ENTER


 MAIN PAGE - PCA9846 PW ARD - I2C SWITCH / REPEATER

 1 READ DEVICE INFO

 2 SOFTWARE RESET CALL

 3 ENABLE I2C SWITCH CHANNELS

 4 DISABLE I2C SWITCH CHANNELS

 5 CHECK I2C SWITCH CHANNELS STATUS

 6 SET VDD1 ON-BOARD

 7 WRITE 1BYTE TO EEPROM SLAVES ON-BOARD

 8 READ 1BYTE FROM EEPROM SLAVES ON-BOARD

 9 READ WRITE RANDOM BYTES TEST

 Hint: Type your choice 1, 2, 3, 4, 5, 6, or 7 then press ENTER

 SET VDD1 ON-BOARD

 1 0V8

 2 LDO1_1V2

 3 LDO1_1V8

 4 LDO1_2V5

 5 LDO1_3V3

 6 LDO1_3V6

 Hint: Type your choice 1, 2, 3, 4, 5, or 6 then press ENTER

 VDD = 0V8


 Press ENTER


 MAIN PAGE - PCA9846 PW ARD - I2C SWITCH / REPEATER

 1 READ DEVICE INFO

 2 SOFTWARE RESET CALL

 3 ENABLE I2C SWITCH CHANNELS

 4 DISABLE I2C SWITCH CHANNELS

 5 CHECK I2C SWITCH CHANNELS STATUS

 6 SET VDD1 ON-BOARD

 7 WRITE 1BYTE TO EEPROM SLAVES ON-BOARD

 8 READ 1BYTE FROM EEPROM SLAVES ON-BOARD

 9 READ WRITE RANDOM BYTES TEST

 Hint: Type your choice 1, 2, 3, 4, 5, 6, or 7 then press ENTER

 SET VDD1 ON-BOARD

 1 0V8

 2 LDO1_1V2

 3 LDO1_1V8

 4 LDO1_2V5

 5 LDO1_3V3

 6 LDO1_3V6

 Hint: Type your choice 1, 2, 3, 4, 5, or 6 then press ENTER

 VDD = LDO1_3V6


 Press ENTER


 MAIN PAGE - PCA9846 PW ARD - I2C SWITCH / REPEATER

 1 READ DEVICE INFO

 2 SOFTWARE RESET CALL

 3 ENABLE I2C SWITCH CHANNELS

 4 DISABLE I2C SWITCH CHANNELS

 5 CHECK I2C SWITCH CHANNELS STATUS

 6 SET VDD1 ON-BOARD

 7 WRITE 1BYTE TO EEPROM SLAVES ON-BOARD

 8 READ 1BYTE FROM EEPROM SLAVES ON-BOARD

 9 READ WRITE RANDOM BYTES TEST

 Hint: Type your choice 1, 2, 3, 4, 5, 6, or 7 then press ENTER

 WRITE 1BYTE TO EEPROMS ON-BOARD

 1 Write the 1Byte to EEPROM1V8 via channel 0

 2 Write the 1Byte to EEPROM2V5 via channel 1

 3 Write the 1Byte to EEPROM3V3 via channel 2

 4 Write the 1Byte to EEPROM3V6 via channel 3

 0 Exit

 Enter Data to be stored. Hint: between 0 and 255

  SENSOR_ERROR_WRITE

 Data = 100 successfully sent to EEPROM1V8 via channel 0


 Press ENTER

 WRITE 1BYTE TO EEPROMS ON-BOARD

 1 Write the 1Byte to EEPROM1V8 via channel 0

 2 Write the 1Byte to EEPROM2V5 via channel 1

 3 Write the 1Byte to EEPROM3V3 via channel 2

 4 Write the 1Byte to EEPROM3V6 via channel 3

 0 Exit

 Invalid input


 Press ENTER


 MAIN PAGE - PCA9846 PW ARD - I2C SWITCH / REPEATER

 1 READ DEVICE INFO

 2 SOFTWARE RESET CALL

 3 ENABLE I2C SWITCH CHANNELS

 4 DISABLE I2C SWITCH CHANNELS

 5 CHECK I2C SWITCH CHANNELS STATUS

 6 SET VDD1 ON-BOARD

 7 WRITE 1BYTE TO EEPROM SLAVES ON-BOARD

 8 READ 1BYTE FROM EEPROM SLAVES ON-BOARD

 9 READ WRITE RANDOM BYTES TEST

 Hint: Type your choice 1, 2, 3, 4, 5, 6, or 7 then press ENTER

 ENABLE I2C SWITCH CHANNELS

 1 Enable All Channels

 2 Enable Channel 0

 3 Enable Channel 1

 4 Enable Channel 2

 5 Enable Channel 3

 0 Exit

 Hint: Type your choice 1, 2, 3, 4, 5, or 0 then press ENTER

 All Channels Enabled


 Press ENTER

 ENABLE I2C SWITCH CHANNELS

 1 Enable All Channels

 2 Enable Channel 0

 3 Enable Channel 1

 4 Enable Channel 2

 5 Enable Channel 3

 0 Exit

 Hint: Type your choice 1, 2, 3, 4, 5, or 0 then press ENTER

 Invalid input


 Press ENTER


 MAIN PAGE - PCA9846 PW ARD - I2C SWITCH / REPEATER

 1 READ DEVICE INFO

 2 SOFTWARE RESET CALL

 3 ENABLE I2C SWITCH CHANNELS

 4 DISABLE I2C SWITCH CHANNELS

 5 CHECK I2C SWITCH CHANNELS STATUS

 6 SET VDD1 ON-BOARD

 7 WRITE 1BYTE TO EEPROM SLAVES ON-BOARD

 8 READ 1BYTE FROM EEPROM SLAVES ON-BOARD

 9 READ WRITE RANDOM BYTES TEST

 Hint: Type your choice 1, 2, 3, 4, 5, 6, or 7 then press ENTER

 WRITE 1BYTE TO EEPROMS ON-BOARD

 1 Write the 1Byte to EEPROM1V8 via channel 0

 2 Write the 1Byte to EEPROM2V5 via channel 1

 3 Write the 1Byte to EEPROM3V3 via channel 2

 4 Write the 1Byte to EEPROM3V6 via channel 3

 0 Exit

 Enter Data to be stored. Hint: between 0 and 255

 Data = 100 successfully sent to EEPROM1V8 via channel 0


 Press ENTER

 WRITE 1BYTE TO EEPROMS ON-BOARD

 1 Write the 1Byte to EEPROM1V8 via channel 0

 2 Write the 1Byte to EEPROM2V5 via channel 1

 3 Write the 1Byte to EEPROM3V3 via channel 2

 4 Write the 1Byte to EEPROM3V6 via channel 3

 0 Exit

 Invalid input


 Press ENTER


 MAIN PAGE - PCA9846 PW ARD - I2C SWITCH / REPEATER

 1 READ DEVICE INFO

 2 SOFTWARE RESET CALL

 3 ENABLE I2C SWITCH CHANNELS

 4 DISABLE I2C SWITCH CHANNELS

 5 CHECK I2C SWITCH CHANNELS STATUS

 6 SET VDD1 ON-BOARD

 7 WRITE 1BYTE TO EEPROM SLAVES ON-BOARD

 8 READ 1BYTE FROM EEPROM SLAVES ON-BOARD

 9 READ WRITE RANDOM BYTES TEST

 Hint: Type your choice 1, 2, 3, 4, 5, 6, or 7 then press ENTER

 READ 1BYTE FROM EEPROMS ON-BOARD

 1 Read the 1Byte from EEPROM1V8 via channel 0

 2 Read the 1Byte from EEPROM2V5 via channel 1

 3 Read the 1Byte from EEPROM3V3 via channel 2

 4 Read the 1Byte from EEPROM3V6 via channel 3

 0 Exit

 Data successfully received from EEPROM1V8 via channel 0 = 100


 Press ENTER

 READ 1BYTE FROM EEPROMS ON-BOARD

 1 Read the 1Byte from EEPROM1V8 via channel 0

 2 Read the 1Byte from EEPROM2V5 via channel 1

 3 Read the 1Byte from EEPROM3V3 via channel 2

 4 Read the 1Byte from EEPROM3V6 via channel 3

 0 Exit

 Invalid input


 Press ENTER


 MAIN PAGE - PCA9846 PW ARD - I2C SWITCH / REPEATER

 1 READ DEVICE INFO

 2 SOFTWARE RESET CALL

 3 ENABLE I2C SWITCH CHANNELS

 4 DISABLE I2C SWITCH CHANNELS

 5 CHECK I2C SWITCH CHANNELS STATUS

 6 SET VDD1 ON-BOARD

 7 WRITE 1BYTE TO EEPROM SLAVES ON-BOARD

 8 READ 1BYTE FROM EEPROM SLAVES ON-BOARD

 9 READ WRITE RANDOM BYTES TEST

 Hint: Type your choice 1, 2, 3, 4, 5, 6, or 7 then press ENTER

 READ WRITE RANDOM BYTES TEST PASSED


 Press ENTER
