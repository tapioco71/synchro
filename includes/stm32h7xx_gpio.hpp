//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_gpio.hpp
//
// Copyright 2022-2024 Angelo Rossi <angelo.rossi.homelab@gmail.com>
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

#ifndef __STM32H7XX_GPIO_HPP
#define __STM32H7XX_GPIO_HPP

#include <cstdarg>
#include <cstdint>
#include <cinttypes>

#include "utilities.hpp"
#include "queue.hpp"
#include "error.hpp"
#include "stm32h7xx.hpp"
#include "core_cm7.hpp"
#include "stm32h7xx_it.hpp"
#include "stm32h7xx_rcc.hpp"

#define IS_GPIO_PORT_NAME(n) ((n >= 0x0000) &&	\
			      (n <= 0xffff))

#define GPIOA_BASE ((uint32_t) (AHB4BUS_BASE + 0x0000))
#define GPIOB_BASE ((uint32_t) (AHB4BUS_BASE + 0x0400))
#define GPIOC_BASE ((uint32_t) (AHB4BUS_BASE + 0x0800))
#define GPIOD_BASE ((uint32_t) (AHB4BUS_BASE + 0x0c00))
#define GPIOE_BASE ((uint32_t) (AHB4BUS_BASE + 0x1000))
#define GPIOF_BASE ((uint32_t) (AHB4BUS_BASE + 0x1400))
#define GPIOG_BASE ((uint32_t) (AHB4BUS_BASE + 0x1800))
#define GPIOH_BASE ((uint32_t) (AHB4BUS_BASE + 0x1c00))
#define GPIOJ_BASE ((uint32_t) (AHB4BUS_BASE + 0x2400))
#define GPIOK_BASE ((uint32_t) (AHB4BUS_BASE + 0x2800))

#ifdef __cplusplus
extern "C" {
#endif

  namespace GPIO {

    //
    // GPIO Peripheral.
    //

    // Registers offset.
    enum tagRegistersOffsets {
      GPIO_MODER = 0x00,
      GPIO_OTYPER = 0x04,
      GPIO_OSPEEDR = 0x08,
      GPIO_PUPDR = 0x0c,
      GPIO_IDR = 0x10,
      GPIO_ODR = 0x14,
      GPIO_BSRR = 0x18,
      GPIO_LCKR = 0x1c,
      GPIO_AFRL = 0x20,
      GPIO_AFRH = 0x24
    };

    typedef enum tagRegistersOffsets tRegistersOffsets;

    enum tagPortNames {
      GPIO_PORT_NONE = 0x0000,
      GPIO_PORT0 = 0x0001,
      GPIO_PORT1 = 0x0002,
      GPIO_PORT2 = 0x0004,
      GPIO_PORT3 = 0x0008,
      GPIO_PORT4 = 0x0010,
      GPIO_PORT5 = 0x0020,
      GPIO_PORT6 = 0x0040,
      GPIO_PORT7 = 0x0080,
      GPIO_PORT8 = 0x0100,
      GPIO_PORT9 = 0x0200,
      GPIO_PORT10 = 0x0400,
      GPIO_PORT11 = 0x0800,
      GPIO_PORT12 = 0x1000,
      GPIO_PORT13 = 0x2000,
      GPIO_PORT14 = 0x4000,
      GPIO_PORT15 = 0x8000,
      GPIO_PORTA = 0x00ff,
      GPIO_PORTB = 0xff00,
      GPIO_PORT_ALL = 0xffff
    };

    typedef enum tagPortNames tPortNames;

    enum tagPortModes {
      GPIO_INPUT_MODE = 0x00,
      GPIO_GENERAL_PURPOSE_OUTPUT_MODE = 0x01,
      GPIO_ALTERNATE_FUNCTION_MODE = 0x02,
      GPIO_ANALOG_MODE = 0x03
    };

    typedef enum tagPortModes tPortModes;

    enum tagOutputTypes {
      GPIO_PUSH_PULL = 0x00,
      GPIO_OPEN_DRAIN = 0x01
    };

    typedef enum tagOutputTypes tOutputTypes;

    enum tagSpeedModes {
      GPIO_LOW_SPEED = 0x00,
      GPIO_MEDIUM_SPEED = 0x01,
      GPIO_HIGH_SPEED = 0x02,
      GPIO_VERY_HIGH_SPEED = 0x03
    };

    typedef enum tagSpeedModes tSpeedModes;

    enum tagPullupModes {
      GPIO_NO_PULL_UP_PULL_DOWN = 0x00,
      GPIO_PULL_UP = 0x01,
      GPIO_PULL_DOWN = 0x02,
      GPIO_PULL_UP_DOWN_RESERVED = 0x03
    };

    typedef enum tagPullupModes tPullupModes;

    enum tagAlternateFunctions {
      GPIO_AF0 = 0x00,
      GPIO_AF1,
      GPIO_AF2,
      GPIO_AF3,
      GPIO_AF4,
      GPIO_AF5,
      GPIO_AF6,
      GPIO_AF7,
      GPIO_AF8,
      GPIO_AF9,
      GPIO_AF10,
      GPIO_AF11,
      GPIO_AF12,
      GPIO_AF13,
      GPIO_AF14,
      GPIO_AF15,

      // AF0
      GPIO_AF0_SYSTEM = 0x00,

      // AF1
      GPIO_AF1_FMC_LPTIM1_SAI4_TIM16_17_1X_2X,

      // AF2
      GPIO_AF2_FDCAN3_PDM_SAI1_TIM3_4_5_12_15,

      // AF3
      GPIO_AF3_DFSDM1_LCD_LPTIM2_3_4_5_LPUART1_OCTOSPIM_P1_2_TIM8,

      // AF4
      GPIO_AF4_CEC_DCMI_PSSI_DFSDM1_I2C1_2_3_4_5_LPTIM2_OCTOSPIM_P1_TIM15_USART1_10,

      // AF5
      GPIO_AF5_CEC_FDCAN3_SPI1_3_4_5_6_I2S2_3,

      // AF6
      GPIO_AF6_DFSDM1_I2C4_5_OCTOSPIM_P1_SAI1_SPI3_I2S3_UART4,

      // AF7
      GPIO_AF7_SDMMC1_SPI2_3_6_I2S2_3_UART7_USART1_2_3_6,

      // AF8
      GPIO_AF8_LPUART1_SAI4_SDMMC1_SPDIFRX1_SPI6_UART4_5_8,

      // AF9
      GPIO_AF9_FDCAN1_2_FMC_LCD_OCTOSPIM_P1_2_SAI4_SDMMC2_SPDIFRX1_TIM13_14,

      // AF10
      GPIO_AF10_CRS_FMC_LCD_OCTOSPIM_P1_OTG1_FS_OTG1_HS_SAI4_SDMMC2_TIM8,

      // AF11
      GPIO_AF11_DFSDM1_ETH_I2C4_LCD_MDIOS_OCTOSPIM_P1_SDMMC2_SWPMI1_TIM1X_8_UART7_9_USART10,

      // AF12
      GPIO_AF12_FMC_LCD_MDIOS_OCTOSPIM_P1_SDMMC1_TIM1X_8,

      // AF13
      GPIO_AF13_COMP_DCMI_PSSI_LCD_TIM1X_23,

      // AF14
      GPIO_AF14_LCD_TIM24_UART5,

      // AF15
      GPIO_AF15_SYSTEM
    };

    typedef enum tagAlternateFunctions tAlternateFunctions;

    union tagGPIO_MODER {
      __IO uint32_t MODER;
      __IO struct {
	uint32_t MODER0 : 2;
	uint32_t MODER1 : 2;
	uint32_t MODER2 : 2;
	uint32_t MODER3 : 2;
	uint32_t MODER4 : 2;
	uint32_t MODER5 : 2;
	uint32_t MODER6 : 2;
	uint32_t MODER7 : 2;
	uint32_t MODER8 : 2;
	uint32_t MODER9 : 2;
	uint32_t MODER10 : 2;
	uint32_t MODER11 : 2;
	uint32_t MODER12 : 2;
	uint32_t MODER13 : 2;
	uint32_t MODER14 : 2;
	uint32_t MODER15 : 2;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagGPIO_MODER tGPIO_MODER;

    union tagGPIO_OTYPER {
      __IO uint32_t OTYPER;
      __IO struct {
	uint32_t OTYPER0 : 1;
	uint32_t OTYPER1 : 1;
	uint32_t OTYPER2 : 1;
	uint32_t OTYPER3 : 1;
	uint32_t OTYPER4 : 1;
	uint32_t OTYPER5 : 1;
	uint32_t OTYPER6 : 1;
	uint32_t OTYPER7 : 1;
	uint32_t OTYPER8 : 1;
	uint32_t OTYPER9 : 1;
	uint32_t OTYPER10 : 1;
	uint32_t OTYPER11 : 1;
	uint32_t OTYPER12 : 1;
	uint32_t OTYPER13 : 1;
	uint32_t OTYPER14 : 1;
	uint32_t OTYPER15 : 1;
	uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagGPIO_OTYPER tGPIO_OTYPER;

    union tagGPIO_OSPEEDR {
      __IO uint32_t OSPEEDR;
      __IO struct {
	uint32_t OSPEEDR0 : 2;
	uint32_t OSPEEDR1 : 2;
	uint32_t OSPEEDR2 : 2;
	uint32_t OSPEEDR3 : 2;
	uint32_t OSPEEDR4 : 2;
	uint32_t OSPEEDR5 : 2;
	uint32_t OSPEEDR6 : 2;
	uint32_t OSPEEDR7 : 2;
	uint32_t OSPEEDR8 : 2;
	uint32_t OSPEEDR9 : 2;
	uint32_t OSPEEDR10 : 2;
	uint32_t OSPEEDR11 : 2;
	uint32_t OSPEEDR12 : 2;
	uint32_t OSPEEDR13 : 2;
	uint32_t OSPEEDR14 : 2;
	uint32_t OSPEEDR15 : 2;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagGPIO_OSPEEDR tGPIO_OSPEEDR;

    union tagGPIO_PUPDR {
      __IO uint32_t PUPDR;
      __IO struct {
	uint32_t PUPDR0 : 2;
	uint32_t PUPDR1 : 2;
	uint32_t PUPDR2 : 2;
	uint32_t PUPDR3 : 2;
	uint32_t PUPDR4 : 2;
	uint32_t PUPDR5 : 2;
	uint32_t PUPDR6 : 2;
	uint32_t PUPDR7 : 2;
	uint32_t PUPDR8 : 2;
	uint32_t PUPDR9 : 2;
	uint32_t PUPDR10 : 2;
	uint32_t PUPDR11 : 2;
	uint32_t PUPDR12 : 2;
	uint32_t PUPDR13 : 2;
	uint32_t PUPDR14 : 2;
	uint32_t PUPDR15 : 2;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagGPIO_PUPDR tGPIO_PUPDR;

    union tagGPIO_IDR {
      __IO uint32_t IDR;
      __IO struct {
	uint32_t IDR0 : 1;
	uint32_t IDR1 : 1;
	uint32_t IDR2 : 1;
	uint32_t IDR3 : 1;
	uint32_t IDR4 : 1;
	uint32_t IDR5 : 1;
	uint32_t IDR6 : 1;
	uint32_t IDR7 : 1;
	uint32_t IDR8 : 1;
	uint32_t IDR9 : 1;
	uint32_t IDR10 : 1;
	uint32_t IDR11 : 1;
	uint32_t IDR12 : 1;
	uint32_t IDR13 : 1;
	uint32_t IDR14 : 1;
	uint32_t IDR15 : 1;
	uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagGPIO_IDR tGPIO_IDR;

    union tagGPIO_ODR {
      __IO uint32_t ODR;
      __IO struct {
	uint32_t ODR0 : 1;
	uint32_t ODR1 : 1;
	uint32_t ODR2 : 1;
	uint32_t ODR3 : 1;
	uint32_t ODR4 : 1;
	uint32_t ODR5 : 1;
	uint32_t ODR6 : 1;
	uint32_t ODR7 : 1;
	uint32_t ODR8 : 1;
	uint32_t ODR9 : 1;
	uint32_t ODR10 : 1;
	uint32_t ODR11 : 1;
	uint32_t ODR12 : 1;
	uint32_t ODR13 : 1;
	uint32_t ODR14 : 1;
	uint32_t ODR15 : 1;
	uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagGPIO_ODR tGPIO_ODR;

    union tagGPIO_BSRR {
      __IO uint32_t BSRR;
      __IO struct {
	uint32_t BS : 16;
	uint32_t BR : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagGPIO_BSRR tGPIO_BSRR;

    union tagGPIO_LCKR {
      __IO uint32_t LCKR;
      __IO struct {
	uint32_t LCK : 16;
	uint32_t LCKK : 1;
	uint32_t : 15;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagGPIO_LCKR tGPIO_LCKR;

    union tagGPIO_AFRL {
      __IO uint32_t AFRL;
      __IO struct {
	uint32_t AFRL0 : 4;
	uint32_t AFRL1 : 4;
	uint32_t AFRL2 : 4;
	uint32_t AFRL3 : 4;
	uint32_t AFRL4 : 4;
	uint32_t AFRL5 : 4;
	uint32_t AFRL6 : 4;
	uint32_t AFRL7 : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagGPIO_AFRL tGPIO_AFRL;

    union tagGPIO_AFRH {
      __IO uint32_t AFRH;
      __IO struct {
	uint32_t AFRH0 : 4;
	uint32_t AFRH1 : 4;
	uint32_t AFRH2 : 4;
	uint32_t AFRH3 : 4;
	uint32_t AFRH4 : 4;
	uint32_t AFRH5 : 4;
	uint32_t AFRH6 : 4;
	uint32_t AFRH7 : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagGPIO_AFRH tGPIO_AFRH;

    // GPIO class.
    class GPIO : public DEVICE::device
    {
    public:
      GPIO(const uint8_t &portName = 'a');
      GPIO(const GPIO &);
      ~GPIO();

    public:
      GPIO &operator=(const GPIO &);

    private:
      uint8_t m_nName;

    public:
      tGPIO_MODER *getMODER(void);
      tGPIO_OTYPER *getOTYPER(void);
      tGPIO_OSPEEDR *getOSPEEDR(void);
      tGPIO_PUPDR *getPUPDR(void);
      tGPIO_IDR *getIDR(void);
      tGPIO_ODR *getODR(void);
      tGPIO_BSRR *getBSRR(void);
      tGPIO_LCKR *getLCKR(void);
      tGPIO_AFRL *getAFRL(void);
      tGPIO_AFRH *getAFRH(void);
      // Function used to set the PWR configuration to the enable state
      bool init(const tPortNames &sPort = GPIO_PORT_ALL,	\
		const tPortModes &sMode = GPIO_INPUT_MODE,	\
		...);

      // Function used to set the PWR configuration to the default reset state
      void deInit(void);
      // Configuration lock functions.
      bool isConfigurationLocked(void);
      bool getLockConfiguration(tPortNames &);
      bool setLockConfiguration(const tPortNames &);
      bool getPort(const tPortNames &, tFlagStatus &);
      bool setPort(const tPortNames &, const tFlagStatus &);
      bool togglePort(const tPortNames &);

    private:
      tGPIO_MODER *m_pMODER;
      tGPIO_OTYPER *m_pOTYPER;
      tGPIO_OSPEEDR *m_pOSPEEDR;
      tGPIO_PUPDR *m_pPUPDR;
      tGPIO_IDR *m_pIDR;
      tGPIO_ODR *m_pODR;
      tGPIO_BSRR *m_pBSRR;
      tGPIO_LCKR *m_pLCKR;
      tGPIO_AFRL *m_pAFRL;
      tGPIO_AFRH *m_pAFRH;
    };

  }

#ifdef __cplusplus
}
#endif

#endif // __STM32H7XX_GPIO_HPP

// end of stm32h7xx_gpio.hpp file.
