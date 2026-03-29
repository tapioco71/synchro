//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// main.hpp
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

#ifndef __MAIN_HPP
#define __MAIN_HPP

#include <cstdlib>
#include <cmath>
#include <complex>
#include <iterator>
#include <array>
#include <vector>

#include "utilities.hpp"
#include "queue.hpp"
#include "log.hpp"
#include "error.hpp"
#include "core_cm7.hpp"
#include "system.hpp"
#include "lock.hpp"
#include "task.hpp"
#include "kernel.hpp"
#include "stm32h7xx_rcc.hpp"
#include "stm32h7xx_syscfg.hpp"
#include "stm32h7xx_pwr.hpp"
#include "stm32h7xx_flash.hpp"
#include "stm32h7xx_dmamux.hpp"
#include "stm32h7xx_dma.hpp"
#include "stm32h7xx_gpio.hpp"
#include "stm32h7xx_rtc.hpp"
#include "stm32h7xx_otg_hs.hpp"
#include "stm32h7xx_tim.hpp"
#include "stm32h7xx_dac.hpp"
#include "stm32h7xx_adc.hpp"
#include "stm32h7xx_i2c.hpp"
#include "stm32h7xx_spi.hpp"
#include "stm32h7xx_octospi.hpp"
#include "stm32h7xx_octospim.hpp"
#include "stm32h7xx_ltdc.hpp"
#include "rk043fn48h.hpp"
#include "usb_config.hpp"

#define SAMPLES_COUNT 1024
#define SAMPLE_FREQUENCY 32
#define LCD_BL_CTRL_PORT sPORTG_Device
#define LCD_DE_PORT sPORTE_Device
#define LCD_DISP_PORT sPORTD_Device
#define LCD_RST_PORT sPORTH_Device
#define LCD_BL_CTRL_PIN GPIO::GPIO_PORT15
#define LCD_DE_PIN GPIO::GPIO_PORT13
#define LCD_DISP_PIN GPIO::GPIO_PORT10
#define LCD_RST_PIN GPIO::GPIO_PORT6
//

#ifdef __cplusplus
extern "C" {
#endif

  // Variables.
  extern USB::tUSB_DescriptorConfig sUSBDescriptorConfig;
  extern USB::tUSB_DescriptorInterface pUSBDescriptorInterfaces[ 2 ];
  extern USB::tUSB_DescriptorEndpoint pUSB_DescriptorEndpoints[ 2 ];
  extern uint8_t pConfigurationBuffer[ 32 ];
  extern uint16_t nSOFReceivedFrameNumber;

  // Functions.
  extern void Default_Handler(void);

  void TIM6_DAC_IRQHandler(void);
  void MDMA_IRQHandler(void);
  void OTG_HS_IRQHandler(void);
  void OTG_HS_WKUP_IRQHandler(void);
  void WWDG1_IRQHandler(void);
  void LTDC_IRQHandler(void);
  void LTDC_ERR_IRQHandler(void);

  // Some tasks.
  void repl(void *pData = nullptr);
  void test1(void *pData = nullptr);
  void test2(void *pData = nullptr);

  // System devices initialization.
  int initSystemDevices(void);

  // Objects initialization.
  int initVariables(void);

  // Devices initialization.
  int initDevices(void);

  // The main function.
  int main(void);

#ifdef __cplusplus
}
#endif

#endif // __MAIN_HPP

// end of main.hpp file.
