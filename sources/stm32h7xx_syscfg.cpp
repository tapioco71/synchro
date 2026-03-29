//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_syscfg.cpp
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

#include "stm32h7xx_syscfg.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  // Globals.
  extern uint32_t nLocalTime;
  extern LOG::log< LOG_QUEUE_DEPTH> sSystemLogs;

  //
  extern void HardFault_Handler(void);

  namespace SYSCFG {

    SYSCFG::SYSCFG(const uint32_t &nBase)
    {
      if(nBase != 0)
	this -> setBase(nBase);
      else
	this -> setBase(SYSCFG_BASE);
      //
      if(this -> getBase()) {
	size_t j = 0;
	this -> m_pPMCR = reinterpret_cast<tSYSCFG_PMCR *>((*this)[ SYSCFG_PMCR ]);
	for(int32_t i = SYSCFG_EXTICR1; i <= SYSCFG_EXTICR4; i += 4)
	  this -> m_pEXTICR[ j++ ] = reinterpret_cast<tSYSCFG_EXTICR *>((*this)[ i ]);
	this -> m_pCFGR = reinterpret_cast<tSYSCFG_CFGR *>((*this)[ SYSCFG_CFGR ]);
	this -> m_pCCCSR = reinterpret_cast<tSYSCFG_CCCSR *>((*this)[SYSCFG_CCCSR ]);
	this -> m_pCCVR = reinterpret_cast<tSYSCFG_CCVR *>((*this)[ SYSCFG_CCVR ]);
	this -> m_pCCCR = reinterpret_cast<tSYSCFG_CCCR *>((*this)[ SYSCFG_CCCR ]);
	this -> m_pADC2ALT = reinterpret_cast<tSYSCFG_ADC2ALT *>((*this)[ SYSCFG_ADC2ALT ]);
	this -> m_pPKGR = reinterpret_cast<tSYSCFG_PKGR *>((*this)[ SYSCFG_PKGR ]);
	this -> m_pUR0 = reinterpret_cast<tSYSCFG_UR0 *>((*this)[ SYSCFG_UR0 ]);
	this -> m_pUR2 = reinterpret_cast<tSYSCFG_UR2 *>((*this)[ SYSCFG_UR2 ]);
	this -> m_pUR3 = reinterpret_cast<tSYSCFG_UR3 *>((*this)[ SYSCFG_UR3 ]);
	this -> m_pUR4 = reinterpret_cast<tSYSCFG_UR4 *>((*this)[ SYSCFG_UR4 ]);
	this -> m_pUR5 = reinterpret_cast<tSYSCFG_UR5 *>((*this)[ SYSCFG_UR5 ]);
	this -> m_pUR6 = reinterpret_cast<tSYSCFG_UR6 *>((*this)[ SYSCFG_UR6 ]);
	this -> m_pUR7 = reinterpret_cast<tSYSCFG_UR7 *>((*this)[ SYSCFG_UR7 ]);
	this -> m_pUR11 = reinterpret_cast<tSYSCFG_UR11 *>((*this)[ SYSCFG_UR11 ]);
	this -> m_pUR12 = reinterpret_cast<tSYSCFG_UR12 *>((*this)[ SYSCFG_UR12 ]);
	this -> m_pUR13 = reinterpret_cast<tSYSCFG_UR13 *>((*this)[ SYSCFG_UR13 ]);
	this -> m_pUR14 = reinterpret_cast<tSYSCFG_UR14 *>((*this)[ SYSCFG_UR14 ]);
	this -> m_pUR15 = reinterpret_cast<tSYSCFG_UR15 *>((*this)[ SYSCFG_UR15 ]);
	this -> m_pUR16 = reinterpret_cast<tSYSCFG_UR16 *>((*this)[ SYSCFG_UR16 ]);
	this -> m_pUR17 = reinterpret_cast<tSYSCFG_UR17 *>((*this)[ SYSCFG_UR17 ]);
	this -> m_pUR18 = reinterpret_cast<tSYSCFG_UR18 *>((*this)[ SYSCFG_UR18 ]);
      } else {
	this -> m_pPMCR = nullptr;
	for(size_t i = 0; i < 4; i++)
	  this -> m_pEXTICR[ i ] = nullptr;
	this -> m_pCFGR = nullptr;
	this -> m_pCCCSR = nullptr;
	this -> m_pCCVR = nullptr;
	this -> m_pCCCR = nullptr;
	this -> m_pADC2ALT = nullptr;
	this -> m_pPKGR = nullptr;
	this -> m_pUR0 = nullptr;
	this -> m_pUR2 = nullptr;
	this -> m_pUR3 = nullptr;
	this -> m_pUR4 = nullptr;
	this -> m_pUR5 = nullptr;
	this -> m_pUR6 = nullptr;
	this -> m_pUR7 = nullptr;
	this -> m_pUR11 = nullptr;
	this -> m_pUR12 = nullptr;
	this -> m_pUR13 = nullptr;
	this -> m_pUR14 = nullptr;
	this -> m_pUR15 = nullptr;
	this -> m_pUR16 = nullptr;
	this -> m_pUR17 = nullptr;
	this -> m_pUR18 = nullptr;
      }
    }

    SYSCFG::SYSCFG(const SYSCFG &sSYSCFG)
    {
      *this = sSYSCFG;
    }

    SYSCFG::~SYSCFG()
    {
    }

    SYSCFG &SYSCFG::operator=(const SYSCFG &sSYSCFG)
    {
      this -> m_pPMCR = sSYSCFG.m_pPMCR;
      for(size_t i = 0; i < 4; i++)
	this -> m_pEXTICR[ i ] = sSYSCFG.m_pEXTICR[ i ];
      this -> m_pCFGR = sSYSCFG.m_pCFGR;
      this -> m_pCCCSR = sSYSCFG.m_pCCCSR;
      this -> m_pCCVR = sSYSCFG.m_pCCVR;
      this -> m_pCCCR = sSYSCFG.m_pCCCR;
      this -> m_pADC2ALT = sSYSCFG.m_pADC2ALT;
      this -> m_pPKGR = sSYSCFG.m_pPKGR;
      this -> m_pUR0 = sSYSCFG.m_pUR0;
      this -> m_pUR2 = sSYSCFG.m_pUR2;
      this -> m_pUR3 = sSYSCFG.m_pUR3;
      this -> m_pUR4 = sSYSCFG.m_pUR4;
      this -> m_pUR5 = sSYSCFG.m_pUR5;
      this -> m_pUR6 = sSYSCFG.m_pUR6;
      this -> m_pUR7 = sSYSCFG.m_pUR7;
      this -> m_pUR11 = sSYSCFG.m_pUR11;
      this -> m_pUR12 = sSYSCFG.m_pUR12;
      this -> m_pUR13 = sSYSCFG.m_pUR13;
      this -> m_pUR14 = sSYSCFG.m_pUR14;
      this -> m_pUR15 = sSYSCFG.m_pUR15;
      this -> m_pUR16 = sSYSCFG.m_pUR16;
      this -> m_pUR17 = sSYSCFG.m_pUR17;
      this -> m_pUR18 = sSYSCFG.m_pUR18;
      return *this;
    }

    tSYSCFG_PMCR *SYSCFG::getPMCR(void)
    {
      tSYSCFG_PMCR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pPMCR;
      }
      return pReturnValue;
    }

    tSYSCFG_EXTICR *SYSCFG::getEXTICR(const size_t &n)
    {
      tSYSCFG_EXTICR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	if(n < 4) {
	  pReturnValue = this -> m_pEXTICR[ n ];
	}
      }
      return pReturnValue;
    }

    tSYSCFG_CFGR *SYSCFG::getCFGR(void)
    {
      tSYSCFG_CFGR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pCFGR;
      }
      return pReturnValue;
    }

    tSYSCFG_CCCSR *SYSCFG::getCCCSR(void)
    {
      tSYSCFG_CCCSR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pCCCSR;
      }
      return pReturnValue;
    }

    tSYSCFG_CCVR *SYSCFG::getCCVR(void)
    {
      tSYSCFG_CCVR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pCCVR;
      }
      return pReturnValue;
    }

    tSYSCFG_CCCR *SYSCFG::getCCCR(void)
    {
      tSYSCFG_CCCR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pCCCR;
      }
      return pReturnValue;
    }

    tSYSCFG_ADC2ALT *SYSCFG::getADC2ALT(void)
    {
      tSYSCFG_ADC2ALT *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pADC2ALT;
      }
      return pReturnValue;
    }

    tSYSCFG_PKGR *SYSCFG::getPKGR(void)
    {
      tSYSCFG_PKGR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pPKGR;
      }
      return pReturnValue;
    }

    tSYSCFG_UR0 *SYSCFG::getUR0(void)
    {
      tSYSCFG_UR0 *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pUR0;
      }
      return pReturnValue;
    }

    tSYSCFG_UR2 *SYSCFG::getUR2(void)
    {
      tSYSCFG_UR2 *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pUR2;
      }
      return pReturnValue;
    }

    tSYSCFG_UR3 *SYSCFG::getUR3(void)
    {
      tSYSCFG_UR3 *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pUR3;
      }
      return pReturnValue;
    }

    tSYSCFG_UR4 *SYSCFG::getUR4(void)
    {
      tSYSCFG_UR4 *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pUR4;
      }
      return pReturnValue;
    }

    tSYSCFG_UR5 *SYSCFG::getUR5(void)
    {
      tSYSCFG_UR5 *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pUR5;
      }
      return pReturnValue;
    }

    tSYSCFG_UR6 *SYSCFG::getUR6(void)
    {
      tSYSCFG_UR6 *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pUR6;
      }
      return pReturnValue;
    }

    tSYSCFG_UR7 *SYSCFG::getUR7(void)
    {
      tSYSCFG_UR7 *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pUR7;
      }
      return pReturnValue;
    }

    tSYSCFG_UR11 *SYSCFG::getUR11(void)
    {
      tSYSCFG_UR11 *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pUR11;
      }
      return pReturnValue;
    }

    tSYSCFG_UR12 *SYSCFG::getUR12(void)
    {
      tSYSCFG_UR12 *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pUR12;
      }
      return pReturnValue;
    }

    tSYSCFG_UR13 *SYSCFG::getUR13(void)
    {
      tSYSCFG_UR13 *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pUR13;
      }
      return pReturnValue;
    }

    tSYSCFG_UR14 *SYSCFG::getUR14(void)
    {
      tSYSCFG_UR14 *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pUR14;
      }
      return pReturnValue;
    }

    tSYSCFG_UR15 *SYSCFG::getUR15(void)
    {
      tSYSCFG_UR15 *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pUR15;
      }
      return pReturnValue;
    }

    tSYSCFG_UR16 *SYSCFG::getUR16(void)
    {
      tSYSCFG_UR16 *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pUR16;
      }
      return pReturnValue;
    }

    tSYSCFG_UR17 *SYSCFG::getUR17(void)
    {
      tSYSCFG_UR17 *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pUR17;
      }
      return pReturnValue;
    }

    tSYSCFG_UR18 *SYSCFG::getUR18(void)
    {
      tSYSCFG_UR18 *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pUR18;
      }
      return pReturnValue;
    }

    bool SYSCFG::init(void)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool SYSCFG::deInit(void)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool SYSCFG::isCPUFrequencyBoostEnabled(void)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	tSYSCFG_UR18 sTempUR18;
	sTempUR18.UR18 = this -> m_pUR18 -> UR18;
	bReturnValue = (sTempUR18.CPU_FREQ_BOOST == 1);
      }
      return bReturnValue;
    }

  }

#ifdef __cplusplus
}
#endif

// end of stm32h7xx_syscfg.cpp file.
