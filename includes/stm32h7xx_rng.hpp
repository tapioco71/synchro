//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_rng.hpp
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

#ifndef __STM32H7XX_RNG_HPP
#define __STM32H7XX_RNG_HPP

#include <cstdint>
#include <cinttypes>
#include <ctime>

#include "utilities.hpp"
#include "queue.hpp"
#include "error.hpp"
#include "stm32h7xx.hpp"
#include "core_cm7.hpp"
#include "stm32h7xx_it.hpp"

#define RNG_BASE ((uint32_t) (AHB2BUS_BASE + 0x00001800))

#ifdef __cplusplus
extern "C" {
#endif

namespace RNG {

  //
  // RNG Peripheral.
  //

  enum tagRNGRegistersOffsets {
    RNG_CR = 0x000,
    RNG_SR = 0x004,
    RNG_DR = 0x008,
    RNG_HTCR = 0x010
  };

  typedef enum tagRNGRegistersOffsets tRNGRegisterOffsets;

  enum tagClockDividerFactor {
    CLOCK_DIV1 = 0,
    CLOCK_DIV2,
    CLOCK_DIV4,
    CLOCK_DIV8,
    CLOCK_DIV16,
    CLOCK_DIV32,
    CLOCK_DIV64,
    CLOCK_DIV128,
    CLOCK_DIV256,
    CLOCK_DIV512,
    CLOCK_DIV1024,
    CLOCK_DIV2048,
    CLOCK_DIV4096,
    CLOCK_DIV8192,
    CLOCK_DIV16384,
    CLOCK_DIV32768
  };

  typedef enum tagClockDividerFactor tClockDividerFactor;

  // CR register.
  union tagRNG_CR {
    __IO uint32_t CR;
    __IO struct {
      uint32_t : 2;
      uint32_t RNGEN : 1;
      uint32_t IE : 1;
      uint32_t : 1;
      uint32_t CED : 1;
      uint32_t : 2;
      uint32_t RNG_CONFIG3 : 4;
      uint32_t NISTC : 1;
      uint32_t RNG_CONFIG2 : 3;
      uint32_t CLKDIV : 4;
      uint32_t RNG_CONFIG1 : 6;
      uint32_t : 4;
      uint32_t CONDRST : 1;
      uint32_t CONFIGLOCK : 1;
    };
  };

  typedef __IO union tagRNG_CR tRNG_CR;

  union tagRNG_SR {
    __IO uint32_t SR;
    __IO struct {
      uint32_t DRDY : 1;
      uint32_t CECS : 1;
      uint32_t SECS : 1;
      uint32_t : 2;
      uint32_t CEIS : 1;
      uint32_t SEIS : 1;
      uint32_t : 25;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagRNG_SR tRNG_SR;

  union tagRNG_DR {
    __IO uint32_t DR;
    __IO uint32_t RNDATA;
  } __attribute__ ((packed));

  typedef __IO union tagRNG_DR tRNG_DR;

  union tagRNG_HTCR {
    __IO uint32_t HTCR;
    __IO uint32_t HTCFG;
  } __attribute__ ((packed));

  typedef __IO union tagRNG_HTCR tRNG_HTCR;

  // RNG device class.
  class RNG : public DEVICE::device
  {
  public:
    RNG(const uint32_t &nBase = 0);
    RNG(const RNG &);
    ~RNG();

  public:
    RNG &operator=(const RNG &);

  public:
    tRNG_CR *getCR(void);
    tRNG_SR *getSR(void);
    tRNG_DR *getDR(void);
    tRNG_HTCR *getHTCR(void);

    // Function used to set the PWR configuration to the enable state
    int init(const tFunctionalState &,		\
	     const tFunctionalState &,		\
	     const tFunctionalState &,		\
	     const uint8_t &,			\
	     const bool &,			\
	     const uint8_t &,			\
	     const tClockDividerFactor &,	\
	     const uint8_t &,			\
	     const bool &,			\
	     const tFunctionalState &);

    // Function used to set the PWR configuration to the default reset state
    int deInit(void);

    // Health Check.
    int healthCheck(void);

  private:
    tRNG_CR *m_pCR;
    tRNG_SR *m_pSR;
    tRNG_DR *m_pDR;
    tRNG_HTCR *m_pHTCR;
  };

} // namespace RNG.

#ifdef __cplusplus
}
#endif

#endif // __STM32H7XX_RNG_HPP

// end of stm32h7xx_rng.hpp file.
