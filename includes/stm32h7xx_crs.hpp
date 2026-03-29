//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_crs.hpp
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

#ifndef __STM32H7XX_CRS_HPP
#define __STM32H7XX_CRS_HPP

#include <cstdint>
#include <cinttypes>
#include <ctime>

#include "utilities.hpp"
#include "queue.hpp"
#include "error.hpp"
#include "stm32h7xx.hpp"
#include "core_cm7.hpp"
#include "stm32h7xx_it.hpp"

#define CRS_BASE ((uint32_t) (APB1BUS_BASE + 0x00008400))

#ifdef __cplusplus
extern "C" {
#endif

namespace CRS {

  enum tagSyncDivider {
    SYNC_NOT_DIVIDED = 0b000,
    SYNC_DIVIDED_BY_2,
    SYNC_DIVIDED_BY_4,
    SYNC_DIVIDED_BY_8,
    SYNC_DIVIDED_BY_16,
    SYNC_DIVIDED_BY_32,
    SYNC_DIVIDED_BY_64,
    SYNC_DIVIDED_BY_128,
  };

  typedef enum tagSyncDivider tSyncDivider;

  enum tagSyncSignalSources {
    CRS_SYNC_PIN = 0b00,
    LSE,
    OTG_HS_SOF,
  };

  typedef enum tagSyncSignalSources tSyncSignalSources;

  //
  // CRS Peripheral.
  //

  enum tagRegistersOffsets {
    CRS_CR = 0x00,
    CRS_CFGR = 0x04,
    CRS_ISR = 0x08,
    CRS_ICR = 0x0c,
  };

  typedef enum tagRegistersOffsets tRegisterOffsets;

  enum tagSynchronizationPolaritySelections {
    RISING_EDGE = 0x00,
    FALLING_EDGE
  };

  typedef enum tagSynchronizationPolaritySelections tSynchronizationPolaritySelections;

  // CR register.
  union tagCRS_CR {
    __IO uint32_t CR;
    __IO struct {
      uint32_t SYNCOKIE : 1;
      uint32_t SYNCWARNIE : 1;
      uint32_t ERRIE : 1;
      uint32_t ESYNCIE : 1;
      uint32_t : 1;
      uint32_t CEN : 1;
      uint32_t AUTOTRIMEN : 1;
      uint32_t SWSYNC : 1;
      uint32_t TRIM : 6;
      uint32_t : 18;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagCRS_CR tCRS_CR;

  // CFGR register.
  union tagCRS_CFGR {
    __IO uint32_t CFGR;
    __IO struct {
      uint32_t RELOAD : 16;
      uint32_t FELIM : 8;
      uint32_t SYNCDIV : 3;
      uint32_t : 1;
      uint32_t SYNCSRC : 2;
      uint32_t : 1;
      uint32_t SYNCPOL : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagCRS_CFGR tCRS_CFGR;

  // ISR register.
  union tagCRS_ISR {
    __IO uint32_t ISR;
    __IO struct {
      uint32_t SYNCOKF : 1;
      uint32_t SYNCWARNF : 1;
      uint32_t ERRF : 1;
      uint32_t ESYNCF : 1;
      uint32_t : 4;
      uint32_t SYNCERR : 1;
      uint32_t SYNCMISS : 1;
      uint32_t TRIMOVF : 1;
      uint32_t : 4;
      uint32_t FEDIR : 1;
      uint32_t FECAP : 16;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagCRS_ISR tCRS_ISR;

  // ICR register.
  union tagCRS_ICR {
    __IO uint32_t ICR;
    __IO struct {
      uint32_t SYNCOKC : 1;
      uint32_t SYNCWARNC : 1;
      uint32_t ERRC : 1;
      uint32_t ESYNCC : 1;
      uint32_t : 28;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagCRS_ICR tCRS_ICR;

  // CRS device class.
  class CRS : public DEVICE::device
  {
  public:
    CRS(const uint32_t &nBase = 0);
    CRS(const CRS &);
    ~CRS();

  public:
    CRS &operator=(const CRS &);

  public:
    tCRS_CR *getCR(void);
    tCRS_CFGR *getCFGR(void);
    tCRS_ISR *getISR(void);
    tCRS_ICR *getICR(void);
    void init(void);
    void deInit(void);

  public:
    bool setPrescaler(const tSyncDivider & = SYNC_NOT_DIVIDED);
    bool setSynchronizationSource(const tSyncSignalSources & = OTG_HS_SOF);
    bool setReloadValue(const uint16_t & = 47999);
    bool setErrorLimitValue(const uint16_t & = 3360);
    bool setSynchronizationPolarity(const tSynchronizationPolaritySelections & = RISING_EDGE);

  private:
    tCRS_CR *m_pCR;
    tCRS_CFGR *m_pCFGR;
    tCRS_ISR *m_pISR;
    tCRS_ICR *m_pICR;
  };

}

#ifdef __cplusplus
}
#endif

#endif // __STM32H7XX_CRS_HPP

// end of stm32h7xx_crs.hpp file.
