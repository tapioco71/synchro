//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// system.hpp
//
// Copyright 2024 Angelo Rossi <angelo.rossi.homelab@gmail.com>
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

#ifndef __SYSTEM_HPP
#define __SYSTEM_HPP

#include <cstdlib>

#include "utilities.hpp"
#include "queue.hpp"
#include "log.hpp"
#include "error.hpp"
#include "core_cm7.hpp"
#include "stm32h7xx_rcc.hpp"
#include "stm32h7xx_crs.hpp"
#include "stm32h7xx_syscfg.hpp"
#include "stm32h7xx_pwr.hpp"
#include "stm32h7xx_flash.hpp"
#include "stm32h7xx_rtc.hpp"
#include "stm32h7xx_gpio.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  /*
   * In the following line adjust the value of External High Speed oscillator (HSE)
   * used in your application
   *
   * Tip: To avoid modifying this file each time you need to use different HSE, you
   *      can define the HSE value in your toolchain compiler preprocessor.
   */

  // Value of the External oscillator in Hz
#ifndef HSE_VALUE
#define HSE_VALUE ((uint32_t) 25000000)
#endif // HSE_VALUE

  /*
   *  In the following line adjust the External High Speed oscillator (HSE) Startup
   *  Timeout value
   */

#ifndef HSE_STARTUP_TIMEOUT
  // Time out for HSE start up
#define HSE_STARTUP_TIMEOUT ((uint16_t) 0x0500)
#endif // HSE_STARTUP_TIMEOUT

#ifndef HSI_VALUE
  // Value of the Internal oscillator in Hz
#define HSI_VALUE ((uint32_t) 16000000)
#endif // HSI_VALUE

#ifndef RCC_PLL1_MODE
#define RCC_PLL1_MODE 0
#endif

  /*
   * Uncomment the following line if you need to use external SRAM mounted
   * on STM324xG_EVAL board as data memory
   */
  /* #define DATA_IN_ExtSRAM */

  /*
   * Uncomment the following line if you need to relocate your vector Table in
   * Internal SRAM.
   */
  /* #define VECT_TAB_SRAM */

  // Vector Table base offset field. This value must be a multiple of 0x200.
#define VECT_TAB_OFFSET 0x00

  /* PLL_VCO = (HSE_VALUE or HSI_VALUE / PLL_M) * PLL_N */
#define PLL_M 8
#define PLL_N 432

  /* SYSCLK = PLL_VCO / PLL_P */
#define PLL_P 2

  /* USB OTG FS, SDIO and RNG Clock =  PLL_VCO / PLLQ */
#define PLL_Q 7
#define PLL_R 1

  int systemInit(void);
  int setSystemPower(void);
  int setSystemClock(void);

#ifdef __cplusplus
}
#endif

#endif // __SYSTEM_HPP

// end of system.hpp file.
