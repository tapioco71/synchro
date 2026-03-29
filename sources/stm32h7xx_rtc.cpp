//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_rtc.cpp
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

#include "stm32h7xx_rtc.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  // Globals
  extern uint32_t nLocalTime;
  extern LOG::log< LOG_QUEUE_DEPTH > sSystemLogs;

  //
  extern void HardFault_Handler(void);

  namespace RTC {

    RTC::RTC(const uint32_t &nBase)
    {
      if(nBase != 0)
        this -> setBase(nBase);
      else
        this -> setBase(RTC_BASE);
      if(this -> getBase()) {
        this -> m_pTR = reinterpret_cast<tRTC_TR *>((*this)[ RTC_TR ]);
        this -> m_pDR = reinterpret_cast<tRTC_DR *>((*this)[ RTC_DR ]);
        this -> m_pCR = reinterpret_cast<tRTC_CR *>((*this)[ RTC_CR ]);
        this -> m_pISR = reinterpret_cast<tRTC_ISR *>((*this)[ RTC_ISR ]);
        this -> m_pPRER = reinterpret_cast<tRTC_PRER *>((*this)[ RTC_PRER ]);
        this -> m_pWUTR = reinterpret_cast<tRTC_WUTR *>((*this)[ RTC_WUTR ]);
        this -> m_pALRMAR = reinterpret_cast<tRTC_ALRMR *>((*this)[ RTC_ALRMAR ]);
        this -> m_pALRMBR = reinterpret_cast<tRTC_ALRMR *>((*this)[ RTC_ALRMBR ]);
        this -> m_pWPR = reinterpret_cast<tRTC_WPR *>((*this)[ RTC_WPR ]);
        this -> m_pSSR = reinterpret_cast<tRTC_SSR *>((*this)[ RTC_SSR ]);
        this -> m_pSHIFTR = reinterpret_cast<tRTC_SHIFTR *>((*this)[ RTC_SHIFTR ]);
        this -> m_pTSTR = reinterpret_cast<tRTC_TSTR *>((*this)[ RTC_TSTR ]);
        this -> m_pTSDR = reinterpret_cast<tRTC_TSDR *>((*this)[ RTC_TSDR ]);
        this -> m_pTSSSR = reinterpret_cast<tRTC_TSSSR *>((*this)[ RTC_TSSSR ]);
        this -> m_pCALR = reinterpret_cast<tRTC_CALR *>((*this)[ RTC_CALR ]);
        this -> m_pTAMPCR = reinterpret_cast<tRTC_TAMPCR *>((*this)[ RTC_TAMPCR ]);
        this -> m_pALRMASSR = reinterpret_cast<tRTC_ALRMSSR *>((*this)[ RTC_ALRMASSR ]);
        this -> m_pALRMBSSR = reinterpret_cast<tRTC_ALRMSSR *>((*this)[ RTC_ALRMBSSR ]);
        this -> m_pOR = reinterpret_cast<tRTC_OR *>((*this)[ RTC_OR ]);
        size_t j = 0;
        for(int32_t i = RTC_BKP0R; i <= RTC_BKP31R; i += 4)
          this -> m_pBKPR[ j++ ] = reinterpret_cast<tRTC_BKPR *>((*this)[ i ]);
      } else {
        this -> m_pTR = nullptr;
        this -> m_pDR = nullptr;
        this -> m_pCR = nullptr;
        this -> m_pISR = nullptr;
        this -> m_pPRER = nullptr;
        this -> m_pWUTR = nullptr;
        this -> m_pALRMAR = nullptr;
        this -> m_pALRMBR = nullptr;
        this -> m_pWPR = nullptr;
        this -> m_pSSR = nullptr;
        this -> m_pSHIFTR = nullptr;
        this -> m_pTSTR = nullptr;
        this -> m_pTSDR = nullptr;
        this -> m_pTSSSR = nullptr;
        this -> m_pCALR = nullptr;
        this -> m_pTAMPCR = nullptr;
        this -> m_pALRMASSR = nullptr;
        this -> m_pALRMBSSR = nullptr;
        this -> m_pOR = nullptr;
        size_t j = 0;
        for(int32_t i = RTC_BKP0R; i <= RTC_BKP31R; i += 4)
          this -> m_pBKPR[ j++ ] = nullptr;
      }
    }

    RTC::RTC(const RTC &sRTC)
    {
      *this = sRTC;
    }

    RTC::~RTC()
    {
      this -> m_pTR = nullptr;
      this -> m_pDR = nullptr;
      this -> m_pCR = nullptr;
      this -> m_pISR = nullptr;
      this -> m_pPRER = nullptr;
      this -> m_pWUTR = nullptr;
      this -> m_pALRMAR = nullptr;
      this -> m_pALRMBR = nullptr;
      this -> m_pWPR = nullptr;
      this -> m_pSSR = nullptr;
      this -> m_pSHIFTR = nullptr;
      this -> m_pTSTR = nullptr;
      this -> m_pTSDR = nullptr;
      this -> m_pTSSSR = nullptr;
      this -> m_pCALR = nullptr;
      this -> m_pTAMPCR = nullptr;
      this -> m_pALRMASSR = nullptr;
      this -> m_pALRMBSSR = nullptr;
      this -> m_pOR = nullptr;
      size_t j = 0;
      for(int32_t i = RTC_BKP0R; i <= RTC_BKP31R; i += 4)
	this -> m_pBKPR[ j++ ] = nullptr;
    }

    RTC &RTC::operator=(const RTC &sRTC)
    {
      this -> m_pTR = sRTC.m_pTR;
      this -> m_pDR = sRTC.m_pDR;
      this -> m_pCR = sRTC.m_pCR;
      this -> m_pISR = sRTC.m_pISR;
      this -> m_pPRER = sRTC.m_pPRER;
      this -> m_pWUTR = sRTC.m_pWUTR;
      this -> m_pALRMAR = sRTC.m_pALRMAR;
      this -> m_pALRMBR = sRTC.m_pALRMBR;
      this -> m_pWPR = sRTC.m_pWPR;
      this -> m_pSSR = sRTC.m_pSSR;
      this -> m_pSHIFTR = sRTC.m_pSHIFTR;
      this -> m_pTSTR = sRTC.m_pTSTR;
      this -> m_pTSDR = sRTC.m_pTSDR;
      this -> m_pTSSSR = sRTC.m_pTSSSR;
      this -> m_pCALR = sRTC.m_pCALR;
      this -> m_pTAMPCR = sRTC.m_pTAMPCR;
      this -> m_pALRMASSR = sRTC.m_pALRMASSR;
      this -> m_pALRMBSSR = sRTC.m_pALRMBSSR;
      this -> m_pOR = sRTC.m_pOR;
      for(size_t i = 0; i < 32; i++)
        this -> m_pBKPR[ i ] = sRTC.m_pBKPR[ i ];
      return *this;
    }

    tRTC_TR *RTC::getTR(void)
    {
      tRTC_TR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pTR;
      }
      return pReturnValue;
    }

    tRTC_DR *RTC::getDR(void)
    {
      tRTC_DR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pDR;
      }
      return pReturnValue;
    }

    tRTC_CR *RTC::getCR(void)
    {
      tRTC_CR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pCR;
      }
      return pReturnValue;
    }

    tRTC_ISR *RTC::getISR(void)
    {
      tRTC_ISR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pISR;
      }
      return pReturnValue;
    }

    tRTC_PRER *RTC::getPRER(void)
    {
      tRTC_PRER *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pPRER;
      }
      return pReturnValue;
    }

    tRTC_WUTR *RTC::getWUTR(void)
    {
      tRTC_WUTR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pWUTR;
      }
      return pReturnValue;
    }

    tRTC_ALRMR *RTC::getALRMAR(void)
    {
      tRTC_ALRMR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pALRMAR;
      }
      return pReturnValue;
    }

    tRTC_ALRMR *RTC::getALRMBR(void)
    {
      tRTC_ALRMR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pALRMBR;
      }
      return pReturnValue;
    }

    tRTC_WPR *RTC::getWPR(void)
    {
      tRTC_WPR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pWPR;
      }
      return pReturnValue;
    }

    tRTC_SSR *RTC::getSSR(void)
    {
      tRTC_SSR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pSSR;
      }
      return pReturnValue;
    }

    tRTC_SHIFTR *RTC::getSHIFTR(void)
    {
      tRTC_SHIFTR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pSHIFTR;
      }
      return pReturnValue;
    }

    tRTC_TSTR *RTC::getTSTR(void)
    {
      tRTC_TSTR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pTSTR;
      }
      return pReturnValue;
    }

    tRTC_TSDR *RTC::getTSDR(void)
    {
      tRTC_TSDR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pTSDR;
      }
      return pReturnValue;
    }

    tRTC_TSSSR *RTC::getTSSSR(void)
    {
      tRTC_TSSSR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pTSSSR;
      }
      return pReturnValue;
    }

    tRTC_CALR *RTC::getCALR(void)
    {
      tRTC_CALR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pCALR;
      }
      return pReturnValue;
    }

    tRTC_TAMPCR *RTC::getTAMPCR(void)
    {
      tRTC_TAMPCR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pTAMPCR;
      }
      return pReturnValue;
    }

    tRTC_ALRMSSR *RTC::getALRMASSR(void)
    {
      tRTC_ALRMSSR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pALRMASSR;
      }
      return pReturnValue;
    }

    tRTC_ALRMSSR *RTC::getALRMBSSR(void)
    {
      tRTC_ALRMSSR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pALRMBSSR;
      }
      return pReturnValue;
    }

    tRTC_OR *RTC::getOR(void)
    {
      tRTC_OR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pOR;
      }
      return pReturnValue;
    }

    tRTC_BKPR *RTC::getBKPR(const size_t &n)
    {
      tRTC_BKPR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	if(n < 32) {
	  pReturnValue = this -> m_pBKPR[ n ];
        }
      }
      return pReturnValue;
    }

    void RTC::init(void)
    {
      if (this -> getBase()) {
	;
      }
    }

    /*
     * brief:  Deinitializes the RTC peripheral registers to their default reset values.
     * param:  None
     * retval: None
     */
    void RTC::deInit(void)
    {
      if(this -> getBase()) {
          ;
      }
    }

    bool RTC::startConfig(const uint32_t &nTimeout = 0)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	tRTC_WPR sTempWPR;
	tRTC_ISR sTempISR;

	// Disable registers protection.
	sTempWPR.WPR = this -> m_pWPR -> WPR;
	sTempWPR.KEY = 0xca;
	this -> m_pWPR -> WPR = sTempWPR.WPR;
	sTempWPR.WPR = this -> m_pWPR -> WPR;
	sTempWPR.KEY = 0x53;
	this -> m_pWPR -> WPR = sTempWPR.WPR;

	// Configure RTC for initialization mode.
	sTempISR.ISR = this -> m_pISR -> ISR;
	// Set INIT bit to 1 in the RTC_ISR register to enter initialization mode.
	sTempISR.INIT = 1;
	this -> m_pISR -> ISR = sTempISR.ISR;
	if(nTimeout == 0) {
	  do {
	    sTempISR.ISR = this -> m_pISR -> ISR;
	  } while(sTempISR.INITF == 0);
	  bReturnValue = true;
	} else {
	  uint32_t nCount = 0;
	  do {
	    sTempISR.ISR = this -> m_pISR -> ISR;
	  } while((sTempISR.INITF == 0) && (nCount++ < nTimeout));
	  if(nCount < nTimeout)
	    bReturnValue = true;
	}
      }
      return bReturnValue;
    }

    bool RTC::endConfig(void)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	// Exit initialization mode.
	this -> m_pISR -> INIT = 0;
	// Wrong key to re-enable write protection.
	this -> m_pWPR -> KEY = 0xff;
	this -> m_pWPR -> KEY = 0xff;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool RTC::getPrescaler(uint8_t *pPreDivA, uint16_t *pPreDivS)
    {
      bool bReturnValue = false;
      //
      if(pPreDivA) {
	if(pPreDivS) {
	  if(getBase()) {
	    *pPreDivA = this -> m_pPRER -> PREDIV_A;
	    *pPreDivS = this -> m_pPRER -> PREDIV_S;
	    bReturnValue = true;
	  }
	}
      }
      return bReturnValue;
    }

    bool RTC::setPrescaler(const uint8_t &nPreDivA, const uint16_t &nPreDivS)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	tRTC_PRER sTempPRER;
	sTempPRER.PRER = this -> m_pPRER -> PRER;
	sTempPRER.PREDIV_A = nPreDivA & 0b01111111;
	sTempPRER.PREDIV_S = nPreDivS & 0b0111111111111111;
	this -> m_pPRER -> PRER = sTempPRER.PRER;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool RTC::setCalendarConfig(const struct tm &time, const bool &h24)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	// Update calendar infos
	this -> m_pTR -> SU = (uint32_t) time.tm_sec - (uint32_t) (time.tm_sec / 10);
	this -> m_pTR -> ST = (uint32_t) (time.tm_sec / 10);
	this -> m_pTR -> MNU = (uint32_t) time.tm_min - (uint32_t) (time.tm_min / 10);
	this -> m_pTR -> MNT = (uint32_t) (time.tm_min / 10);
	this -> m_pTR -> HU = (uint32_t) time.tm_hour - (uint32_t) (time.tm_hour / 10);
	this -> m_pTR -> HT = (uint32_t) (time.tm_hour / 10);
	this -> m_pDR -> DU = (uint32_t) time.tm_mday - (uint32_t) (time.tm_mday / 10);
	this -> m_pDR -> DT = (uint32_t) (time.tm_mday / 10);
	this -> m_pDR -> MU = (uint32_t) time.tm_mon - (uint32_t) (time.tm_mon / 10);
	this -> m_pDR -> MT = (uint32_t) (time.tm_mon / 10);
	this -> m_pDR -> YU = (uint32_t) time.tm_year - (uint32_t) (time.tm_year / 10);
	this -> m_pDR -> YT = (uint32_t) (time.tm_year / 10);
	this -> m_pCR -> FMT = (h24 ? 1 : 0);
	bReturnValue = true;
      }
      return bReturnValue;
    }

    void RTC::writeProtectionCommand(const tFunctionalState &sStatus)
    {
      if(this -> getBase()) {
	if(sStatus == DISABLE) {
	  this -> m_pWPR -> KEY = 0xca;
	  this -> m_pWPR -> KEY = 0x53;
	} else {
	  this -> m_pWPR -> KEY = 0x53;
	  this -> m_pWPR -> KEY = 0xcd;
	}
      }
    }
  }

#ifdef __cplusplus
}
#endif

// end of stm32h7xx_rtc.cpp file.
