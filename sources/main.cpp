//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// main.cpp
//
// Copyright 2022-2026 Angelo Rossi <angelo.rossi.homelab@gmail.com>
//
// Redistribution and use in source and binary forms, with or without
// modification, are permitted provided that the following conditions are met:
//
// 1. Redistributions of source code must retain the above copyright notice,
//    this list of conditions and the following disclaimer.
//
// 2. Redistributions in binary form must reproduce the above copyright notice,
//    this list of conditions and the following disclaimer in the documentation
//    and/or other materials provided with the distribution.
//
// 3. Neither the name of the copyright holder nor the names of its contributors
//    may be used to endorse or promote products derived from this software
//    without specific prior written permission.
//
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
// AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
// IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
// ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
// LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
// CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
// SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
// INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
// CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
// ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
// POSSIBILITY OF SUCH DAMAGE.

#include "main.hpp"

// System errors.
uint32_t nMSecs;
uint32_t nLocalTime;
uint32_t nTicks;
uint32_t nSharedCounter;
size_t nTableSize;
LOG::log< LOG_QUEUE_DEPTH > sSystemLogs;
QUEUE::queue< tTask, TASKS_QUEUE_DEPTH > sTasks;
KERNEL::tKernel sKernel;

// Core devices.
CORE::SCB sSCB_Device;
CORE::NVIC sNVIC_Device;
CORE::SYSTICK sSYSTICK_Device;
CORE::MPU sMPU_Device;
CORE::FPU sFPU_Device;

// Devices.
RCC::RCC sRCC_Device;
SYSCFG::SYSCFG sSYSCFG_Device;
PWR::PWR sPWR_Device;
FLASH::FLASH sFLASH_Device;
GPIO::GPIO sPORTA_Device('a');
GPIO::GPIO sPORTB_Device('b');
extern GPIO::GPIO sPORTC_Device;
GPIO::GPIO sPORTD_Device('d');
GPIO::GPIO sPORTE_Device('e');
GPIO::GPIO sPORTF_Device('f');
GPIO::GPIO sPORTG_Device('g');
GPIO::GPIO sPORTH_Device('h');
RTC::RTC sRTC_Device;
I2C::I2C sI2C4_Device(I2C::I2C4);
OTG_HS::OTG_HS sOTG_HS_Device;
OCTOSPIM::OCTOSPIM sOCTOSPIM_Device;
OCTOSPI::OCTOSPI sOCTOSPI2_Device(1);
LTDC::LTDC sLTDC_Device;

// Objects.
lock sLock;

// Global variables.
bool bUSBResetDone;
bool bUSBEnumerationDone;
USB::tUSB_DescriptorConfig sUSBDescriptorConfig = {
  9,
  0x02,
  32,
  1,
  1,
  0,
  (1 << 7),
  50
};
USB::tUSB_DescriptorInterface pUSBDescriptorInterfaces[] = {
  {
    9,
    0x04,
    0,
    0,
    2,
    0x0a,
    0x00,
    0x00,
    0
  },
};
USB::tUSB_DescriptorEndpoint pUSB_DescriptorEndpoints[] = {
  {
    7,
    0x05,
    (1 << 7) | 0x01,
    0x03,
    64,
    0xff
  },
  {
    7,
    0x05,
    0x01,
    0x03,
    64,
    0xff
  }
};
uint8_t pConfigurationBuffer[ 32 ] = { 0, };
uint8_t pEP0_Buffer[ 2 ][ 64 ] = { 0, };
uint16_t nSOFReceivedFrameNumber;
uint8_t pFrameBuffer[ 480 * 272 * 3 ];

// The main function.
int main(void)
{
  int nReturnValue = EXIT_FAILURE;
  tTasksList  pTasks[] = {
    { { "test1", 0x0001, 0x0000, 127, test1 }, &pTasks[ 1 ] },
    { { "test2", 0x0002, 0x0000, 127, test2 }, nullptr },
  };

  sNVIC_Device.init(&sSCB_Device);
  //PWR_Device.init(&sRCC_Device, &sSCB_Device);

  // Disable IRQs
  __disable_irq();

  // Call the clock system intitialization function.
  if(systemInit() < 0)
    Default_Handler();

  // Init global and shared variables.
  if(initVariables() < 0)
    Default_Handler();

  // Configure system devices.
  if(initSystemDevices() < 0)
    Default_Handler();

  // Configure some device.
  if(initDevices() < 0)
    Default_Handler();

  // Init the kernel and start tasks scheduler.
  init(&sKernel, pTasks);
  startScheduler(&sKernel);

  // Reenable IRQs
  __enable_irq();

  // Main loop.
  FOREVER {
    ;
  }
  return nReturnValue;
}

void test1(void *pData)
{
  uint32_t nOldTime;
  //
  FOREVER {
    if(sLock.acquire()) {
      sPORTC_Device.togglePort(GPIO::GPIO_PORT3);
      nSharedCounter++;
      sLock.release();
    }
    nOldTime = nMSecs;
    while((nMSecs - nOldTime) < 500)
      ;
  }
}

void test2(void *pData)
{
  uint32_t nOldTime;
  //
  FOREVER {
    if(sLock.acquire()) {
      sPORTC_Device.togglePort(GPIO::GPIO_PORT2);
      nSharedCounter++;
      sLock.release();
    }
    nOldTime = nMSecs;
    while((nMSecs - nOldTime) < 250)
      ;
  }
}

int initVariables(void)
{
  int nReturnValue = -1;
  //
  bUSBResetDone = false;
  bUSBEnumerationDone = false;
  nSOFReceivedFrameNumber = 0;
  nSharedCounter = 0;
  nMSecs = 0;
  nLocalTime = 0;
  nTicks = 0;
  nReturnValue = 0;
  return nReturnValue;
}

int initSystemDevices(void)
{
  int nReturnValue = -1;
  //
  // Enable clock and deassert reset for GPIOA.
  sRCC_Device.setPeripheralClockState(RCC::AHB4_BUS,			\
				      RCC::AHB4ENR_GPIOAEN,		\
				      ENABLE);
  sRCC_Device.setPeripheralResetState(RCC::AHB4_BUS,			\
				      RCC::AHB4RSTR_GPIOARST,		\
				      ENABLE);
  sRCC_Device.setPeripheralResetState(RCC::AHB4_BUS,			\
				      RCC::AHB4RSTR_GPIOARST,		\
				      DISABLE);

  // Enable clock and deassert reset for GPIOB.
  sRCC_Device.setPeripheralClockState(RCC::AHB4_BUS,	      \
				      RCC::AHB4ENR_GPIOBEN, \
				      ENABLE);
  sRCC_Device.setPeripheralResetState(RCC::AHB4_BUS,		\
				      RCC::AHB4RSTR_GPIOBRST, \
				      ENABLE);
  sRCC_Device.setPeripheralResetState(RCC::AHB4_BUS,		\
				      RCC::AHB4RSTR_GPIOBRST, \
				      DISABLE);

  // Enable clock and deassert reset for GPIOC.
  sRCC_Device.setPeripheralClockState(RCC::AHB4_BUS,	      \
				      RCC::AHB4ENR_GPIOCEN, \
				      ENABLE);
  sRCC_Device.setPeripheralResetState(RCC::AHB4_BUS,		\
				      RCC::AHB4RSTR_GPIOCRST, \
				      ENABLE);
  sRCC_Device.setPeripheralResetState(RCC::AHB4_BUS,		\
				      RCC::AHB4RSTR_GPIOCRST, \
				      DISABLE);

  // Enable clock and deassert reset for GPIOD.
  sRCC_Device.setPeripheralClockState(RCC::AHB4_BUS,	      \
				      RCC::AHB4ENR_GPIODEN, \
				      ENABLE);
  sRCC_Device.setPeripheralResetState(RCC::AHB4_BUS,		\
				      RCC::AHB4RSTR_GPIODRST, \
				      ENABLE);
  sRCC_Device.setPeripheralResetState(RCC::AHB4_BUS,		\
				      RCC::AHB4RSTR_GPIODRST, \
				      DISABLE);

  // Enable clock and deassert reset for GPIOE.
  sRCC_Device.setPeripheralClockState(RCC::AHB4_BUS,	      \
				      RCC::AHB4ENR_GPIOEEN, \
				      ENABLE);
  sRCC_Device.setPeripheralResetState(RCC::AHB4_BUS,		\
				      RCC::AHB4RSTR_GPIOERST, \
				      ENABLE);
  sRCC_Device.setPeripheralResetState(RCC::AHB4_BUS,		\
				      RCC::AHB4RSTR_GPIOERST, \
				      DISABLE);

  // Enable clock and deassert reset for GPIOF.
  sRCC_Device.setPeripheralClockState(RCC::AHB4_BUS,	      \
				      RCC::AHB4ENR_GPIOFEN, \
				      ENABLE);
  sRCC_Device.setPeripheralResetState(RCC::AHB4_BUS,		\
				      RCC::AHB4RSTR_GPIOFRST, \
				      ENABLE);
  sRCC_Device.setPeripheralResetState(RCC::AHB4_BUS,		\
				      RCC::AHB4RSTR_GPIOFRST, \
				      DISABLE);

  // Enable clock and deassert reset for GPIOG.
  sRCC_Device.setPeripheralClockState(RCC::AHB4_BUS,	      \
				      RCC::AHB4ENR_GPIOGEN, \
				      ENABLE);
  sRCC_Device.setPeripheralResetState(RCC::AHB4_BUS,		\
				      RCC::AHB4RSTR_GPIOGRST, \
				      ENABLE);
  sRCC_Device.setPeripheralResetState(RCC::AHB4_BUS,		\
				      RCC::AHB4RSTR_GPIOGRST, \
				      DISABLE);

  // Enable clock and deassert reset for GPIOH.
  sRCC_Device.setPeripheralClockState(RCC::AHB4_BUS,	      \
				      RCC::AHB4ENR_GPIOHEN, \
				      ENABLE);
  sRCC_Device.setPeripheralResetState(RCC::AHB4_BUS,		\
				      RCC::AHB4RSTR_GPIOHRST, \
				      ENABLE);
  sRCC_Device.setPeripheralResetState(RCC::AHB4_BUS,		\
				      RCC::AHB4RSTR_GPIOHRST, \
				      DISABLE);

  // PA3  = LCD B5
  // PA4  = LCD VSYNC
  // PA6  = LCD G2
  // PA8  = LCD B3
  // PA9  = 5 V power (default configuration)
  // PA10 = USB ID
  // PA11 = USB differential pair M
  // PA12 = USB differential pair P
  // PA13 = STLINK
  // PA14 = STLINK
  // PA15 = STLINK
  sPORTA_Device.init((GPIO::tPortNames) (GPIO::GPIO_PORT3 |		\
					 GPIO::GPIO_PORT4 |		\
					 GPIO::GPIO_PORT6),		\
		     GPIO::GPIO_ALTERNATE_FUNCTION_MODE,		\
		     GPIO::GPIO_AF14,					\
		     GPIO::GPIO_PUSH_PULL,				\
		     GPIO::GPIO_NO_PULL_UP_PULL_DOWN,			\
		     GPIO::GPIO_VERY_HIGH_SPEED);
  sPORTA_Device.init((GPIO::tPortNames) GPIO::GPIO_PORT8,		\
		     GPIO::GPIO_ALTERNATE_FUNCTION_MODE,		\
		     GPIO::GPIO_AF13,					\
		     GPIO::GPIO_PUSH_PULL,				\
		     GPIO::GPIO_NO_PULL_UP_PULL_DOWN,			\
		     GPIO::GPIO_VERY_HIGH_SPEED);
  sPORTA_Device.init(GPIO::GPIO_PORT9,				\
		     GPIO::GPIO_INPUT_MODE,				\
		     GPIO::GPIO_NO_PULL_UP_PULL_DOWN);
  sPORTA_Device.init((GPIO::tPortNames) (GPIO::GPIO_PORT10 |		\
					 GPIO::GPIO_PORT11 |		\
					 GPIO::GPIO_PORT12),		\
		     GPIO::GPIO_ALTERNATE_FUNCTION_MODE,		\
		     GPIO::GPIO_AF10,					\
		     GPIO::GPIO_PUSH_PULL,				\
		     GPIO::GPIO_NO_PULL_UP_PULL_DOWN,			\
		     GPIO::GPIO_VERY_HIGH_SPEED);
  sPORTA_Device.init((GPIO::tPortNames) (GPIO::GPIO_PORT13 |   \
					 GPIO::GPIO_PORT14 |   \
					 GPIO::GPIO_PORT15),   \
		     GPIO::GPIO_ALTERNATE_FUNCTION_MODE,       \
		     GPIO::GPIO_AF0_SYSTEM,		       \
		     GPIO::GPIO_PUSH_PULL,		       \
		     GPIO::GPIO_NO_PULL_UP_PULL_DOWN);

  // PB0  = LCD G1
  // PB1  = LCD G0
  // PB3  = STLINK
  // PB4  = STLINK
  // PB8  = LCD B6
  // PB9  = LCD B7
  sPORTB_Device.init((GPIO::tPortNames) (GPIO::GPIO_PORT3 |    \
					 GPIO::GPIO_PORT4),    \
		     GPIO::GPIO_ALTERNATE_FUNCTION_MODE,       \
		     GPIO::GPIO_AF0_SYSTEM,		       \
		     GPIO::GPIO_PUSH_PULL,		       \
		     GPIO::GPIO_NO_PULL_UP_PULL_DOWN);
  sPORTB_Device.init((GPIO::tPortNames) (GPIO::GPIO_PORT0 |    \
					 GPIO::GPIO_PORT1 |    \
					 GPIO::GPIO_PORT8 |    \
					 GPIO::GPIO_PORT9),    \
		     GPIO::GPIO_ALTERNATE_FUNCTION_MODE,       \
		     GPIO::GPIO_AF14,			       \
		     GPIO::GPIO_PUSH_PULL,		       \
		     GPIO::GPIO_NO_PULL_UP_PULL_DOWN,
		     GPIO::GPIO_VERY_HIGH_SPEED);

  // PC2  = LD2 LED
  // PC3  = LD1 LED
  // PC6  = LCD HSYNC
  // PC7  = LCD G6
  sPORTC_Device.init((GPIO::tPortNames) (GPIO::GPIO_PORT2 |		\
					 GPIO::GPIO_PORT3),		\
		     GPIO::GPIO_GENERAL_PURPOSE_OUTPUT_MODE,		\
		     GPIO::GPIO_PUSH_PULL,				\
		     GPIO::GPIO_NO_PULL_UP_PULL_DOWN,			\
		     GPIO::GPIO_VERY_HIGH_SPEED);
  sPORTC_Device.init((GPIO::tPortNames) (GPIO::GPIO_PORT6 | 		\
					 GPIO::GPIO_PORT7),		\
		     GPIO::GPIO_ALTERNATE_FUNCTION_MODE,		\
		     GPIO::GPIO_AF14,					\
		     GPIO::GPIO_PUSH_PULL,				\
		     GPIO::GPIO_NO_PULL_UP_PULL_DOWN,			\
		     GPIO::GPIO_VERY_HIGH_SPEED);

  // PD0  = LCD B1
  // PD3  = LCD G7
  // PD6  = LCD B2
  // PD10 = LCD DISP
  sPORTD_Device.init((GPIO::tPortNames) (GPIO::GPIO_PORT0 |		\
					 GPIO::GPIO_PORT3 |		\
					 GPIO::GPIO_PORT6),		\
		     GPIO::GPIO_ALTERNATE_FUNCTION_MODE,		\
		     GPIO::GPIO_AF14,					\
		     GPIO::GPIO_PUSH_PULL,				\
		     GPIO::GPIO_NO_PULL_UP_PULL_DOWN,			\
		     GPIO::GPIO_VERY_HIGH_SPEED);
  sPORTD_Device.init((GPIO::tPortNames) GPIO::GPIO_PORT10,		\
		     GPIO::GPIO_GENERAL_PURPOSE_OUTPUT_MODE,		\
		     GPIO::GPIO_PUSH_PULL,				\
		     GPIO::GPIO_NO_PULL_UP_PULL_DOWN,			\
		     GPIO::GPIO_VERY_HIGH_SPEED);

  // PE0 =  LCD R0
  // PE1 =  LCD R6
  // PE11 = LCD G3
  // PE12 = LCD B4
  // PE13 = LCD DE
  // PE15 = LCD R7
  sPORTE_Device.init((GPIO::tPortNames) GPIO::GPIO_PORT13,		\
		     GPIO::GPIO_GENERAL_PURPOSE_OUTPUT_MODE,		\
		     GPIO::GPIO_PUSH_PULL,				\
		     GPIO::GPIO_NO_PULL_UP_PULL_DOWN,			\
		     GPIO::GPIO_VERY_HIGH_SPEED);
  sPORTE_Device.init((GPIO::tPortNames) (GPIO::GPIO_PORT0 |	\
					 GPIO::GPIO_PORT1 |	\
					 GPIO::GPIO_PORT11 |	\
					 GPIO::GPIO_PORT12 |	\
					 GPIO::GPIO_PORT15),	\
		     GPIO::GPIO_ALTERNATE_FUNCTION_MODE,	\
		     GPIO::GPIO_AF14,				\
		     GPIO::GPIO_PUSH_PULL,			\
		     GPIO::GPIO_NO_PULL_UP_PULL_DOWN,		\
		     GPIO::GPIO_VERY_HIGH_SPEED);

  // PF14 = LCD I2C4 SCL
  // PF15 = LCD I2C4 SDA
  sPORTF_Device.init((GPIO::tPortNames) (GPIO::GPIO_PORT14 |		\
                                         GPIO::GPIO_PORT15),		\
		     GPIO::GPIO_ALTERNATE_FUNCTION_MODE,		\
		     GPIO::GPIO_AF4,					\
		     GPIO::GPIO_PUSH_PULL,				\
		     GPIO::GPIO_NO_PULL_UP_PULL_DOWN,			\
		     GPIO::GPIO_VERY_HIGH_SPEED);

  // PG2  = CTP INT
  // PG7  = LCD CLK
  // PG14 = LCD B0
  // PG15 = LCD BL CTRL
  sPORTG_Device.init((GPIO::tPortNames) (GPIO::GPIO_PORT7 |    \
					 GPIO::GPIO_PORT14),   \
		     GPIO::GPIO_ALTERNATE_FUNCTION_MODE,       \
		     GPIO::GPIO_AF14,			       \
		     GPIO::GPIO_PUSH_PULL,		       \
		     GPIO::GPIO_NO_PULL_UP_PULL_DOWN,	       \
		     GPIO::GPIO_VERY_HIGH_SPEED);
  sPORTG_Device.init((GPIO::tPortNames) GPIO::GPIO_PORT15,		\
		     GPIO::GPIO_GENERAL_PURPOSE_OUTPUT_MODE,		\
		     GPIO::GPIO_PUSH_PULL,				\
		     GPIO::GPIO_NO_PULL_UP_PULL_DOWN,			\
		     GPIO::GPIO_VERY_HIGH_SPEED);

  // PH3  = LCD R1
  // PH4  = LCD G5
  // PH6  = LCD RST
  // PH8  = LCD R2
  // PH9  = LCD R3
  // PH10 = LCD R4
  // PH11 = LCD R5
  // PH15 = LCD G4
  sPORTH_Device.init((GPIO::tPortNames) (GPIO::GPIO_PORT3 |	\
					 GPIO::GPIO_PORT8 |	\
					 GPIO::GPIO_PORT9 |	\
					 GPIO::GPIO_PORT10 |	\
					 GPIO::GPIO_PORT11 |	\
					 GPIO::GPIO_PORT15),	\
		     GPIO::GPIO_ALTERNATE_FUNCTION_MODE,	\
		     GPIO::GPIO_AF14,				\
		     GPIO::GPIO_PUSH_PULL,			\
		     GPIO::GPIO_NO_PULL_UP_PULL_DOWN,		\
		     GPIO::GPIO_VERY_HIGH_SPEED);
  sPORTH_Device.init((GPIO::tPortNames) GPIO::GPIO_PORT4, 	\
		     GPIO::GPIO_ALTERNATE_FUNCTION_MODE,	\
		     GPIO::GPIO_AF9,				\
		     GPIO::GPIO_PUSH_PULL,			\
		     GPIO::GPIO_NO_PULL_UP_PULL_DOWN,		\
		     GPIO::GPIO_VERY_HIGH_SPEED);
  sPORTH_Device.init((GPIO::tPortNames) GPIO::GPIO_PORT6,		\
		     GPIO::GPIO_GENERAL_PURPOSE_OUTPUT_MODE,		\
		     GPIO::GPIO_PUSH_PULL,				\
		     GPIO::GPIO_NO_PULL_UP_PULL_DOWN,			\
		     GPIO::GPIO_VERY_HIGH_SPEED);

  // I2C4 device configuration.
  // Clock and reset deassertion.
  sRCC_Device.setPeripheralClockState(RCC::APB4_BUS,			\
				      RCC::APB4ENR_I2C4EN,		\
				      ENABLE);
  sRCC_Device.setPeripheralResetState(RCC::APB4_BUS,			\
				      RCC::APB4RSTR_I2C4RST,		\
				      ENABLE);
  sRCC_Device.setPeripheralResetState(RCC::APB4_BUS,			\
				      RCC::APB4RSTR_I2C4RST,		\
				      DISABLE);
  sI2C4_Device.init(I2C::I2C_MASTER_TRANSMITTER,	\
		    ENABLE,				\
		    I2C::I2C_DIGITAL_FILTER_DISABLED,	\
		    0,				\
		    0,				\
		    0,				\
		    0,				\
		    0,				\
		    DISABLE);
  // OTG_HS device configuration.
  // Clock and reset deassertion.
  sRCC_Device.setPeripheralClockState(RCC::AHB1_BUS,			\
				      RCC::AHB1ENR_USB1OTGHSEN,	\
				      ENABLE);
  sRCC_Device.setPeripheralResetState(RCC::AHB1_BUS,			\
				      RCC::AHB1RSTR_USB1OTGRST,	\
				      ENABLE);
  sRCC_Device.setPeripheralResetState(RCC::AHB1_BUS,			\
				      RCC::AHB1RSTR_USB1OTGRST,	\
				      DISABLE);

  // USB OTG IRQ enable.
  sNVIC_Device.setPriority(OTG_HS_IRQn, 6U);
  sNVIC_Device.enableIRQ(OTG_HS_IRQn);

  // Initialize the USB OTG device.
  sOTG_HS_Device.init();

  // LTDC device configuration.
  // Clock and reset deassertion.
  // LCD BL CTRL = PG15
  // LCD DE      = PE13
  // LCD DISP    = PD10
  // LCD RST     = PH6
  sRCC_Device.setPeripheralClockState(RCC::APB3_BUS,			\
				      RCC::APB3ENR_LTDCEN,		\
				      ENABLE);
  sRCC_Device.setPeripheralResetState(RCC::APB3_BUS,			\
				      RCC::APB3RSTR_LTDCRST,		\
				      ENABLE);
  sRCC_Device.setPeripheralResetState(RCC::APB3_BUS,			\
				      RCC::APB3RSTR_LTDCRST,		\
				      DISABLE);

  // Enable the RNG device.
  sRCC_Device.setPeripheralClockState(RCC::AHB2_BUS,			\
				      RCC::AHB2ENR_RNGEN,		\
				      ENABLE);
  sRCC_Device.setPeripheralResetState(RCC::AHB2_BUS,			\
				      RCC::AHB2RSTR_RNGRST,		\
				      ENABLE);
  sRCC_Device.setPeripheralResetState(RCC::AHB2_BUS,			\
				      RCC::AHB2RSTR_RNGRST,		\
				      DISABLE);

  // exit.
  nReturnValue = 0;
  return nReturnValue;
}

int initDevices(void)
{
  int nReturnValue = -1;
  uint32_t nWidth = 480;
  uint32_t nHeight = 272;
  LTDC::tLTDC_GCR sTempLTDC_GCR;
  LTDC::tLTDC_SSCR sTempLTDC_SSCR;
  LTDC::tLTDC_BPCR sTempLTDC_BPCR;
  LTDC::tLTDC_AWCR sTempLTDC_AWCR;
  LTDC::tLTDC_TWCR sTempLTDC_TWCR;

  // Reset the display.
  LCD_RST_PORT.setPort(LCD_RST_PIN, SET);
  LCD_RST_PORT.setPort(LCD_RST_PIN, RESET);

  // Enable the display.
  LCD_DISP_PORT.setPort(LCD_DISP_PIN, SET);

  // Data enable.
  LCD_DE_PORT.setPort(LCD_DE_PIN, SET);

  // Backlight on.
  LCD_BL_CTRL_PORT.setPort(LCD_BL_CTRL_PIN, SET);

  // LTDC programming procedure (RM0468 pag. 1403)
  /*
   * 1.  Enables the LTDC clock in the RCC register (done in initSystemDevices);
   * 2.  Configure the required pixel clock following the panel datasheet;
   * 3.  Configure the synchronous timings: VSYNC, HSYNC, vertical and horizontal
   *     back porch, active data area and the front porch timings following the panel datasheet as
   *     described in the Section 38.4.1;
   * 4.  Configure the synchronous signals and clock polarity in the LTDC_GCR register;
   * 5.  If needed, configure the background color in the LTDC_BCCR register;
   * 6.  Configure the needed interrupts in the LTDC_IER and LTDC_LIPCR register;
   * 7.  Configure the layer1/2 parameters by:
   *     - programming the layer window horizontal and vertical position in the
   *       LTDC_LxWHPCR and LTDC_WVPCR registers. The layer window must be in the
   *       active data area;
   *     - programming the pixel input format in the LTDC_LxPFCR register;
   *     - programming the color frame buffer start address in the LTDC_LxCFBAR register;
   *     - programming the line length and pitch of the color frame buffer in the
   *       LTDC_LxCFBNLR register;
   *     - if needed, loading the CLUT with the RGB values and its address in the
   *       LTDC_LxCLUTWR register;
   *     - if needed, configuring the default color and the blending factors respectively in the
   *       LTDC_LxDCCR and LTDC_LxBFCR registers;
   * 8.  Enable layer1/2 and if needed the CLUT in the LTDC_LxCR register;
   * 9.  If needed, enable dithering and color keying respectively in the LTDC_GCR and
   *     LTDC_LxCKCR registers. They can be also enabled on the fly;
   * 10. Reload the shadow registers to active register through the LTDC_SRCR register;
   * 11. Enable the LTDC controller in the LTDC_GCR register;
   * 12. All layer parameters can be modified on the fly except the CLUT. The new configuration
   *     must be either reloaded immediately or during vertical blanking period by configuring
   *     the LTDC_SRCR register.
   */
  //
  sTempLTDC_GCR.GCR = sLTDC_Device.getGCR() -> GCR;
  sTempLTDC_GCR.PCPOL = 0;
  sTempLTDC_GCR.DEPOL = 0;
  sTempLTDC_GCR.VSPOL = 0;
  sTempLTDC_GCR.HSPOL = 0;
  sLTDC_Device.getGCR() -> GCR = sTempLTDC_GCR.GCR;
  //
  sTempLTDC_SSCR.SSCR = sLTDC_Device.getSSCR() -> SSCR;
  sTempLTDC_SSCR.VSH = RK043FN48H_VSYNC - 1;
  sTempLTDC_SSCR.HSW = RK043FN48H_HSYNC - 1;
  sLTDC_Device.getSSCR() -> SSCR = sTempLTDC_SSCR.SSCR;
  //
  sTempLTDC_BPCR.BPCR = sLTDC_Device.getBPCR() -> BPCR;
  sTempLTDC_BPCR.AVBP = RK043FN48H_VSYNC + RK043FN48H_VBP - 1;
  sTempLTDC_BPCR.AHBP = (RK043FN48H_HSYNC + (RK043FN48H_HBP - 11) - 1);
  sLTDC_Device.getBPCR() -> BPCR = sTempLTDC_BPCR.BPCR;
  //
  sTempLTDC_AWCR.AWCR = sLTDC_Device.getAWCR() -> AWCR;
  sTempLTDC_AWCR.AAH = RK043FN48H_VSYNC + nHeight + RK043FN48H_VBP - 1;
  sTempLTDC_AWCR.AAW = RK043FN48H_HSYNC + nWidth + RK043FN48H_HBP - 1;
  sLTDC_Device.getAWCR() -> AWCR = sTempLTDC_AWCR.AWCR;
  //
  sTempLTDC_TWCR.TWCR = sLTDC_Device.getTWCR() -> TWCR;
  sTempLTDC_TWCR.TOTALH = RK043FN48H_VSYNC + nHeight + RK043FN48H_VBP + RK043FN48H_VFP - 1;
  sTempLTDC_TWCR.TOTALW = RK043FN48H_HSYNC + nWidth + (RK043FN48H_HBP - 11) + RK043FN48H_HFP - 1;
  sLTDC_Device.getTWCR() -> TWCR = sTempLTDC_TWCR.TWCR;
  //
  sLTDC_Device.enableInterrupt(LTDC::LTDC_LINE_INTERRUPT |		\
			       LTDC::LTDC_TRANSFER_ERROR_INTERRUPT |	\
			       LTDC::LTDC_REGISTER_RELOAD_INTERRUPT);
  sNVIC_Device.setPriority(LTDC_IRQn, 15U);
  sNVIC_Device.enableIRQ(LTDC_IRQn);
  sNVIC_Device.setPriority(LTDC_ERR_IRQn, 15U);
  sNVIC_Device.enableIRQ(LTDC_ERR_IRQn);
  //
  sTempLTDC_GCR.GCR = sLTDC_Device.getGCR() -> GCR;
  sTempLTDC_GCR.LTDCEN = 1;
  sLTDC_Device.getGCR() -> GCR = sTempLTDC_GCR.GCR;

  // Set background color
  sLTDC_Device.setBackgroundColor(0x00, 0x00, 0x00);
  nReturnValue = 0;
  //
  return nReturnValue;
}

void OTG_HS_IRQHandler(void)
{
  OTG_HS::tOTG_GINTSTS sTempGINTSTS;
  OTG_HS::tOTG_DSTS sTempDSTS;
  //
  sTempGINTSTS.GINTSTS = sOTG_HS_Device.getGINTSTS() -> GINTSTS;
  if(sTempGINTSTS.SOF == 1) {
    sTempDSTS.DSTS = sOTG_HS_Device.getDSTS() -> DSTS;
    nSOFReceivedFrameNumber = sTempDSTS.FNSOF;
  }
  if(sTempGINTSTS.USBRST == 1) {
    USB::USB_EndpointInit(sOTG_HS_Device);
  }
  if(sTempGINTSTS.ENUMDNE == 1) {
    USB::USB_InitOnEnumeration(sOTG_HS_Device);
  }
  sOTG_HS_Device.getGINTSTS() -> GINTSTS = sTempGINTSTS.GINTSTS;
}

void WWDG1_IRQHandler(void)
{
  ;
}

void LTDC_IRQHandler(void)
{
  sLTDC_Device.getICR() -> ICR = sLTDC_Device.getISR() -> ISR;
  sLTDC_Device.getLIPCR() -> LIPOS = 512;
  sLTDC_Device.getSRCR() -> VBR = 1;
}

void LTDC_ERR_IRQHandler(void)
{
  ;
}

// end of file main.cpp
