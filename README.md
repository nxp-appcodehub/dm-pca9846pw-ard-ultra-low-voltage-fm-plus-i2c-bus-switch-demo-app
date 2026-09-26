# NXP Application Code Hub
[<img src="https://mcuxpresso.nxp.com/static/icon/nxp-logo-color.svg" width="100"/>](https://www.nxp.com)


## PCA9846 - 4-channel ultra-low voltage, Fm+ I2C-bus switch with reset
The PCA9846 is an ultra-low voltage, quad bidirectional translating switch controlled via
the I2C-bus. The SCL/SDA upstream pair fans out to four downstream pairs, or channels.
Any or all SCx/SDx channels can be selected, determined by the programmable control
register. This feature allows multiple devices with the same I2C-bus address to reside on
the same bus. The switch device can also separate a heavily loaded I2C-bus into separate
bus segments, eliminating the need for a bus buffer.

### 1. Features :
    - Ultra-low voltage operation, down to 0.8 V to interface with next-generation CPUs
    - 1-of-4 bidirectional translating switch
    - Fm+ I2C-bus interface logic; compatible with SMBus standards
    - Active LOW reset input
    - 2 address pins allowing up to 16 devices on the I2C-bus
    - Channel selection via I2C-bus
    - Power-up with all switch channels deselected
    - Low Ron switches
    - Allows voltage level translation between 0.8 V, 1.8 V, 2.5 V and 3.3 V buses
    - Reset via I2C-bus software command
    - I2C Device ID function
    - No glitch on power-up
    - Supports hot insertion since all channels are de-selected at power-on
    - Low standby current
    - 3.6 V tolerant inputs    - 0 Hz to 1 MHz clock frequency
    - ESD protection exceeds 6000 V HBM per JESD22-A114 and 1000 V CDM per JESD22-C101
    - Latch-up testing is done to JEDEC Standard JESD78 which exceeds 100 mA
    - Two packages offered: TSSOP16 and HVQFN16


#### 1.5 PCA9846 Functional Block Diagram

  [<img src="./images/PCA9846_Functional_Block_Diagram.png" width="400"/>](PCA9846_Functional_Block_Diagram.png)
  
#### 1.6 PCA9846 Typical Application Example
 [<img src="./images/PCA9846_typical_application.png" width="550"/>](PCA9846_typical_application.png)

### 3. Tags
#### Boards : FRDM-MCXN947, FRDM-MCXA153, FRDM-MCXC444
#### Categories : I2C SWITCH / REPEATER
#### Peripherals : I2C
#### Toolchains : MCUXpresso IDE, MCUXpresso for VS Code
### 4. Table of Contents
1. [Software](#step1)
2. [Hardware](#step2)
3. [Setup](#step3)
4. [Demo Application](#step4)
5. [FAQs](#step5) 
6. [Support](#step6)
7. [Release Notes](#step7)

## 1. Software<a name="step1"></a>
- [IoT Sensing SDK (ISSDK) v1.8](https://nxp.com/iot-sensing-sdk) offered as middleware in MCUXpresso SDK for supported platforms
- [MCUXpresso IDE v24.12.148](https://www.nxp.com/design/design-center/software/development-software/mcuxpresso-software-and-tools-/mcuxpresso-integrated-development-environment-ide:MCUXpresso-IDE)
- [MCUXpresso for VS Code extension](https://www.nxp.com/design/design-center/software/development-software/mcuxpresso-software-and-tools-/mcuxpresso-for-visual-studio-code:MCUXPRESSO-VSC) v26.x or later (for FRDM-MCXN947 and FRDM-MCXA153)
- Arm GNU Toolchain 14.2.x (install via MCUXpresso Installer)
- LinkServer (install via MCUXpresso Installer)

## 2. Hardware<a name="step2"></a>
- [PCA9846PW-ARD](https://www.nxp.com/products/PCA9846)
- Personal Computer and  C USB cable

- MCU Board/s : [FRDM-MCXN947](https://www.nxp.com/docs/en/quick-reference-guide/FRDM-MCXN947-QSG.pdf) or 
[FRDM-MCXA153](https://www.nxp.com/document/guide/getting-started-with-frdm-mcxa153:GS-FRDM-MCXAXX) or
[FRDM-MCXC444](https://www.nxp.com/document/guide/getting-started-with-frdm-mcxc444:GS-FRDM-MCXC444)
### 2.1 PCA94846PW-ARD Shiled Board

[<img src="./images/PCA9846PW-ARD.jpg" width="380"/>](PCA9846PW-ARD.jpg)
#### 2.1.1 Features
  - Equipped with four I2C EEPROMs for rapid test and measurements
  - Equipped with programmable power supply for logic level combination
  - Onboard I2C-bus external connector (channel 3 and 4)
  - Equipped with Arduino Uno R3 port for direct connection with Arduino devices
  - [Board-Schematic](https://www.nxp.com/design/design-center/development-boards-and-designs/analog-toolbox/arduino-shields-solutions/pca9846pw-ard-arduino-shield:PCA9846PW-ARD?tid=vanPCA9846PW-ARD)

### 2.2 Harware Set up and Reworks
The following changes to be made due to various reasons

1. Absence of I2C lines in FRDM-MCXA153 boards as per the Arduino header description of shield board.
2. Could not Produce signal on FRDM-MCXN947 on the mapped I2c lines as SDA and SCL are coming from different LPI2C Peripheral
3. MUX SEL_Pins for FRDM-MCXC444 had to change because it was the same pin used for uart protocol

[<img src="./images/porting_guide_after_re-work.png" width="1000"/>](porting_guide_after_re-work.png)

#### 2.2.1 Rework on PCA9846PW for FRDM-MCXA153

So the shield board I2C lines got transferred from J1 to J4 via red-wire. After below rework simply stack sheild board on MCXA153.

[<img src="./images/ReworkMCX153.PNG" width="200"/>](pca9846pward_mcxa153.png)

[<img src="./images/pca9846pward_mcxa153.jpg" width="550"/>](pca9846pward_mcxa153.png)

#### 2.2.2 With FRDM-MCXN947

Transferring the pin on the shiled board is not feasible in FRDM-MCXN947.
So it had to use jumpers to establish full circuit.

Make the connection for FRDM-MCXN947 using Jumper-wires as mentioned below:

[<img src="./images/Connection-MXCN947.PNG" width="250"/>](Connection-MXCN947.png)

[<img src="./images/pca9846pward_mcxn947.jpg" width="550"/>](pca9846pward_mcxn947.png)

#### 2.2.3 With FRDM-MCXC444

Due to conflict with uart line MUX select pins got transferred TO DIFFERENT GPIO Pins as mentioned in the porting guide in the case of MCXC444.

Make the connection for FRDM-MCXC444 using jumper-wires as mentioned below :

[<img src="./images/Connection-MCXC444.png" width="250"/>](Connection-MXCN947.png)

[<img src="./images/pca9846pward_mcxc444.jpg" width="700"/>](pca9846pward_mcxc444.png)


### 2.3 PCA9846PW-ARD Default Slave Address Configuration

Demo application is developed using the default slave address = 0xE2.

The default jumper configuration on-board is shown in the below image.

[<img src="./images/addr_sel.png" width="450"/>](addr_sel.png)

Note: This address can be changed as per the user requirement explained in section 2.3.1.

### 2.3.1 Customized Slave address configuration

 - J12 and J13 can be re-arranged to set a new slave address.

 - Refer below sections together to configure the customized slave address: 

 - Section 6.1  Table 4 [PCA9846data sheet](https://www.nxp.com/docs/en/data-sheet/PCA9846.pdf)
and Section 4.2.2 Table 2 [PCA9846PW-ARD Board Manual](https://www.nxp.com/docs/en/user-manual/UM11759.pdf)

 - Also need to change the #define PCA9846_8BIT_I2C_SLAVE_ADDR and #define PCA9846_7BIT_I2C_SLAVE_ADDR Correspondingly.

 - which is defined in frdm_pca9846_shield.h


[<img src="./images/addr_sel_code.png" width="700"/>](addr_sel.png)

## 3. PC Setup<a name="step3"></a>
### 3.1 Step 1: Download and Install required Software(s)

**For MCUXpresso IDE:**
- Install MCUXpresso IDE 11.9.0
- Download and Install [MCUXpresso SDK v24.12.100 for FRDM-MCXN947](https://mcuxpresso.nxp.com/en/builder?hw=FRDM-MCXN947). Make sure to select ISSDK  middleware while building SDK.
- Download and Install [MCUXpresso SDK v24.12.000 for FRDM-MCXA153](https://mcuxpresso.nxp.com/en/builder?hw=FRDM-MCXA153). Make sure to select ISSDK  middleware while building SDK.
- Download and Install [MCUXpresso SDK v24.12.100 for FRDM-MCXC444](https://mcuxpresso.nxp.com/en/builder?hw=FRDM-MCXC444). Make sure to select ISSDK  middleware while building SDK.
- Install Git v2.39.0 (for cloning and running west commands).
- Install Putty/Teraterm for UART.

**For MCUXpresso for VS Code:**
- Install the [MCUXpresso for VS Code extension](https://www.nxp.com/design/design-center/software/development-software/mcuxpresso-software-and-tools-/mcuxpresso-for-visual-studio-code:MCUXPRESSO-VSC) (v26.x or later) in VS Code.
- Using the MCUXpresso Installer, install the Arm GNU Toolchain 14.2.x and LinkServer.
- Install Putty/Teraterm for UART.
- Note: MCUXpresso for VS Code support is provided for FRDM-MCXN947 and FRDM-MCXA153.

### 3.2 Step 2: Clone the APP-CODE-HUB/dm-pca9846pw_ard-i2c-switch--application
- Clone this repository to get the example projects:
- Change directory to cloned project folder:<br>
    cd *dm-pca9846pw-ard-ultra-low-voltage-fm-plus-i2c-bus-switch-demo-app*
 
- Note: If you are using Windows to clone the project, then please configure filename length limit using below command

**git config --system core.longpaths true**

### 3.3 Step 3: Build example projects

**Using MCUXpresso IDE:**
- Open MCUXpresso IDE and select a directory to create your workspace.
- Install MCXUpresso SDK 2.14.x for FRDM-MCX947, FRDM-MCXA153, and FRDM-MCXC444 (drag and drop SDK zip into "Installed SDK" view) into MCUXpresso IDE.
- Go to "Quickstart Panel" and click on "Import Project(s) from file system",
- Select "Project directory (unpacked)" and browse to the cloned project folder.
- Right click on project and select build to start building the project.
- Note : By default I2C Controller operates in interrupt mode, to switch into EDMA mode Change RTE_I2C2_DMA_EN = 1 under board/RTE_Device.h

**Using MCUXpresso for VS Code:**
- Open VS Code and click the MCUXpresso icon in the left sidebar to open the extension panel.
- You can import the project in two ways:
  - **Locally:** clone/download this repository, then under **Projects** click **Import Project** and browse to the board example folder.
  - **From Application Code Hub:** use the extension's **Application Code Hub** option to import this project directly.
- Select the board example folder to import:
  - For FRDM-MCXN947: `pca9846pw_ard_demo_app/frdmmcxn947_pca9846pw_ard`
  - For FRDM-MCXA153: `pca9846pw_ard_demo_app/frdmmcxa153_pca9846pw_ard`
- When prompted for a **Repository**, select **"No associated repository"**.
- Select the **Arm GNU Toolchain 14.2.x** when prompted for a toolchain.
- Once imported, hover over the project in the MCUXpresso Projects panel and click the **Build Project** button to build the project.

### 3.4 COMM Setup PC

#### Running the demo in MCUXpresso for VS Code
- Connect the MCU board (FRDM-MCXN947 or FRDM-MCXA153) with the PCA9846PW-ARD shield board and a USB cable to the MCU-Link port.
- In the MCUXpresso Projects panel, hover over the imported project and click the **Debug** button.
  - A device selector appears. Type/select the device:
    - For FRDM-MCXA153: select **MCXA153** (or **MCXA153:FRDM-MCXA153**). No core prompt appears (single core).
    - For FRDM-MCXN947: select **MCXN947** (or **MCXN947:FRDM-MCXN947**), then at the **"Select LinkServer core"** prompt select **cm33_core0 (primary)**.
  - The extension builds (if needed), flashes the firmware, and starts a debug session paused at `main()`.
  - Click **Resume (`>`)** or press **F5** to run the firmware. Use **Stop (`■`)** or **Shift+F5** to end the session.
- Open TeraTerm/PuTTY or the VS Code Serial Monitor on the MCU-Link VCom COM port at **115200 baud, 8N1** to view the interactive menu.

#### Running the demo in MCUXpresso IDE
- User need to check COM port after connecting USB cable between Host PC and Target Board via device manager.

  [<img src="./images/device_manager.PNG" width="400"/>](device_manager.png)

- Open PUTTY/Teraterm application installed on your Windows PC with Baudrate 115200 and assigned COM port as mentioned in above step.

  [<img src="./images/Putty_Serial_Terminal.PNG" width="400"/>](Putty_Serial_Terminal.png)

- After right click on project and select "Debug As", Demo application will run in interactive mode. When the demo runs successfully, you can see the logs printed on the terminal.


## 4. Demo Application
### 4.1 Main Page <a name="step4"></a>
[<img src="./images/page0.png" width="600"/>](page0.png)

### 4.2 PCA9846 Features Examples <a name="step4"></a>
#### 4.2.1 Get Device info
#### 4.2.2 Software RESET Call
#### 4.2.3 Enable - disable I2C switch channel and check channel status
#### 4.2.4 Set VDD1 on-board and check out put with volt meter
#### 4.2.5 Write and read 1 byte to EEPROM slave devices
#### 4.2.6 Check write read multiple 16 bytes on all four EEPROM slave devices

### 4.2.1 Get Device info<a name="step4"></a>
**Step0** : To get device info type 1, press enter.

[<img src="./images/page1.png" width="300"/>](page1.png)
### 4.2.2 Software RESET Call<a name="step4"></a>
**Step0** : To perform software reset type 2, press enter

[<img src="./images/page2.png" width="600"/>](page2.png)

**Step2** : Check software reset success or not, type 5, press enter.

[<img src="./images/page12.png" width="600"/>](page2.png)

### 4.2.3 Enable - disable I2C switch channel and check channel status<a name="step4"></a>
**Step0** : To check enable status of channles, type 5, press enter

[<img src="./images/page3.png" width="600"/>](page3.png)

**Step1** : to enable channel 1, type 3, press enter ->  type 3, press enter

[<img src="./images/page4.png" width="600"/>](page4.png)

**Step2** : To check enable status of channles, type 5, press enter

[<img src="./images/page6.png" width="600"/>](page6.png)

**Step3** : To disable All channles type 4, press enter ->  Type 1, press enter

[<img src="./images/page5.png" width="600"/>](page5.png)

**Step4** : To check enable status of channles, type 5, press enter

[<img src="./images/page7.png" width="600"/>](page7.png)


### 4.2.4 Set VDD1 on-board and check out put with volt meter<a name="step4"></a>
**Step0** : To set vdd1 as 0.8v Type 6, press enter -> Type 1, press enter

[<img src="./images/page8.png" width="600"/>](page8.png)

**Step1** : Check the Voltage Between Ground and TP13 

[<img src="./images/tp13.jpg" width="600"/>](tp13.png)

[<img src="./images/0v8.jpg" width="300"/>](0v8.png)

**Step2** : To set vdd1 as 1.2v type 6, press enter -> Type 2, press enter ( Chosing 1.2V this time )

**Step3** : Check the Voltage Between Ground and TP13 

[<img src="./images/1v2.jpg" width="300"/>](1v2.png)

### 4.2.5 Write and Read 1 Byte to EEPROM Slaves <a name="step4"></a>
**Step0** : To Write dat on EEPROM 1V8, type 7, press enter -> Type 1, press enter

**Step1** : Enter data Eg: 100 Then, press enter

 [<img src="./images/page9.png" width="600"/>](page9.png)
 
**Step2** : To validate whether the data written succesfully Type 8, press enter -> Type 1, press enter

[<img src="./images/page10.png" width="600"/>](page10.png)

### 4.2.6 Check Write Read Multiple bytes on all four EEPROMs <a name="step4"></a>
**Step0** : To perform the multiple bytes data write and reads Enter 9, press enter wait for few seconds (5 to 10 seconds)

[<img src="./images/page11.png" width="800"/>](page11.png)

This Test is done on all the four EEPROMs

16 random memory from each EEPROM is chosen for write and Read

0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF

which means 16 x 4 = 64 Writes and Reads

Itrated for VDD1 = 0.8V, 1.2V, 1.8V, 2.5V, 3.3V, and 3.6V ( 6 itration)

which means 64 x 6 = 384 Writes and reads and validated all and PASSED
  
## 5. FAQs<a name="step5"></a>

*No FAQs have been identified for this project.*

## 6. Support<a name="step6"></a>

#### Project Metadata

<!----- Boards ----->
[![Board badge](https://img.shields.io/badge/Board-FRDM&ndash;MCXA153-blue)]()
[![Board badge](https://img.shields.io/badge/Board-FRDM&ndash;MCXN947-blue)]()
[![Board badge](https://img.shields.io/badge/Board-FRDM&ndash;MCXC444-blue)]()

<!----- Categories ----->
[![Category badge](https://img.shields.io/badge/Category-LOW%20POWER-yellowgreen)](https://github.com/search?q=org%3Anxp-appcodehub+low_power+in%3Areadme&type=Repositories)

<!----- Peripherals ----->
[![Peripheral badge](https://img.shields.io/badge/Peripheral-I2C-yellow)](https://github.com/search?q=org%3Anxp-appcodehub+i2c+in%3Areadme&type=Repositories)

<!----- Toolchains ----->
[![Toolchain badge](https://img.shields.io/badge/Toolchain-MCUXPRESSO%20IDE-orange)](https://github.com/search?q=org%3Anxp-appcodehub+mcux+in%3Areadme&type=Repositories) [![Toolchain badge](https://img.shields.io/badge/Toolchain-MCUXPRESSO%20VS%20CODE-orange)](https://github.com/search?q=org%3Anxp-appcodehub+mcux+in%3Areadme&type=Repositories)

Questions regarding the content/correctness of this example can be entered as Issues within this GitHub repository.

>**Warning**: For more general technical questions regarding NXP Microcontrollers and the difference in expected functionality, enter your questions on the [NXP Community Forum](https://community.nxp.com/)

[![Follow us on Youtube](https://img.shields.io/badge/Youtube-Follow%20us%20on%20Youtube-red.svg)](https://www.youtube.com/NXP_Semiconductors)
[![Follow us on LinkedIn](https://img.shields.io/badge/LinkedIn-Follow%20us%20on%20LinkedIn-blue.svg)](https://www.linkedin.com/company/nxp-semiconductors)
[![Follow us on Facebook](https://img.shields.io/badge/Facebook-Follow%20us%20on%20Facebook-blue.svg)](https://www.facebook.com/nxpsemi/)
[![Follow us on Twitter](https://img.shields.io/badge/X-Follow%20us%20on%20X-black.svg)](https://x.com/NXP)

## 7. Release Notes<a name="step7"></a>
| Version | Description / Update                           | Date                        |
|:-------:|------------------------------------------------|----------------------------:|
| 1.0     | Initial release on Application Code Hub        | March 4<sup>th</sup> 2025 |
| 2.0     | Added MCUXpresso for VS Code support for FRDM-MCXN947 and FRDM-MCXA153 | September 27<sup>th</sup> 2026 |

