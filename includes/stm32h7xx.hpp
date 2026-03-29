//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx.hpp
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

#ifndef __STM32H7XX_HPP
#define __STM32H7XX_HPP

typedef enum tagFlagStatus {
  SET = 1,
  RESET = !SET
} tFlagStatus, tITStatus;

typedef enum tagFunctionalState {
  DISABLE = 0,
  OFF = 0,
  ENABLE = !DISABLE,
  ON = !OFF
} tFunctionalState;

typedef enum tagLogicLevel {
  LOW = 0,
  HIGH = !LOW
} tLogicLevel;

typedef enum tagEdge {
  FALLING = 0,
  RISING = !FALLING
} tEdge;

typedef enum tagErrorStatus {
  SUCCESS = 0,
  ERROR = !SUCCESS
} tErrorStatus;

typedef enum tagCountDirection {
  DOWN = 0,
  UP = !DOWN
} tCountDirection;

typedef enum tagCommunicationDirection {
  RECEIVE = 0,
  TRANSMIT = !RECEIVE
} tCommunicationDirection;

typedef enum tagBoolean {
  FALSE = 0,
  NO = 0,
  TRUE = !FALSE,
  YES = !FALSE
} tBoolean;

#define IS_FLAG_STATUS(s) (((s) == SET) || ((s) == RESET))
#define IS_FUNCTIONAL_STATE(s) (((s) == DISABLE) || ((s) == ENABLE))
#define IS_ERROR_STATUS(s) (((s) == SUCCESS) || ((s) == ERROR))
#define IS_DIRECTION(s) (((s) == DOWN) || ((s) == UP))
#define IS_BOOLEAN(s) (((s) == FALSE) || ((s) == TRUE))

#ifdef USE_FULL_ASSERT
#define assert_param(expr) ((expr) ? (void) 0 : assert_failed((uint8_t *) __FILE__, __LINE__))

// Exported functions
void assert_failed(uint8_t *, uint32_t);

#else
#define assert_param(expr) ((void) 0)
#endif // USE_FULL_ASSERT

/*
 * Configuration of the Cortex-M4 Processor and Core Peripherals
 */
#define __CM7_REV                 0x0001  // Core revision r0p1
#define __NVIC_PRIO_BITS          4       // STM32F7XX uses 4 Bits for the Priority Levels
#define __Vendor_SysTickConfig    0       // Set to 1 if different SysTick Config is used

#if !defined (__MPU_PRESENT)
#define __MPU_PRESENT 1 // MPU present for STM32H7XX
#endif // __MPU_PRESENT
#if !defined (__FPU_PRESENT)
#define __FPU_PRESENT 1 // FPU present for STM32H7XX
#endif // __FPU_PRESENT

/*
 * STM32H723ZG Interrupt Number Definition, according to the selected device
 */
typedef enum IRQn {
  InitialStack                = -16,
  Reset                       = -15,
  NMI_IRQn                    = -14,
  HardFault_IRQn              = -13,
  MemManage_IRQn              = -12,
  BusFault_IRQn               = -11,
  UsageFault_IRQn             = -10,
  Reserved_IRQn0              = -9,
  Reserved_IRQn1              = -8,
  Reserved_IRQn2              = -7,
  Reserved_IRQn3              = -6,
  SVCall_IRQn                 = -5,
  DebugMonitor_IRQn           = -4,
  Reserverd_IRQn4             = -3,
  PendSV_IRQn                 = -2,
  SysTick_IRQn                = -1,
  WWDG1_IRQn                  = 0,
  PVD_PVM_IRQn                = 1,
  RTC_TAMP_STAMP_CSS_LSE_IRQn = 2,
  RTC_WKUP_IRQn               = 3,
  FLASH_IRQn                  = 4,
  RCC_IRQn                    = 5,
  EXTI0_IRQn                  = 6,
  EXTI1_IRQn                  = 7,
  EXTI2_IRQn                  = 8,
  EXTI3_IRQn                  = 9,
  EXTI4_IRQn                  = 10,
  DMA1_STR0_IRQn              = 11,
  DMA1_STR1_IRQn              = 12,
  DMA1_STR2_IRQn              = 13,
  DMA1_STR3_IRQn              = 14,
  DMA1_STR4_IRQn              = 15,
  DMA1_STR5_IRQn              = 16,
  DMA1_STR6_IRQn              = 17,
  ADC1_2_IRQn                 = 18,
  FDCAN1_IT0_IRQn             = 19,
  FDCAN2_IT0_IRQn             = 20,
  FDCAN1_IT1_IRQn             = 21,
  FDCAN2_IT1_IRQn             = 22,
  EXTI9_5_IRQn                = 23,
  TIM1_BRK_IRQn               = 24,
  TIM1_UP_IRQn                = 25,
  TIM1_TRG_COM_IRQn           = 26,
  TIM1_CC_IRQn                = 27,
  TIM2_IRQn                   = 28,
  TIM3_IRQn                   = 29,
  TIM4_IRQn                   = 30,
  I2C1_EV_IRQn                = 31,
  I2C1_ER_IRQn                = 32,
  I2C2_EV_IRQn                = 33,
  I2C2_ER_IRQn                = 34,
  SPI1_IRQn                   = 35,
  SPI2_IRQn                   = 36,
  USART1_IRQn                 = 37,
  USART2_IRQn                 = 38,
  USART3_IRQn                 = 39,
  EXTI15_10_IRQn              = 40,
  RTC_ALARM_IRQn              = 41,
  Reserved_IRQn5              = 42,
  TIM8_BRK_TIM12_IRQn         = 43,
  TIM8_UP_TIM13_IRQn          = 44,
  TIM8_TRG_COM_TIM14_IRQn     = 45,
  TIM8_CC_IRQn                = 46,
  DMA1_STR7_IRQn              = 47,
  FMC_IRQn                    = 48,
  SDMMC1_IRQn                 = 49,
  TIM5_IRQn                   = 50,
  SPI3_IRQn                   = 51,
  UART4_IRQn                  = 52,
  UART5_IRQn                  = 53,
  TIM6_DAC_IRQn               = 54,
  TIM7_IRQn                   = 55,
  DMA2_STR0_IRQn              = 56,
  DMA2_STR1_IRQn              = 57,
  DMA2_STR2_IRQn              = 58,
  DMA2_STR3_IRQn              = 59,
  DMA2_STR4_IRQn              = 60,
  ETH_IRQn                    = 61,
  ETH_WKUP_IRQn               = 62,
  FDCAN_CAL_IRQn              = 63,
  Reserved_IRQn6              = 64,
  Reserved_IRQn7              = 65,
  Reserved_IRQn8              = 66,
  Reserved_IRQn9              = 67,
  DMA2_STR5_IRQn              = 68,
  DMA2_STR6_IRQn              = 69,
  DMA2_STR7_IRQn              = 70,
  USART6_IRQn                 = 71,
  I2C3_EV_IRQn                = 72,
  I2C3_ER_IRQn                = 73,
  OTG_HS_EP1_OUT_IRQn         = 74,
  OTG_HS_EP1_IN_IRQn          = 75,
  OTG_HS_WKUP_IRQn            = 76,
  OTG_HS_IRQn                 = 77,
  DCMI_PSSI_IRQn              = 78,
  CRYP_IRQn                   = 79,
  HASH_RNG_IRQn               = 80,
  FPU_IRQn                    = 81,
  UART7_IRQn                  = 82,
  UART8_IRQn                  = 83,
  SPI4_IRQn                   = 84,
  SPI5_IRQn                   = 85,
  SPI6_IRQn                   = 86,
  SAI1_IQn                    = 87,
  LTDC_IRQn                   = 88,
  LTDC_ERR_IRQn               = 89,
  DMA2D_IRQn                  = 90,
  Reserved_IRQn10             = 91,
  OCTOSPI1_IRQn               = 92,
  LPTIM1_IRQn                 = 93,
  CEC_IRQn                    = 94,
  I2C4_EV_IRQn                = 95,
  I2C4_ER_IRQn                = 96,
  SPDIF_IRQn                  = 97,
  Reserved_IRQn11             = 98,
  Reserved_IRQn12             = 99,
  Reserved_IRQn13             = 100,
  Reserved_IRQn14             = 101,
  DMAMUX1_OVR_IRQn            = 102,
  Reserved_IRQn15             = 103,
  Reserved_IRQn16             = 104,
  Reserved_IRQn17             = 105,
  Reserved_IRQn18             = 106,
  Reserved_IRQn19             = 107,
  Reserved_IRQn20             = 108,
  Reserved_IRQn21             = 109,
  DFSDM1_FLT0_IRQn            = 110,
  DFSDM1_FLT1_IRQn            = 111,
  DFSDM1_FLT2_IRQn            = 112,
  DFSDM1_FLT3_IRQn            = 113,
  Reserved_IRQn22             = 114,
  SWPM1_IRQn                  = 115,
  TIM15_IRQn                  = 116,
  TIM16_IRQn                  = 117,
  TIM17_IRQn                  = 118,
  MDIOS_WKUP_IRQn             = 119,
  MDIOS_IRQn                  = 120,
  Reserved_IRQn23             = 121,
  MDMA_IRQn                   = 122,
  Reserved_IRQn24             = 123,
  SDMMC2_IRQn                 = 124,
  HSEM0_IRQn                  = 125,
  Reserved_IRQn25             = 126,
  ADC3_IRQn                   = 127,
  DMAMUX2_OVR_IRQn            = 128,
  BDMA_CH0_IRQn               = 129,
  BDMA_CH1_IRQn               = 130,
  BDMA_CH2_IRQn               = 131,
  BDMA_CH3_IRQn               = 132,
  BDMA_CH4_IRQn               = 133,
  BDMA_CH5_IRQn               = 134,
  BDMA_CH6_IRQn               = 135,
  BDMA_CH7_IRQn               = 136,
  COMP_IRQn                   = 137,
  LPTIM2_IRQn                 = 138,
  LPTIM3_IRQn                 = 139,
  LPTIM4_IRQn                 = 140,
  LPTIM5_IRQn                 = 141,
  LPUART_IRQn                 = 142,
  Reserved_IRQn26             = 143,
  CRS_IRQn                    = 144,
  ECC_DIAG_IT_IRQn            = 145,
  SAI4_IRQn                   = 146,
  TEMP_IT_IRQn                = 147,
  Reserved_IRQn27             = 148,
  WKUP_IRQn                   = 149,
  OCTOSPI2_IRQn               = 150,
  OTFDEC1_IRQn                = 151,
  OTFDEC2_IRQn                = 152,
  FMAC_IRQn                   = 153,
  CORDIC_IT_IRQn              = 154,
  UART9_IRQn                  = 155,
  USART10_IRQn                = 156,
  I2C5_EV_IRQn                = 157,
  I2C5_ER_IRQn                = 158,
  FDCAN3_IT0_IRQn             = 159,
  FDCAN3_IT1_IRQn             = 160,
  TIM23_IRQn                  = 161,
  TIM24_IRQn                  = 162
} tIRQn;

#define APB1BUS_BASE ((uint32_t) 0x40000000)
#define APB2BUS_BASE ((uint32_t) 0x40010000)
#define APB3BUS_BASE ((uint32_t) 0x50000000)
#define APB4BUS_BASE ((uint32_t) 0x58000000)
#define AHB1BUS_BASE ((uint32_t) 0x40020000)
#define AHB2BUS_BASE ((uint32_t) 0x48020000)
#define AHB3BUS_BASE ((uint32_t) 0x51000000)
#define AHB4BUS_BASE ((uint32_t) 0x58020000)

#define UNIQUE_DEVICE_ID 0x1ff1e800
#define FLASH_SIZE 0x1ff1e880
#define LINE_IDENTIFIER 0x1ff1e8c0

#endif // __STM32H7XX_HPP

// end of stm32f7xx.hpp file.
