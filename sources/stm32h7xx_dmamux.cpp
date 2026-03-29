//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_dmamux.cpp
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

#include "stm32h7xx_dmamux.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  // Globals
  extern uint32_t nLocalTime;
  extern LOG::log< LOG_QUEUE_DEPTH > sSystemLogs;

  //
  extern void HardFault_Handler(void);

  namespace DMAMUX {

    // DMAMUX parent class.

    DMAMUX::DMAMUX(const uint32_t &nBase)
    {
      if(nBase != 0)
	setBase(nBase);
      if(getBase()) {
	this -> m_pRGSR = reinterpret_cast<tDMAMUX_RGSR *>((*this)[ DMAMUX_RGSR ]);
	this -> m_pRGCFR = reinterpret_cast<tDMAMUX_RGCFR *>((*this)[ DMAMUX_RGCFR ]);
      } else {
	this -> m_pRGSR = nullptr;
	this -> m_pRGCFR = nullptr;
      }
    }

    DMAMUX::DMAMUX(const DMAMUX &sDMAMUX)
    {
      *this = sDMAMUX;
    }

    DMAMUX::~DMAMUX()
    {
    }

    DMAMUX &DMAMUX::operator=(const DMAMUX &sDMAMUX)
    {
      this -> m_pRGSR = sDMAMUX.m_pRGSR;
      this -> m_pRGCFR = sDMAMUX.m_pRGCFR;
      return *this;
    }

    __IO tDMAMUX_RGSR *DMAMUX::getRGSR(void)
    {
      tDMAMUX_RGSR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pRGSR;
      }
      return pReturnValue;
    }

    __IO tDMAMUX_RGCFR *DMAMUX::getRGCFR(void)
    {
      tDMAMUX_RGCFR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pRGCFR;
      }
      return pReturnValue;
    }

    // DMAMUX_D2 class.
    DMAMUX_D2::DMAMUX_D2() : DMAMUX(DMAMUX1_BASE)
    {
      if(getBase()) {
	for(size_t i = 0; i < 16; i++)
	  this -> m_pCCR[ i ] = reinterpret_cast<tDMAMUX1_CCR *>((*this)[ DMAMUX_C0CR + 0x04 * i ]);
	this -> m_pCSR = reinterpret_cast<tDMAMUX1_CSR *>((*this)[ DMAMUX_CSR ]);
	this -> m_pCFR = reinterpret_cast<tDMAMUX1_CFR *>((*this)[ DMAMUX_CFR ]);
	for(size_t i = 0; i < 8; i++)
	  this -> m_pRGCR[ i ] = reinterpret_cast<tDMAMUX1_RGCR *>((*this)[ DMAMUX_RG0CR + 0x04 * i ]);
      } else {
	for(size_t i = 0; i < 16; i++)
	  this -> m_pCCR[ i ] = nullptr;
	this -> m_pCSR = nullptr;
	this -> m_pCFR = nullptr;
	for(size_t i = 0; i < 8; i++)
	  this -> m_pRGCR[ i ] = nullptr;
      }
    }

    DMAMUX_D2::DMAMUX_D2(const DMAMUX_D2 &sDMAMUX)
    {
      *this = sDMAMUX;
    }

    DMAMUX_D2::~DMAMUX_D2()
    {
    }

    DMAMUX_D2 &DMAMUX_D2::operator=(const DMAMUX_D2 &sDMAMUX)
    {
      for(size_t i = 0; i < 16; i++)
	this -> m_pCCR[ i ] = sDMAMUX.m_pCCR[ i ];
      this -> m_pCSR = sDMAMUX.m_pCSR;
      this -> m_pCFR = sDMAMUX.m_pCFR;
      for(size_t i = 0; i < 8; i++)
	this -> m_pRGCR[ i ] = sDMAMUX.m_pRGCR[ i ];
      this -> DMAMUX::operator=(sDMAMUX);
      return *this;
    }

    __IO tDMAMUX1_CCR *DMAMUX_D2::getCCR(const size_t &n)
    {
      tDMAMUX1_CCR *pReturnValue = nullptr;
      //
      if(getBase()) {
	if(n < 16)
	  pReturnValue = this -> m_pCCR[ n ];
      }
      return pReturnValue;
    }

    __IO tDMAMUX1_CSR *DMAMUX_D2::getCSR(void)
    {
      tDMAMUX1_CSR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pCSR;
      }
      return pReturnValue;
    }

    __IO tDMAMUX1_CFR *DMAMUX_D2::getCFR(void)
    {
      tDMAMUX1_CFR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pCFR;
      }
      return pReturnValue;
    }

    __IO tDMAMUX1_RGCR *DMAMUX_D2::getRGCR(const size_t &n)
    {
      tDMAMUX1_RGCR *pReturnValue = nullptr;
      //
      if(getBase()) {
	if(n < 8) {
	  pReturnValue = this -> m_pRGCR[ n ];
	}
      }
      return pReturnValue;
    }

    bool DMAMUX_D2::init(std::list<tRequestChannel> sRequestChannels,	\
			 std::list<tRequestGenerator> sRequestGenerators)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
	tDMAMUX1_CCR sTempCCR;
	tDMAMUX1_RGCR sTempRGCR;
	for(std::list<tRequestChannel>::iterator nI = sRequestChannels.begin(); \
	    nI != sRequestChannels.end();				\
	    nI++) {
	  sTempCCR.CCR = this -> m_pCCR[ nI -> m_nRequestChannelNumber ] -> CCR;
	  sTempCCR.DMAREQ_ID = (nI -> m_nDMARequest & 0b1111111);
	  sTempCCR.SOIE = nI -> m_sSynchronizationOverrunInterruptState;
	  sTempCCR.EGE = nI -> m_sEventGenerationState;
	  sTempCCR.SPOL = nI -> m_sSynchronizationPolarity;
	  sTempCCR.NBREQ = ((nI -> m_nNumberOfRequests - 1) & 0b11111);
	  sTempCCR.SYNC_ID = (nI -> m_nSynchronizationInputsToResources & 0b111);
	  this -> m_pCCR[ nI -> m_nRequestChannelNumber ] -> CCR = sTempCCR.CCR;
	}
	for(std::list<tRequestGenerator>::iterator nI = sRequestGenerators.begin(); \
	    nI != sRequestGenerators.end();				\
	    nI++) {
	  sTempRGCR.RGCR = this -> m_pRGCR[ nI -> m_nRequestGeneratorNumber ] -> RGCR;
	  sTempRGCR.SIG_ID = (nI -> m_nSignalIdentification & 0b11111);
	  sTempRGCR.OIE = nI -> m_sTriggerOverrunInterruptState;
	  sTempRGCR.GE = nI -> m_sRequestGeneratorChannelState;
	  sTempRGCR.GPOL = nI -> m_sRequestGeneratorTriggerPolarity;
	  sTempRGCR.GNBREQ = ((nI -> m_nNumberOfGeneratedRequests - 1) & 0b11111);
	  this -> m_pRGCR[ nI -> m_nRequestGeneratorNumber ] -> RGCR = sTempRGCR.RGCR;
	}
	bReturnValue = true;
      }
      return bReturnValue;
    }

    // DMAMUX 2
    DMAMUX_D3::DMAMUX_D3() : DMAMUX(DMAMUX2_BASE)
    {
      if(getBase()) {
	for(size_t i = 0; i < 8; i++)
	  this -> m_pCCR[ i ] = reinterpret_cast<tDMAMUX2_CCR *>((*this)[ DMAMUX_C0CR + 0x04 * i ]);
	this -> m_pCSR = reinterpret_cast<tDMAMUX2_CSR *>((*this)[ DMAMUX_CSR ]);
	this -> m_pCFR = reinterpret_cast<tDMAMUX2_CFR *>((*this)[ DMAMUX_CFR ]);
	for(size_t i = 0; i < 4; i++)
	  this -> m_pRGCR[ i ] = reinterpret_cast<tDMAMUX2_RGCR *>((*this)[ DMAMUX_RG0CR + 0x04 * i ]);
      } else {
	for(size_t i = 0; i < 8; i++)
	  this -> m_pCCR[ i ] = nullptr;
	this -> m_pCSR = nullptr;
	this -> m_pCFR = nullptr;
	for(size_t i = 0; i < 4; i++)
	  this -> m_pRGCR[ i ] = nullptr;
      }
    }

    DMAMUX_D3 &DMAMUX_D3::operator=(const DMAMUX_D3 &sDMAMUX)
    {
      for(size_t i = 0; i < 8; i++)
	this -> m_pCCR[ i ] = sDMAMUX.m_pCCR[ i ];
      this -> m_pCSR = sDMAMUX.m_pCSR;
      this -> m_pCFR = sDMAMUX.m_pCFR;
      for(size_t i = 0; i < 4; i++)
	this -> m_pRGCR[ i ] = sDMAMUX.m_pRGCR[ i ];
      this -> DMAMUX::operator=(sDMAMUX);
      return *this;
    }

    __IO tDMAMUX2_CCR *DMAMUX_D3::getCCR(const size_t &n)
    {
      tDMAMUX2_CCR *pReturnValue = nullptr;
      //
      if(getBase()) {
	if(n < 8) {
	  pReturnValue = this -> m_pCCR[ n ];
	}
      }
      return pReturnValue;
    }

    __IO tDMAMUX2_CSR *DMAMUX_D3::getCSR(void)
    {
      tDMAMUX2_CSR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pCSR;
      }
      return pReturnValue;
    }

    __IO tDMAMUX2_CFR *DMAMUX_D3::getCFR(void)
    {
      tDMAMUX2_CFR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pCFR;
      }
      return pReturnValue;
    }

    __IO tDMAMUX2_RGCR *DMAMUX_D3::getRGCR(const size_t &n)
    {
      tDMAMUX2_RGCR *pReturnValue = nullptr;
      //
      if(getBase()) {
	if(n < 4) {
	  pReturnValue = this -> m_pRGCR[ n ];
	}
      }
      return pReturnValue;
    }

    bool DMAMUX_D3::init(std::list<tRequestChannel> sRequestChannels,	\
			 std::list<tRequestGenerator> sRequestGenerators)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
	tDMAMUX1_CCR sTempCCR;
	tDMAMUX1_RGCR sTempRGCR;
	for(std::list<tRequestChannel>::iterator nI = sRequestChannels.begin(); \
	    nI != sRequestChannels.end();				\
	    nI++) {
	  sTempCCR.CCR = this -> m_pCCR[ nI -> m_nRequestChannelNumber ] -> CCR;
	  sTempCCR.DMAREQ_ID = (nI -> m_nDMARequest & 0b11111);
	  sTempCCR.SOIE = nI -> m_sSynchronizationOverrunInterruptState;
	  sTempCCR.EGE = nI -> m_sEventGenerationState;
	  sTempCCR.SPOL = nI -> m_sSynchronizationPolarity;
	  sTempCCR.NBREQ = ((nI -> m_nNumberOfRequests - 1) & 0b1111);
	  sTempCCR.SYNC_ID = (nI -> m_nSynchronizationInputsToResources & 0b11111);
	  this -> m_pCCR[ nI -> m_nRequestChannelNumber ] -> CCR = sTempCCR.CCR;
	}
	for(std::list<tRequestGenerator>::iterator nI = sRequestGenerators.begin(); \
	    nI != sRequestGenerators.end();				\
	    nI++) {
	  sTempRGCR.RGCR = this -> m_pRGCR[ nI -> m_nRequestGeneratorNumber ] -> RGCR;
	  sTempRGCR.SIG_ID = (nI -> m_nSignalIdentification & 0b11111);
	  sTempRGCR.OIE = nI -> m_sTriggerOverrunInterruptState;
	  sTempRGCR.GE = nI -> m_sRequestGeneratorChannelState;
	  sTempRGCR.GPOL = nI -> m_sRequestGeneratorTriggerPolarity;
	  sTempRGCR.GNBREQ = ((nI -> m_nNumberOfGeneratedRequests - 1) & 0b11111);
	  this -> m_pRGCR[ nI -> m_nRequestGeneratorNumber ] -> RGCR = sTempRGCR.RGCR;
	}
	bReturnValue = true;
      }
      return bReturnValue;
    }

  }

#ifdef __cplusplus
}
#endif

// end of stm32h7xx_dmamux.cpp file.
