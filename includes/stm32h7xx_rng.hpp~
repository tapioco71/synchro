//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_rtc.hpp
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

#ifndef __STM32H7XX_RTC_HPP
#define __STM32H7XX_RTC_HPP

#include <cstdint>
#include <cinttypes>
#include <ctime>

#include "utilities.hpp"
#include "queue.hpp"
#include "error.hpp"
#include "stm32h7xx.hpp"
#include "core_cm7.hpp"
#include "stm32h7xx_it.hpp"

#define RTC_BASE ((uint32_t) (APB4BUS_BASE + 0x00004000))

#ifdef __cplusplus
extern "C" {
#endif

namespace RTC {

  //
  // RTC Peripheral.
  //

  enum tagRTCRegistersOffsets {
    RTC_TR = 0x00,
    RTC_DR = 0x04,
    RTC_CR = 0x08,
    RTC_ISR = 0x0c,
    RTC_PRER = 0x10,
    RTC_WUTR = 0x14,
    RTC_ALRMAR = 0x1c,
    RTC_ALRMBR = 0x20,
    RTC_WPR = 0x24,
    RTC_SSR = 0x28,
    RTC_SHIFTR = 0x2c,
    RTC_TSTR = 0x30,
    RTC_TSDR = 0x34,
    RTC_TSSSR = 0x38,
    RTC_CALR = 0x3c,
    RTC_TAMPCR = 0x40,
    RTC_ALRMASSR = 0x44,
    RTC_ALRMBSSR = 0x48,
    RTC_OR = 0x4c,
    RTC_BKP0R = 0x50,
    RTC_BKP1R = 0x54,
    RTC_BKP2R = 0x58,
    RTC_BKP3R = 0x5c,
    RTC_BKP4R = 0x60,
    RTC_BKP5R = 0x64,
    RTC_BKP6R = 0x68,
    RTC_BKP7R = 0x6c,
    RTC_BKP8R = 0x70,
    RTC_BKP9R = 0x74,
    RTC_BKP10R = 0x78,
    RTC_BKP11R = 0x7c,
    RTC_BKP12R = 0x80,
    RTC_BKP13R = 0x84,
    RTC_BKP14R = 0x88,
    RTC_BKP15R = 0x8c,
    RTC_BKP16R = 0x90,
    RTC_BKP17R = 0x94,
    RTC_BKP18R = 0x98,
    RTC_BKP19R = 0x9c,
    RTC_BKP20R = 0xa0,
    RTC_BKP21R = 0xa4,
    RTC_BKP22R = 0xa8,
    RTC_BKP23R = 0xac,
    RTC_BKP24R = 0xb0,
    RTC_BKP25R = 0xb4,
    RTC_BKP26R = 0xb8,
    RTC_BKP27R = 0xbc,
    RTC_BKP28R = 0xc0,
    RTC_BKP29R = 0xc4,
    RTC_BKP30R = 0xc8,
    RTC_BKP31R = 0xcc
  };

  typedef enum tagRTCRegistersOffsets tRTCRegisterOffsets;

  // TR register.
  union tagRTC_TR {
    __IO uint32_t TR;
    __IO struct {
      uint32_t SU : 4;
      uint32_t ST : 3;
      uint32_t : 1;
      uint32_t MNU : 4;
      uint32_t MNT : 3;
      uint32_t : 1;
      uint32_t HU : 4;
      uint32_t HT : 2;
      uint32_t PM : 1;
      uint32_t : 9;
    };
  };

  typedef __IO union tagRTC_TR tRTC_TR;

  union tagRTC_DR {
    __IO uint32_t DR;
    __IO struct {
      uint32_t DU : 4;
      uint32_t DT : 2;
      uint32_t : 2;
      uint32_t MU : 4;
      uint32_t MT : 1;
      uint32_t WDU : 3;
      uint32_t YU : 4;
      uint32_t YT : 4;
      uint32_t : 8;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagRTC_DR tRTC_DR;

  union tagRTC_CR {
    __IO uint32_t CR;
    __IO struct {
      uint32_t WUCKSEL : 3;
      uint32_t TSEDGE : 1;
      uint32_t REFCKON : 1;
      uint32_t BYPSHAD : 1;
      uint32_t FMT : 1;
      uint32_t : 1;
      uint32_t ALRAE : 1;
      uint32_t ALRBE : 1;
      uint32_t WUTE : 1;
      uint32_t TSE : 1;
      uint32_t ALRAIE : 1;
      uint32_t ALRBIE : 1;
      uint32_t WUTIE : 1;
      uint32_t TSIE : 1;
      uint32_t ADD1H : 1;
      uint32_t SUB1H : 1;
      uint32_t BKP : 1;
      uint32_t COSEL : 1;
      uint32_t POL : 1;
      uint32_t OSEL : 2;
      uint32_t COE : 1;
      uint32_t ITSE : 1;
      uint32_t : 7;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagRTC_CR tRTC_CR;

  union tagRTC_ISR {
    __IO uint32_t ISR;
    __IO struct {
      uint32_t ALRAWF : 1;
      uint32_t ALRBWF : 1;
      uint32_t WUTWF : 1;
      uint32_t SHPF : 1;
      uint32_t INITS : 1;
      uint32_t RSF : 1;
      uint32_t INITF : 1;
      uint32_t INIT : 1;
      uint32_t ALRAF : 1;
      uint32_t ALRBF : 1;
      uint32_t WUTF : 1;
      uint32_t TSF : 1;
      uint32_t TSOVF : 1;
      uint32_t TAMP1F : 1;
      uint32_t TAMP2F : 1;
      uint32_t TAMP3F : 1;
      uint32_t RECALPF : 1;
      uint32_t ITSF : 1;
      uint32_t : 14;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagRTC_ISR tRTC_ISR;

  union tagRTC_PRER {
    __IO uint32_t PRER;
    __IO struct {
      uint32_t PREDIV_S : 15;
      uint32_t : 1;
      uint32_t PREDIV_A : 7;
      uint32_t : 9;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagRTC_PRER tRTC_PRER;

  union tagRTC_WUTR {
    __IO uint32_t WUTR;
    __IO struct {
      uint32_t WUT : 16;
      uint32_t : 16;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagRTC_WUTR tRTC_WUTR;

  union tagRTC_ALRMR {
    __IO uint32_t ALRMR;
    __IO struct {
      uint32_t SU : 4;
      uint32_t ST : 3;
      uint32_t MSK1 : 1;
      uint32_t MNU : 4;
      uint32_t MNT : 3;
      uint32_t MSK2 : 1;
      uint32_t HU : 4;
      uint32_t HT : 2;
      uint32_t PM : 1;
      uint32_t MSK3 : 1;
      uint32_t DU : 4;
      uint32_t DT : 2;
      uint32_t WDSEL : 1;
      uint32_t MSK4 : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagRTC_ALRMR tRTC_ALRMR;

  union tagRTC_WPR {
    __IO uint32_t WPR;
    __IO struct {
      uint32_t KEY : 8;
      uint32_t : 24;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagRTC_WPR tRTC_WPR;

  union tagRTC_SSR {
    __IO uint32_t WPR;
    __IO struct {
      uint32_t SS : 16;
      uint32_t : 16;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagRTC_SSR tRTC_SSR;

  union tagRTC_SHIFTR {
    __IO uint32_t SHIFTR;
    __IO struct {
      uint32_t SUBFS : 15;
      uint32_t : 16;
      uint32_t ADD1S : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagRTC_SHIFTR tRTC_SHIFTR;

  union tagRTC_TSTR {
    __IO uint32_t TSTR;
    __IO struct {
      uint32_t SU : 4;
      uint32_t ST : 3;
      uint32_t : 1;
      uint32_t MNU : 4;
      uint32_t MNT : 3;
      uint32_t : 1;
      uint32_t HU : 4;
      uint32_t HT : 2;
      uint32_t PM : 1;
      uint32_t : 9;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagRTC_TSTR tRTC_TSTR;

  union RTC_TSDR {
    __IO uint32_t TSDR;
    __IO struct {
      uint32_t DU : 4;
      uint32_t DT : 2;
      uint32_t : 2;
      uint32_t MU : 4;
      uint32_t MT : 1;
      uint32_t WDU : 3;
      uint32_t : 16;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagRTC_TSDR tRTC_TSDR;

  union tagRTC_TSSSR {
    __IO uint32_t TSSSR;
    __IO struct {
      uint32_t SS : 16;
      uint32_t : 16;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagRTC_TSSSR tRTC_TSSSR;

  union tagRTC_CALR {
    __IO uint32_t CALR;
    __IO struct {
      uint32_t CALM : 9;
      uint32_t : 4;
      uint32_t CALW16 : 1;
      uint32_t CALW8 : 1;
      uint32_t CALP : 1;
      uint32_t : 16;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagRTC_CALR tRTC_CALR;

  union tagRTC_TAMPCR {
    __IO uint32_t TAMPCR;
    __IO struct {
      uint32_t TAMP1E : 1;
      uint32_t TAMP1TRG : 1;
      uint32_t TAMPIE : 1;
      uint32_t TAMP2E : 1;
      uint32_t TAMP2TRG : 1;
      uint32_t TAMP3E : 1;
      uint32_t TAMP3TRG : 1;
      uint32_t TAMPTS : 1;
      uint32_t TAMPFREQ : 3;
      uint32_t TAMPFLT : 2;
      uint32_t TAMPPRCH : 2;
      uint32_t TAMP_PUDIS : 1;
      uint32_t TAMP1IE : 1;
      uint32_t TAMP1NOERASE : 1;
      uint32_t TAMP1MF : 1;
      uint32_t TAMP2IE : 1;
      uint32_t TAMP2NOERASE : 1;
      uint32_t TAMP2MF : 1;
      uint32_t TAMP3IE : 1;
      uint32_t TAMP3NOERASE : 1;
      uint32_t TAMP3MF : 1;
      uint32_t : 7;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagRTC_TAMPCR tRTC_TAMPCR;

  union tagRTC_ALRMSSR {
    __IO uint32_t ALRMSSR;
    __IO struct {
      uint32_t SS : 15;
      uint32_t : 9;
      uint32_t MASKSS : 4;
      uint32_t : 4;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagRTC_ALRMSSR tRTC_ALRMSSR;

  union tagRTC_OR {
    __IO uint32_t OR;
    __IO struct {
      uint32_t : 1;
      uint32_t TSINSEL : 2;
      uint32_t RTC_ALARM_TYPE : 1;
      uint32_t : 28;;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagRTC_OR tRTC_OR;

  typedef __IO uint32_t tRTC_BKPR;

  // RTC device class.

  class RTC : public DEVICE::device
  {
  public:
    RTC(const uint32_t &nBase = 0);
    RTC(const RTC &);
    ~RTC();

  public:
    RTC &operator=(const RTC &);

  public:
    tRTC_TR *getTR(void);
    tRTC_DR *getDR(void);
    tRTC_CR *getCR(void);
    tRTC_ISR *getISR(void);
    tRTC_PRER *getPRER(void);
    tRTC_WUTR *getWUTR(void);
    tRTC_ALRMR *getALRMAR(void);
    tRTC_ALRMR *getALRMBR(void);
    tRTC_WPR *getWPR(void);
    tRTC_SSR *getSSR(void);
    tRTC_SHIFTR *getSHIFTR(void);
    tRTC_TSTR *getTSTR(void);
    tRTC_TSDR *getTSDR(void);
    tRTC_TSSSR *getTSSSR(void);
    tRTC_CALR *getCALR(void);
    tRTC_TAMPCR *getTAMPCR(void);
    tRTC_ALRMSSR *getALRMASSR(void);
    tRTC_ALRMSSR *getALRMBSSR(void);
    tRTC_OR *getOR(void);
    tRTC_BKPR *getBKPR(const size_t &);

    // Function used to set the PWR configuration to the enable state
    void init(void);

    // Function used to set the PWR configuration to the default reset state
    void deInit(void);
    bool startConfig(const uint32_t &);
    bool endConfig(void);
    bool getPrescaler(uint8_t *, uint16_t *);
    bool setPrescaler(const uint8_t &, const uint16_t &);
    bool setCalendarConfig(const struct tm &time = {}, const bool &h24 = false);
    void writeProtectionCommand(const tFunctionalState &);

  private:
    tRTC_TR *m_pTR;
    tRTC_DR *m_pDR;
    tRTC_CR *m_pCR;
    tRTC_ISR *m_pISR;
    tRTC_PRER *m_pPRER;
    tRTC_WUTR *m_pWUTR;
    tRTC_ALRMR *m_pALRMAR;
    tRTC_ALRMR *m_pALRMBR;
    tRTC_WPR *m_pWPR;
    tRTC_SSR *m_pSSR;
    tRTC_SHIFTR *m_pSHIFTR;
    tRTC_TSTR *m_pTSTR;
    tRTC_TSDR *m_pTSDR;
    tRTC_TSSSR *m_pTSSSR;
    tRTC_CALR *m_pCALR;
    tRTC_TAMPCR *m_pTAMPCR;
    tRTC_ALRMSSR *m_pALRMASSR;
    tRTC_ALRMSSR *m_pALRMBSSR;
    tRTC_OR *m_pOR;
    tRTC_BKPR *m_pBKPR[ 32 ];
  };

}

#ifdef __cplusplus
}
#endif

#endif // __STM32H7XX_RTC_HPP

// end of stm32h7xx_rtc.hpp file.
