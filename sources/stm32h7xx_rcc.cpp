//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_rcc.cpp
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

#include "system.hpp"
#include "stm32h7xx_rcc.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  // Globals.
  extern uint32_t nLocalTime;
  extern LOG::log< LOG_QUEUE_DEPTH > sSystemLogs;

  //
  extern void HardFault_Handler(void);

  namespace RCC {

    RCC::RCC(const uint32_t &nBase)
    {
      if(nBase != 0)
        this -> setBase(nBase);
      else
        this -> setBase(RCC_BASE);
      if(this -> getBase()) {
        size_t i;
        this -> m_pCR = reinterpret_cast<tRCC_CR *>((*this)[ RCC_CR ]);
        this -> m_pHSICFGR = reinterpret_cast<tRCC_HSICFGR *>((*this)[ RCC_HSICFGR ]);
        this -> m_pCRRCR = reinterpret_cast<tRCC_CRRCR *>((*this)[ RCC_CRRCR ]);
        this -> m_pCSICFGR = reinterpret_cast<tRCC_CSICFGR *>((*this)[ RCC_CSICFGR ]);
        this -> m_pCFGR = reinterpret_cast<tRCC_CFGR *>((*this)[ RCC_CFGR ]);
        this -> m_pD1CFGR = reinterpret_cast<tRCC_D1CFGR *>((*this)[ RCC_D1CFGR ]);
        this -> m_pD2CFGR = reinterpret_cast<tRCC_D2CFGR *>((*this)[ RCC_D2CFGR ]);
        this -> m_pD3CFGR = reinterpret_cast<tRCC_D3CFGR *>((*this)[ RCC_D3CFGR ]);
        this -> m_pPLLCKSELR = reinterpret_cast<tRCC_PLLCKSELR *>((*this)[ RCC_PLLCKSELR ]);
        this -> m_pPLLCFGR = reinterpret_cast<tRCC_PLLCFGR *>((*this)[ RCC_PLLCFGR ]);
        i = 0;
        for(int32_t j = RCC_PLL1DIVR; j <= RCC_PLL3DIVR; j += 8)
          this -> m_pPLLDIVR[ i++ ] = reinterpret_cast<tRCC_PLLDIVR *>((*this)[ j ]);
        i = 0;
        for(int32_t j = RCC_PLL1FRACR; j <= RCC_PLL3FRACR; j += 8)
          this -> m_pPLLFRACR[ i++ ] = reinterpret_cast<tRCC_PLLFRACR *>((*this)[ j ]);
        this -> m_pD1CCIPR = reinterpret_cast<tRCC_D1CCIPR *>((*this)[ RCC_D1CCIPR ]);
        this -> m_pD2CCIP1R = reinterpret_cast<tRCC_D2CCIP1R *>((*this)[ RCC_D2CCIP1R ]);
        this -> m_pD2CCIP2R = reinterpret_cast<tRCC_D2CCIP2R *>((*this)[ RCC_D2CCIP2R ]);
        this -> m_pD3CCIPR = reinterpret_cast<tRCC_D3CCIPR *>((*this)[ RCC_D3CCIPR ]);
        this -> m_pCIER = reinterpret_cast<tRCC_CIER *>((*this)[ RCC_CIER ]);
        this -> m_pCIFR = reinterpret_cast<tRCC_CIFR *>((*this)[ RCC_CIFR ]);
        this -> m_pCICR = reinterpret_cast<tRCC_CICR *>((*this)[ RCC_CICR ]);
        this -> m_pBDCR = reinterpret_cast<tRCC_BDCR *>((*this)[ RCC_BDCR ]);
        this -> m_pCSR = reinterpret_cast<tRCC_CSR *>((*this)[ RCC_CSR ]);
        this -> m_pAHB3RSTR = reinterpret_cast<tRCC_AHB3RSTR *>((*this)[ RCC_AHB3RSTR ]);
        this -> m_pAHB1RSTR = reinterpret_cast<tRCC_AHB1RSTR *>((*this)[ RCC_AHB1RSTR ]);
        this -> m_pAHB2RSTR = reinterpret_cast<tRCC_AHB2RSTR *>((*this)[ RCC_AHB2RSTR ]);
        this -> m_pAHB4RSTR = reinterpret_cast<tRCC_AHB4RSTR *>((*this)[ RCC_AHB4RSTR ]);
        this -> m_pAPB3RSTR = reinterpret_cast<tRCC_APB3RSTR *>((*this)[ RCC_APB3RSTR ]);
        this -> m_pAPB1LRSTR = reinterpret_cast<tRCC_APB1LRSTR *>((*this)[ RCC_APB1LRSTR ]);
        this -> m_pAPB1HRSTR = reinterpret_cast<tRCC_APB1HRSTR *>((*this)[ RCC_APB1HRSTR ]);
        this -> m_pAPB2RSTR = reinterpret_cast<tRCC_APB2RSTR *>((*this)[ RCC_APB2RSTR ]);
        this -> m_pAPB4RSTR = reinterpret_cast<tRCC_APB4RSTR *>((*this)[ RCC_APB4RSTR ]);
        this -> m_pGCR = reinterpret_cast<tRCC_GCR *>((*this)[ RCC_GCR ]);
        this -> m_pD3AMR = reinterpret_cast<tRCC_D3AMR *>((*this)[ RCC_D3AMR ]);
        this -> m_pRSR = reinterpret_cast<tRCC_RSR *>((*this)[ RCC_RSR ]);
        this -> m_pAHB3ENR = reinterpret_cast<tRCC_AHB3ENR *>((*this)[ RCC_AHB3ENR ]);
        this -> m_pAHB1ENR = reinterpret_cast<tRCC_AHB1ENR *>((*this)[ RCC_AHB1ENR ]);
        this -> m_pAHB2ENR = reinterpret_cast<tRCC_AHB2ENR *>((*this)[ RCC_AHB2ENR ]);
        this -> m_pAHB4ENR = reinterpret_cast<tRCC_AHB4ENR *>((*this)[ RCC_AHB4ENR ]);
        this -> m_pAPB3ENR = reinterpret_cast<tRCC_APB3ENR *>((*this)[ RCC_APB3ENR ]);
        this -> m_pAPB1LENR = reinterpret_cast<tRCC_APB1LENR *>((*this)[ RCC_APB1LENR ]);
        this -> m_pAPB1HENR = reinterpret_cast<tRCC_APB1HENR *>((*this)[ RCC_APB1HENR ]);
        this -> m_pAPB2ENR = reinterpret_cast<tRCC_APB2ENR *>((*this)[ RCC_APB2ENR ]);
        this -> m_pAPB4ENR = reinterpret_cast<tRCC_APB4ENR *>((*this)[ RCC_APB4ENR ]);
        this -> m_pAHB3LPENR = reinterpret_cast<tRCC_AHB3LPENR *>((*this)[ RCC_AHB3LPENR ]);
        this -> m_pAHB1LPENR = reinterpret_cast<tRCC_AHB1LPENR *>((*this)[ RCC_AHB1LPENR ]);
        this -> m_pAHB2LPENR = reinterpret_cast<tRCC_AHB2LPENR *>((*this)[ RCC_AHB2LPENR ]);
        this -> m_pAHB4LPENR = reinterpret_cast<tRCC_AHB4LPENR *>((*this)[ RCC_AHB4LPENR ]);
        this -> m_pAPB3LPENR = reinterpret_cast<tRCC_APB3LPENR *>((*this)[ RCC_APB3LPENR ]);
        this -> m_pAPB1LLPENR = reinterpret_cast<tRCC_APB1LLPENR *>((*this)[ RCC_APB1LLPENR ]);
        this -> m_pAPB1HLPENR = reinterpret_cast<tRCC_APB1HLPENR *>((*this)[ RCC_APB1HLPENR ]);
        this -> m_pAPB2LPENR = reinterpret_cast<tRCC_APB2LPENR *>((*this)[ RCC_APB2LPENR ]);
        this -> m_pAPB4LPENR = reinterpret_cast<tRCC_APB4LPENR *>((*this)[ RCC_APB4LPENR ]);
        this -> m_pC1_RSR = reinterpret_cast<tRCC_RSR *>((*this)[ RCC_C1_RSR ]);
        this -> m_pC1_AHB3ENR = reinterpret_cast<tRCC_AHB3ENR *>((*this)[ RCC_C1_AHB3ENR ]);
        this -> m_pC1_AHB1ENR = reinterpret_cast<tRCC_AHB1ENR *>((*this)[ RCC_C1_AHB1ENR ]);
        this -> m_pC1_AHB2ENR = reinterpret_cast<tRCC_AHB2ENR *>((*this)[ RCC_C1_AHB2ENR ]);
        this -> m_pC1_AHB4ENR = reinterpret_cast<tRCC_AHB4ENR *>((*this)[ RCC_C1_AHB4ENR ]);
        this -> m_pC1_APB3ENR = reinterpret_cast<tRCC_APB3ENR *>((*this)[ RCC_C1_APB3ENR ]);
        this -> m_pC1_APB1LENR = reinterpret_cast<tRCC_APB1LENR *>((*this)[ RCC_C1_APB1LENR ]);
        this -> m_pC1_APB2HENR = reinterpret_cast<tRCC_APB1HENR *>((*this)[ RCC_C1_APB1HENR ]);
        this -> m_pC1_APB2ENR = reinterpret_cast<tRCC_APB2ENR *>((*this)[ RCC_C1_APB2ENR ]);
        this -> m_pC1_APB4ENR = reinterpret_cast<tRCC_APB4ENR *>((*this)[ RCC_C1_APB4ENR ]);
        this -> m_pC1_AHB3LPENR = reinterpret_cast<tRCC_AHB3LPENR *>((*this)[ RCC_C1_AHB3LPENR ]);
        this -> m_pC1_AHB1LPENR = reinterpret_cast<tRCC_AHB1LPENR *>((*this)[ RCC_C1_AHB1LPENR ]);
        this -> m_pC1_AHB2LPENR = reinterpret_cast<tRCC_AHB2LPENR *>((*this)[ RCC_C1_AHB2LPENR ]);
        this -> m_pC1_AHB4LPENR = reinterpret_cast<tRCC_AHB4LPENR *>((*this)[ RCC_C1_AHB4LPENR ]);
        this -> m_pC1_APB3LPENR = reinterpret_cast<tRCC_APB3LPENR *>((*this)[ RCC_C1_APB3LPENR ]);
        this -> m_pC1_APB1LLPENR = reinterpret_cast<tRCC_APB1LLPENR *>((*this)[ RCC_C1_APB1LLPENR ]);
        this -> m_pC1_APB1HLPENR = reinterpret_cast<tRCC_APB1HLPENR *>((*this)[ RCC_C1_APB1HLPENR ]);
        this -> m_pC1_APB2LPENR = reinterpret_cast<tRCC_APB2LPENR *>((*this)[ RCC_C1_APB2LPENR ]);
        this -> m_pC1_APB4LPENR = reinterpret_cast<tRCC_APB4LPENR *>((*this)[ RCC_C1_APB4LPENR ]);
      } else {
        this -> m_pCR = nullptr;
        this -> m_pHSICFGR = nullptr;
        this -> m_pCRRCR = nullptr;
        this -> m_pCSICFGR = nullptr;
        this -> m_pCFGR = nullptr;
        this -> m_pD1CFGR = nullptr;
        this -> m_pD2CFGR = nullptr;
        this -> m_pD3CFGR = nullptr;
        this -> m_pPLLCKSELR = nullptr;
        this -> m_pPLLCFGR = nullptr;
        for(size_t i = 0; i < 3; i++) {
          this -> m_pPLLDIVR[ i ] = nullptr;
          this -> m_pPLLFRACR[ i ] = nullptr;
        }
        this -> m_pD1CCIPR = nullptr;
        this -> m_pD2CCIP1R = nullptr;
        this -> m_pD2CCIP2R = nullptr;
        this -> m_pD3CCIPR = nullptr;
        this -> m_pCIER = nullptr;
        this -> m_pCIFR = nullptr;
        this -> m_pCICR = nullptr;
        this -> m_pBDCR = nullptr;
        this -> m_pCSR = nullptr;
        this -> m_pAHB3RSTR = nullptr;
        this -> m_pAHB1RSTR = nullptr;
        this -> m_pAHB2RSTR = nullptr;
        this -> m_pAHB4RSTR = nullptr;
        this -> m_pAPB3RSTR = nullptr;
        this -> m_pAPB1LRSTR = nullptr;
        this -> m_pAPB1HRSTR = nullptr;
        this -> m_pAPB2RSTR = nullptr;
        this -> m_pAPB4RSTR = nullptr;
        this -> m_pGCR = nullptr;
        this -> m_pD3AMR = nullptr;
        this -> m_pRSR = nullptr;
        this -> m_pAHB3ENR = nullptr;
        this -> m_pAHB1ENR = nullptr;
        this -> m_pAHB2ENR = nullptr;
        this -> m_pAHB4ENR = nullptr;
        this -> m_pAPB3ENR = nullptr;
        this -> m_pAPB1LENR = nullptr;
        this -> m_pAPB1HENR = nullptr;
        this -> m_pAPB2ENR = nullptr;
        this -> m_pAPB4ENR = nullptr;
        this -> m_pAHB3LPENR = nullptr;
        this -> m_pAHB1LPENR = nullptr;
        this -> m_pAHB2LPENR = nullptr;
        this -> m_pAHB4LPENR = nullptr;
        this -> m_pAPB3LPENR = nullptr;
        this -> m_pAPB1LLPENR = nullptr;
        this -> m_pAPB1HLPENR = nullptr;
        this -> m_pAPB2LPENR = nullptr;
        this -> m_pAPB4LPENR = nullptr;
        this -> m_pC1_RSR = nullptr;
        this -> m_pC1_AHB3ENR = nullptr;
        this -> m_pC1_AHB1ENR = nullptr;
        this -> m_pC1_AHB2ENR = nullptr;
        this -> m_pC1_AHB4ENR = nullptr;
        this -> m_pC1_APB3ENR = nullptr;
        this -> m_pC1_APB1LENR = nullptr;
        this -> m_pC1_APB2HENR = nullptr;
        this -> m_pC1_APB2ENR = nullptr;
        this -> m_pC1_APB4ENR = nullptr;
        this -> m_pC1_AHB3LPENR = nullptr;
        this -> m_pC1_AHB1LPENR = nullptr;
        this -> m_pC1_AHB2LPENR = nullptr;
        this -> m_pC1_AHB4LPENR = nullptr;
        this -> m_pC1_APB3LPENR = nullptr;
        this -> m_pC1_APB1LLPENR = nullptr;
        this -> m_pC1_APB1HLPENR = nullptr;
        this -> m_pC1_APB2LPENR = nullptr;
        this -> m_pC1_APB4LPENR = nullptr;
      }
    }

    RCC::RCC(const RCC &sRCC)
    {
      *this = sRCC;
    }

    RCC::~RCC(void)
    {
    }

    tRCC_D1CFGR *RCC::getD1CFGR(void)
    {
      tRCC_D1CFGR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pD1CFGR;
      }
      return pReturnValue;
    }

    bool RCC::init(void)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	//
	;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool RCC::deInit(void)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	//
	;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool RCC::setHSIClockFrequency(const tHSIFrequencies &sFrequency)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_RCC_HSI_FREQUENCY_VALUE(sFrequency));
	tRCC_CR sTempCR;
	sTempCR.CR = this -> m_pCR -> CR;
	sTempCR.HSIDIV = (sFrequency & 0b11);
	this -> m_pCR -> CR = sTempCR.CR;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool RCC::isHSIClockUpdated(void)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	tRCC_CR sTempCR;
	sTempCR.CR = this -> m_pCR -> CR;
	bReturnValue = (sTempCR.HSIDIVF == 1);
      }
      return bReturnValue;
    }

    bool RCC::isSourceClockReady(const tSourceClocks &sSource)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_RCC_SOURCE_CLOCK_NAME(sSource));
	tRCC_CR sTempCR;
	tRCC_BDCR sTempBDCR;
	tRCC_CSR sTempCSR;
	switch(sSource) {
	case NO_CLOCK:
	  bReturnValue = true;
	  break;

	case HSI_CLOCK:
	  sTempCR.CR = this -> m_pCR -> CR;
	  bReturnValue = (sTempCR.HSIRDY == 1);
	  break;

	case CSI_CLOCK:
	  sTempCR.CR = this -> m_pCR -> CR;
	  bReturnValue = (sTempCR.CSIRDY == 1);
	  break;

	case HSI48_CLOCK:
	  sTempCR.CR = this -> m_pCR -> CR;
	  bReturnValue = (sTempCR.HSI48RDY == 1);
	  break;

	case HSE_CLOCK:
	  sTempCR.CR = this -> m_pCR -> CR;
	  bReturnValue = (sTempCR.HSERDY == 1);
	  break;

	case LSE_CLOCK:
	  sTempBDCR.BDCR = this -> m_pBDCR -> BDCR;
	  bReturnValue = (sTempBDCR.LSERDY == 1);
	  break;

	case LSI_CLOCK:
	  sTempCSR.CSR = this -> m_pCSR -> CSR;
	  bReturnValue = (sTempCSR.LSIRDY == 1);
	  break;
	}
      }
      return bReturnValue;
    }

    bool RCC::isPLLReady(const tPLLNames &sPLL)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_RCC_PLL_NAME(sPLL));
	tRCC_CR sTempCR;
	sTempCR.CR = this -> m_pCR -> CR;
	switch(sPLL) {
	case NO_PLL:
	  bReturnValue = true;
	  break;

	case PLL1:
	  bReturnValue = (sTempCR.PLL1RDY == 1);
	  break;

	case PLL2:
	  bReturnValue = (sTempCR.PLL2RDY == 1);
	  break;

	case PLL3:
	  bReturnValue = (sTempCR.PLL3RDY == 1);
	  break;
	}
      }
      return bReturnValue;
    }

    bool RCC::setHSEBypass(const tFunctionalState &sState)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	this -> m_pCR -> HSEBYP = (uint32_t) sState;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool RCC::setSourceClockState(const tSourceClocks &sSource, const tFunctionalState &sNewState)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	// Check the parameters
	assert_param(IS_RCC_SOURCE_CLOCK(sSource));
	assert_param(IS_FUNCTIONAL_STATE(sNewState));
	tRCC_CR sTempCR;
	tRCC_BDCR sTempBDCR;
	tRCC_CSR sTempCSR;
	switch(sSource) {
	case NO_CLOCK:
	  ;
	  break;

	case HSI_CLOCK:
	  sTempCR.CR = this -> m_pCR -> CR;
	  sTempCR.HSION = sNewState;
	  this -> m_pCR -> CR = sTempCR.CR;
	  break;

	case CSI_CLOCK:
	  sTempCR.CR = this -> m_pCR -> CR;
	  sTempCR.CSION = sNewState;
	  this -> m_pCR -> CR = sTempCR.CR;
	  break;

	case HSI48_CLOCK:
	  sTempCR.CR = this -> m_pCR -> CR;
	  sTempCR.HSI48ON = sNewState;
	  this -> m_pCR -> CR = sTempCR.CR;
	  break;

	case HSE_CLOCK:
	  sTempCR.CR = this -> m_pCR -> CR;
	  sTempCR.HSEON = sNewState;
	  this -> m_pCR -> CR = sTempCR.CR;
	  break;

	case LSE_CLOCK:
	  sTempBDCR.BDCR = this -> m_pBDCR -> BDCR;
	  sTempBDCR.LSEON = sNewState;
	  this -> m_pBDCR -> BDCR = sTempBDCR.BDCR;
	  break;

	case LSI_CLOCK:
	  sTempCSR.CSR = this -> m_pCSR -> CSR;
	  sTempCSR.LSION = sNewState;
	  this -> m_pCSR -> CSR = sTempCSR.CSR;
	  break;
	}
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool RCC::setPLLsSource(const tPLLSources &sSource)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_RCC_PLL_SOURCE_CLOCK_NAME(sSource));
	tRCC_PLLCKSELR sTempPLLCKSELR;
	sTempPLLCKSELR.PLLCKSELR = this -> m_pPLLCKSELR -> PLLCKSELR;
	sTempPLLCKSELR.PLLSRC = (sSource & 0b11);
	this -> m_pPLLCKSELR -> PLLCKSELR = sTempPLLCKSELR.PLLCKSELR;
      }
      return bReturnValue;
    }

    bool RCC::setPLLState(const tPLLNames &sPLL, const tFunctionalState &sNewState)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_RCC_PLL_NAME(sPLL));
	assert_param(IS_FUNCTIONAL_STATE(sNewState));
	tRCC_CR sTempCR;
	sTempCR.CR = this -> m_pCR -> CR;
	switch(sPLL) {
	case NO_PLL:
	  ;
	  break;

	case PLL1:
	  sTempCR.PLL1ON = sNewState;
	  break;

	case PLL2:
	  sTempCR.PLL2ON = sNewState;
	  break;

	case PLL3:
	  sTempCR.PLL3ON = sNewState;
	  break;
	}
	this -> m_pCR -> CR = sTempCR.CR;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool RCC::setPLLInputPrescaler(const tPLLNames &sPLL, const uint8_t &nPrescalerValue)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	tRCC_PLLCKSELR sTempPLLCKSELR;
	assert_param(IS_RCC_PLL_NAME(sPLL));
	assert_param(IS_RCC_PLL_PRESCALER_VALUE(nPrescalerValue));
	sTempPLLCKSELR.PLLCKSELR = this -> m_pPLLCKSELR -> PLLCKSELR;
	switch(sPLL) {
	case NO_PLL:
	  ;
	  break;

	case PLL1:
	  sTempPLLCKSELR.DIVM1 = (nPrescalerValue & 0b111111);
	  break;

	case PLL2:
	  sTempPLLCKSELR.DIVM2 = (nPrescalerValue & 0b111111);
	  break;

	case PLL3:
	  sTempPLLCKSELR.DIVM3 = (nPrescalerValue & 0b111111);
	  break;
	}
	this -> m_pPLLCKSELR -> PLLCKSELR = sTempPLLCKSELR.PLLCKSELR;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool RCC::setPLLConfiguration(const tPLLNames &sName,               \
                                  const tPLLVCOSelections &sVCOSelection, \
                                  const tPLLInputClockRanges &sInputRange, \
                                  const tFunctionalState &sFractionalModeState, \
                                  const tFunctionalState &sPOutputState, \
                                  const tFunctionalState &sQOutputState, \
                                  const tFunctionalState &sROutputState, \
                                  const uint16_t &nN,                   \
                                  const uint8_t &nP,                    \
                                  const uint8_t &nQ,                    \
                                  const uint8_t &nR,                    \
                                  ...)
    {
      bool bReturnValue = false;
      uint16_t nFractionalPart = 0;
      //
      if(this -> getBase()) {
	tRCC_PLLCFGR sTempPLLCFGR;
	tRCC_PLLFRACR sTempPLLFRACR;
	tRCC_PLLDIVR sTempPLLDIVR;
	assert_param(IS_RCC_PLL_NAME(sName));
	assert_param(IS_RCC_PLL_VCO_SELECTION(sVCOSelection));
	assert_param(IS_RCC_PLL_INPUT_CLOCK_RANGE(sInputRange));
	assert_param(IS_FUNCTIONAL_STATE(sFractionalState));
	assert_param(IS_FUNCTIONAL_STATE(sPOutputState));
	assert_param(IS_FUNCTIONAL_STATE(sQOutputState));
	assert_param(IS_FUNCTIONAL_STATE(sROutputState));
	assert_param(IS_RCC_PLL_DIVN_VALUE(nN));
	assert_param(IS_RCC_PLL_DIVP_VALUE(nP));
	assert_param(IS_RCC_PLL_DIVQ_VALUE(nQ));
	assert_param(IS_RCC_PLL_DIVR_VALUE(nR));
	if(sFractionalModeState == ENABLE) {
	  va_list aplist;
	  va_start(aplist, nR);
	  nFractionalPart = va_arg(aplist, int);
	  va_end(aplist);
	  assert_param(IS_RCC_PLL_FRACTIONAL_VALUE(nFracionalPart));
	}
	sTempPLLCFGR.PLLCFGR = this -> m_pPLLCFGR -> PLLCFGR;
	switch(sName) {
	case NO_PLL:
	  ;
	  break;

	case PLL1:
	  sTempPLLCFGR.PLL1VCOSEL = sVCOSelection;
	  sTempPLLCFGR.PLL1RGE = sInputRange;
	  sTempPLLCFGR.PLL1FRACEN = 0;
	  sTempPLLCFGR.DIVP1EN = sPOutputState;
	  sTempPLLCFGR.DIVQ1EN = sQOutputState;
	  sTempPLLCFGR.DIVR1EN = sROutputState;
	  this -> m_pPLLCFGR -> PLLCFGR = sTempPLLCFGR.PLLCFGR;
	  if(sFractionalModeState == ENABLE) {
	    sTempPLLFRACR.PLLFRACR = this -> m_pPLLFRACR[ 0 ] -> PLLFRACR;
	    sTempPLLFRACR.FRACN = (nFractionalPart & 0b1111111111111);
	    this -> m_pPLLFRACR[ 0 ] -> PLLFRACR = sTempPLLFRACR.PLLFRACR;
	    sTempPLLCFGR.PLL1FRACEN = 1;
	    this -> m_pPLLCFGR -> PLLCFGR = sTempPLLCFGR.PLLCFGR;
	  }
	  sTempPLLDIVR.PLLDIVR = this -> m_pPLLDIVR[ 0 ] -> PLLDIVR;
	  sTempPLLDIVR.DIVN = (nN & 0b111111111);
	  sTempPLLDIVR.DIVP = (nP & 0b1111111);
	  sTempPLLDIVR.DIVQ = (nQ & 0b1111111);
	  sTempPLLDIVR.DIVR = (nR & 0b1111111);
	  this -> m_pPLLDIVR[ 0 ] -> PLLDIVR = sTempPLLDIVR.PLLDIVR;
	  break;

	case PLL2:
	  sTempPLLCFGR.PLL2VCOSEL = sVCOSelection;
	  sTempPLLCFGR.PLL2RGE = sInputRange;
	  sTempPLLCFGR.PLL2FRACEN = 0;
	  sTempPLLCFGR.DIVP2EN = sPOutputState;
	  sTempPLLCFGR.DIVQ2EN = sQOutputState;
	  sTempPLLCFGR.DIVR2EN = sROutputState;
	  this -> m_pPLLCFGR -> PLLCFGR = sTempPLLCFGR.PLLCFGR;
	  if(sFractionalModeState == ENABLE) {
	    sTempPLLFRACR.PLLFRACR = this -> m_pPLLFRACR[ 1 ] -> PLLFRACR;
	    sTempPLLFRACR.FRACN = (nFractionalPart & 0b1111111111111);
	    this -> m_pPLLFRACR[ 1 ] -> PLLFRACR = sTempPLLFRACR.PLLFRACR;
	    sTempPLLCFGR.PLL2FRACEN = 1;
	    this -> m_pPLLCFGR -> PLLCFGR = sTempPLLCFGR.PLLCFGR;
	  }
	  sTempPLLDIVR.PLLDIVR = this -> m_pPLLDIVR[ 1 ] -> PLLDIVR;
	  sTempPLLDIVR.DIVN = (nN & 0b111111111);
	  sTempPLLDIVR.DIVP = (nP & 0b1111111);
	  sTempPLLDIVR.DIVQ = (nQ & 0b1111111);
	  sTempPLLDIVR.DIVR = (nR & 0b1111111);
	  this -> m_pPLLDIVR[ 1 ] -> PLLDIVR = sTempPLLDIVR.PLLDIVR;
	  break;

	case PLL3:
	  sTempPLLCFGR.PLL3VCOSEL = sVCOSelection;
	  sTempPLLCFGR.PLL3RGE = sInputRange;
	  sTempPLLCFGR.PLL3FRACEN = 0;
	  sTempPLLCFGR.DIVP3EN = sPOutputState;
	  sTempPLLCFGR.DIVQ3EN = sQOutputState;
	  sTempPLLCFGR.DIVR3EN = sROutputState;
	  this -> m_pPLLCFGR -> PLLCFGR = sTempPLLCFGR.PLLCFGR;
	  if(sFractionalModeState == ENABLE) {
	    sTempPLLFRACR.PLLFRACR = this -> m_pPLLFRACR[ 2 ] -> PLLFRACR;
	    sTempPLLFRACR.FRACN = (nFractionalPart & 0b1111111111111);
	    this -> m_pPLLFRACR[ 2 ] -> PLLFRACR = sTempPLLFRACR.PLLFRACR;
	    sTempPLLCFGR.PLL3FRACEN = 1;
	    this -> m_pPLLCFGR -> PLLCFGR = sTempPLLCFGR.PLLCFGR;
	  }
	  sTempPLLDIVR.PLLDIVR = this -> m_pPLLDIVR[ 2 ] -> PLLDIVR;
	  sTempPLLDIVR.DIVN = (nN & 0b111111111);
	  sTempPLLDIVR.DIVP = (nP & 0b1111111);
	  sTempPLLDIVR.DIVQ = (nQ & 0b1111111);
	  sTempPLLDIVR.DIVR = (nR & 0b1111111);
	  this -> m_pPLLDIVR[ 2 ] -> PLLDIVR = sTempPLLDIVR.PLLDIVR;
	  break;
	}
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool RCC::setPLLDividers(const tPLLNames &sPLL,     \
                             const uint16_t &nN,        \
                             const uint8_t &nP,         \
                             const uint8_t &nQ,         \
                             const uint8_t &nR)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	tRCC_PLLDIVR sTempPLLDIVR[ 3 ];
	assert_param(IS_RCC_PLL_NAME(sPLL));
	assert_param(IS_RCC_PLL_N_DIVIDER_VALUE(nN));
	assert_param(IS_RCC_PLL_PQR_DIVIDER_VALUE(nP));
	assert_param(IS_RCC_PLL_PQR_DIVIDER_VALUE(nQ));
	assert_param(IS_RCC_PLL_PQR_DIVIDER_VALUE(nR));
	switch(sPLL) {
	case NO_PLL:
	  ;
	  break;

	case PLL1:
	  sTempPLLDIVR[ 0 ].PLLDIVR = this -> m_pPLLDIVR[ 0 ] -> PLLDIVR;
	  sTempPLLDIVR[ 0 ].DIVN = (nN & 0b111111111);
	  sTempPLLDIVR[ 0 ].DIVP = (nP & 0b1111111);
	  sTempPLLDIVR[ 0 ].DIVQ = (nQ & 0b1111111);
	  sTempPLLDIVR[ 0 ].DIVR = (nR & 0b1111111);
	  this -> m_pPLLDIVR[ 0 ] -> PLLDIVR = sTempPLLDIVR[ 0 ].PLLDIVR;
	  break;

	case PLL2:
	  sTempPLLDIVR[ 1 ].PLLDIVR = this -> m_pPLLDIVR[ 1 ] -> PLLDIVR;
	  sTempPLLDIVR[ 1 ].DIVN = (nN & 0b111111111);
	  sTempPLLDIVR[ 1 ].DIVP = (nP & 0b1111111);
	  sTempPLLDIVR[ 1 ].DIVQ = (nQ & 0b1111111);
	  sTempPLLDIVR[ 1 ].DIVR = (nR & 0b1111111);
	  this -> m_pPLLDIVR[ 1 ] -> PLLDIVR = sTempPLLDIVR[ 1 ].PLLDIVR;
	  break;

	case PLL3:
	  sTempPLLDIVR[ 2 ].PLLDIVR = this -> m_pPLLDIVR[ 2 ] -> PLLDIVR;
	  sTempPLLDIVR[ 2 ].DIVN = (nN & 0b111111111);
	  sTempPLLDIVR[ 2 ].DIVP = (nP & 0b1111111);
	  sTempPLLDIVR[ 2 ].DIVQ = (nQ & 0b1111111);
	  sTempPLLDIVR[ 2 ].DIVR = (nR & 0b1111111);
	  this -> m_pPLLDIVR[ 2 ] -> PLLDIVR = sTempPLLDIVR[ 2 ].PLLDIVR;
	  break;
	}
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool RCC::setSystemClockSource(const tSystemClockSources &sClock)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_RCC_SYS_CK_SOURCE_CLOCK(sClock));
	tRCC_CFGR sTempCFGR;
	sTempCFGR.CFGR = this -> m_pCFGR -> CFGR;
	sTempCFGR.SW = sClock;
	this -> m_pCFGR -> CFGR = sTempCFGR.CFGR;
      }
      return bReturnValue;
    }

    bool RCC::isSystemClockUpdated(void)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	tRCC_CFGR sTempCFGR;
	sTempCFGR.CFGR = this -> m_pCFGR -> CFGR;
	bReturnValue = (sTempCFGR.SW == sTempCFGR.SWS);
      }
      return bReturnValue;
    }

    bool RCC::setD1ClockPrescaler(const tD1ClockPrescalerFactors &sPrescalerFactor)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_RCC_AHB_PRESCALER_VALUE(sPrescalerValue));
	tRCC_D1CFGR sTempD1CFGR;
	sTempD1CFGR.D1CFGR = this -> m_pD1CFGR -> D1CFGR;
	sTempD1CFGR.D1CPRE = sPrescalerFactor;
	this -> m_pD1CFGR -> D1CFGR = sTempD1CFGR.D1CFGR;
      }
      return bReturnValue;
    }

    bool RCC::getClocksFrequencies(tClocks *pClocks)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	if(pClocks) {
	  tRCC_CR sTempCR;
	  tRCC_CFGR sTempCFGR;
	  tRCC_PLLCKSELR sTempPLLCKSELR;
	  tRCC_PLLCFGR sTempPLLCFGR;
	  tRCC_PLLDIVR sTempPLLDIVR[ 3 ];
	  tRCC_PLLFRACR sTempPLLFRACR[ 3 ];

	  //
	  sTempCR.CR = this -> m_pCR -> CR;
	  sTempCFGR.CFGR = this -> m_pCFGR -> CFGR;
	  sTempPLLCKSELR.PLLCKSELR = this -> m_pPLLCKSELR -> PLLCKSELR;
	  sTempPLLCFGR.PLLCFGR = this -> m_pPLLCFGR -> PLLCFGR;
	  for(int i = 0; i < 3; i++) {
	    sTempPLLDIVR[ i ].PLLDIVR = this -> m_pPLLDIVR[ i ] -> PLLDIVR;
	    sTempPLLFRACR[ i ].PLLFRACR = this -> m_pPLLFRACR[ i ] -> PLLFRACR;
	  }

	  //
	  bzero((void *) pClocks, sizeof(tClocks));

	  // Clock sources.
	  pClocks -> m_nCSIClock = CSI_VALUE;
	  pClocks -> m_nHSEClock = HSE_VALUE;
	  pClocks -> m_nHSI48Clock = HSI48_VALUE;
	  pClocks -> m_nHSIClock = HSI_VALUE;
	  pClocks -> m_nLSEClock = LSE_VALUE;
	  pClocks -> m_nLSIClock = LSI_VALUE;
	  switch(sTempPLLCKSELR.PLLSRC) {
	  case PLLSRC_NO_CLOCK:
	    pClocks -> m_nPLLSourceClock = 0;
	    break;

	  case PLLSRC_HSI_CK:
	    pClocks -> m_nPLLSourceClock = pClocks -> m_nHSIClock;
	    break;

	  case PLLSRC_CSI_CK:
	    pClocks -> m_nPLLSourceClock = pClocks -> m_nCSIClock;
	    break;

	  case PLLSRC_HSE_CK:
	    pClocks -> m_nPLLSourceClock = pClocks -> m_nHSEClock;
	    break;
	  }
	  //
	  pClocks -> m_sPLLs[ 0 ].m_bEnable = sTempCR.PLL1ON == 1 ? true : false;
	  pClocks -> m_sPLLs[ 1 ].m_bEnable = sTempCR.PLL2ON == 1 ? true : false;
	  pClocks -> m_sPLLs[ 2 ].m_bEnable = sTempCR.PLL3ON == 1 ? true : false;
	  pClocks -> m_sPLLs[ 0 ].m_nReferenceClock = pClocks -> m_nPLLSourceClock / sTempPLLCKSELR.DIVM1;
	  pClocks -> m_sPLLs[ 1 ].m_nReferenceClock = pClocks -> m_nPLLSourceClock / sTempPLLCKSELR.DIVM2;
	  pClocks -> m_sPLLs[ 2 ].m_nReferenceClock = pClocks -> m_nPLLSourceClock / sTempPLLCKSELR.DIVM3;
	  pClocks -> m_sPLLs[ 0 ].m_nFractionalPart = ((sTempPLLCFGR.PLL1FRACEN == 1) ? sTempPLLFRACR[ 0 ].FRACN : 0);
	  pClocks -> m_sPLLs[ 1 ].m_nFractionalPart = ((sTempPLLCFGR.PLL2FRACEN == 1) ? sTempPLLFRACR[ 1 ].FRACN : 0);
	  pClocks -> m_sPLLs[ 2 ].m_nFractionalPart = ((sTempPLLCFGR.PLL3FRACEN == 1) ? sTempPLLFRACR[ 2 ].FRACN : 0);
	  pClocks -> m_sPLLs[ 0 ].m_nVCOClock = ((sTempPLLCFGR.PLL1FRACEN == 1) ? \
						 (uint32_t) (((uint64_t) pClocks -> m_sPLLs[ 0 ].m_nReferenceClock * \
							      (uint64_t) pClocks -> m_sPLLs[ 0 ].m_nFractionalPart) >> 13) : 0);
	  pClocks -> m_sPLLs[ 1 ].m_nVCOClock = ((sTempPLLCFGR.PLL2FRACEN == 1) ? \
						 (uint32_t) (((uint64_t) pClocks -> m_sPLLs[ 1 ].m_nReferenceClock * \
							      (uint64_t) pClocks -> m_sPLLs[ 1 ].m_nFractionalPart) >> 13) : 0);
	  pClocks -> m_sPLLs[ 2 ].m_nVCOClock = ((sTempPLLCFGR.PLL3FRACEN == 1) ? \
						 (uint32_t) (((uint64_t) pClocks -> m_sPLLs[ 2 ].m_nReferenceClock * \
							      (uint64_t) pClocks -> m_sPLLs[ 2 ].m_nFractionalPart) >> 13) : 0);
	  pClocks -> m_sPLLs[ 0 ].m_bDIVPOutputEnable = (sTempPLLCFGR.DIVP1EN == 1);
	  pClocks -> m_sPLLs[ 0 ].m_bDIVQOutputEnable = (sTempPLLCFGR.DIVQ1EN == 1);
	  pClocks -> m_sPLLs[ 0 ].m_bDIVROutputEnable = (sTempPLLCFGR.DIVR1EN == 1);
	  pClocks -> m_sPLLs[ 1 ].m_bDIVPOutputEnable = (sTempPLLCFGR.DIVP2EN == 1);
	  pClocks -> m_sPLLs[ 1 ].m_bDIVQOutputEnable = (sTempPLLCFGR.DIVQ2EN == 1);
	  pClocks -> m_sPLLs[ 1 ].m_bDIVROutputEnable = (sTempPLLCFGR.DIVR2EN == 1);
	  pClocks -> m_sPLLs[ 2 ].m_bDIVPOutputEnable = (sTempPLLCFGR.DIVP3EN == 1);
	  pClocks -> m_sPLLs[ 2 ].m_bDIVQOutputEnable = (sTempPLLCFGR.DIVQ3EN == 1);
	  pClocks -> m_sPLLs[ 2 ].m_bDIVROutputEnable = (sTempPLLCFGR.DIVR3EN == 1);
	  for(int i = 0; i < 3; i++) {
	    pClocks -> m_sPLLs[ i ].m_nDIVN = sTempPLLDIVR[ i ].DIVN;
	    pClocks -> m_sPLLs[ i ].m_nDIVP = sTempPLLDIVR[ i ].DIVP;
	    pClocks -> m_sPLLs[ i ].m_nDIVQ = sTempPLLDIVR[ i ].DIVQ;
	    pClocks -> m_sPLLs[ i ].m_nDIVR = sTempPLLDIVR[ i ].DIVR;
	    pClocks -> m_sPLLs[ i ].m_sName = (tPLLNames) (i + 1);
	    if(pClocks -> m_sPLLs[ i ].m_bEnable) {
	      pClocks -> m_sPLLs[ i ].m_nVCOClock += (uint32_t) pClocks -> m_sPLLs[ i ].m_nReferenceClock * \
		(uint32_t) pClocks -> m_sPLLs[ i ].m_nDIVN;
	      pClocks -> m_sPLLs[ i ].m_nPClock = pClocks -> m_sPLLs[ i ].m_nVCOClock / (pClocks -> m_sPLLs[ i ].m_nDIVP + 1);
	      pClocks -> m_sPLLs[ i ].m_nQClock = pClocks -> m_sPLLs[ i ].m_nVCOClock / (pClocks -> m_sPLLs[ i ].m_nDIVQ + 1);
	      pClocks -> m_sPLLs[ i ].m_nRClock = pClocks -> m_sPLLs[ i ].m_nVCOClock / (pClocks -> m_sPLLs[ i ].m_nDIVR + 1);
	    }
	  }
	  switch(sTempCFGR.SW) {
	  case SW_HSI_CK:
	    pClocks -> m_nSystemClock = pClocks -> m_nHSIClock;
	    break;

	  case SW_CSI_CK:
	    pClocks -> m_nSystemClock = pClocks -> m_nCSIClock;
	    break;

	  case SW_HSE_CK:
	    pClocks -> m_nSystemClock = pClocks -> m_nHSEClock;
	    break;

	  case SW_PLL1_P_CK:
	    pClocks -> m_nSystemClock = (((sTempPLLCFGR.DIVP1EN == 1) && (sTempCR.PLL1ON == 1)) ? pClocks -> m_sPLLs[ 0 ].m_nPClock : 0);
	    break;
	  }
	  bReturnValue = true;
	}
      }
      return bReturnValue;
    }

    bool RCC::setAHBPrescaler(const tAHBPrescalerFactors &sPrescalerFactor)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_RCC_AHB_PRESCALER_VALUE(sPrescalerValue));
	tRCC_D1CFGR sTempD1CFGR;
	sTempD1CFGR.D1CFGR = this -> m_pD1CFGR -> D1CFGR;
	sTempD1CFGR.HPRE = sPrescalerFactor;
	this -> m_pD1CFGR -> D1CFGR = sTempD1CFGR.D1CFGR;
      }
      return bReturnValue;
    }

    bool RCC::setAPB1Prescaler(const tAPB1PrescalerFactors &sPrescalerFactor)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_RCC_APB1_PRESCALER_VALUE(sPrescalerFactor));
	tRCC_D2CFGR sTempD2CFGR;
	sTempD2CFGR.D2CFGR = this -> m_pD2CFGR -> D2CFGR;
	sTempD2CFGR.D2PPRE1 = sPrescalerFactor;
	this -> m_pD2CFGR -> D2CFGR = sTempD2CFGR.D2CFGR;
      }
      return bReturnValue;
    }

    bool RCC::setAPB2Prescaler(const tAPB2PrescalerFactors &sPrescalerFactor)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_RCC_APB2_PRESCALER_VALUE(sPrescalerFactor));
	tRCC_D2CFGR sTempD2CFGR;
	sTempD2CFGR.D2CFGR = this -> m_pD2CFGR -> D2CFGR;
	sTempD2CFGR.D2PPRE2 = sPrescalerFactor;
	this -> m_pD2CFGR -> D2CFGR = sTempD2CFGR.D2CFGR;
      }
      return bReturnValue;
    }

    bool RCC::setAPB3Prescaler(const tAPB3PrescalerFactors &sPrescalerFactor)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_RCC_APB3_PRESCALER_VALUE(sPrescalerFactor));
	tRCC_D1CFGR sTempD1CFGR;
	sTempD1CFGR.D1CFGR = this -> m_pD1CFGR -> D1CFGR;
	sTempD1CFGR.D1PPRE2 = sPrescalerFactor;
	this -> m_pD1CFGR -> D1CFGR = sTempD1CFGR.D1CFGR;
      }
      return bReturnValue;
    }

    bool RCC::setAPB4Prescaler(const tAPB4PrescalerFactors &sPrescalerFactor)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_RCC_APB4_PRESCALER_VALUE(sPrescalerFactor));
	tRCC_D3CFGR sTempD3CFGR;
	sTempD3CFGR.D3CFGR = this -> m_pD3CFGR -> D3CFGR;
	sTempD3CFGR.D3PPRE = sPrescalerFactor;
	this -> m_pD3CFGR -> D3CFGR = sTempD3CFGR.D3CFGR;
      }
      return bReturnValue;
    }

    bool RCC::setMCOClockSource(const tMCONames &sMCO, const tMCOClockSources &sSource)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_RCC_MCO_NAME(sMCO));
	tRCC_CFGR sTempCFGR;
	sTempCFGR.CFGR = this -> m_pCFGR -> CFGR;
	switch(sMCO) {
	case MCO1:
	  assert_param(IS_RCC_MCO1_CLOCK_SOURCE_NAME(sSource));
	  sTempCFGR.MCO1 = sSource;
	  break;

	case MCO2:
	  assert_param(IS_RCC_MCO2_CLOCK_SOURCE_NAME(sSource));
	  sTempCFGR.MCO2 = sSource;
	  break;
	}
	this -> m_pCFGR -> CFGR = sTempCFGR.CFGR;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool RCC::setMCOPrescaler(const tMCONames &sMCO, const uint8_t &nPrescalerFactor)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_RCC_MCO_NAME(sPLL));
	assert_param(IS_RCC_MCO_PRESCALER_VALUE(nPrescalerFactor));
	tRCC_CFGR sTempCFGR;
	sTempCFGR.CFGR = this -> m_pCFGR -> CFGR;
	switch(sMCO) {
	case MCO1:
	  sTempCFGR.MCO1PRE = (nPrescalerFactor & 0xf);
	  break;

	case MCO2:
	  sTempCFGR.MCO2PRE = (nPrescalerFactor & 0xf);
	  break;
	}
	this -> m_pCFGR -> CFGR = sTempCFGR.CFGR;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool RCC::setPeripheralClockState(const tBusNames &sBusName,        \
                                      const tEnableBits &sPeripheral,   \
                                      const tFunctionalState &sNewState)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_RCC_BUS_NAME(sBusName));
	assert_param(IS_FUNCTIONAL_STATE(sNewState));
	tRCC_APB1LENR sTempAPB1LENR;
	tRCC_APB1HENR sTempAPB1HENR;
	tRCC_APB2ENR sTempAPB2ENR;
	tRCC_APB3ENR sTempAPB3ENR;
	tRCC_APB4ENR sTempAPB4ENR;
	tRCC_AHB1ENR sTempAHB1ENR;
	tRCC_AHB2ENR sTempAHB2ENR;
	tRCC_AHB3ENR sTempAHB3ENR;
	tRCC_AHB4ENR sTempAHB4ENR;
	switch(sBusName) {
	case APB1L_BUS:
	  sTempAPB1LENR.APB1LENR = this -> m_pAPB1LENR -> APB1LENR;
	  if(sNewState == ENABLE)
	    sTempAPB1LENR.APB1LENR |= sPeripheral;
	  else
	    sTempAPB1LENR.APB1LENR &= ~((uint32_t) sPeripheral);
	  this -> m_pAPB1LENR -> APB1LENR = sTempAPB1LENR.APB1LENR;
	  break;

	case APB1H_BUS:
	  sTempAPB1HENR.APB1HENR = this -> m_pAPB1HENR -> APB1HENR;
	  if(sNewState == ENABLE)
	    sTempAPB1HENR.APB1HENR |= sPeripheral;
	  else
	    sTempAPB1HENR.APB1HENR &= ~((uint32_t) sPeripheral);
	  this -> m_pAPB1HENR -> APB1HENR = sTempAPB1HENR.APB1HENR;
	  break;

	case APB2_BUS:
	  sTempAPB2ENR.APB2ENR = this -> m_pAPB2ENR -> APB2ENR;
	  if(sNewState == ENABLE)
	    sTempAPB2ENR.APB2ENR |= sPeripheral;
	  else
	    sTempAPB2ENR.APB2ENR &= ~((uint32_t) sPeripheral);
	  this -> m_pAPB2ENR -> APB2ENR = sTempAPB2ENR.APB2ENR;
	  break;

	case APB3_BUS:
	  sTempAPB3ENR.APB3ENR = this -> m_pAPB3ENR -> APB3ENR;
	  if(sNewState == ENABLE)
	    sTempAPB3ENR.APB3ENR |= sPeripheral;
	  else
	    sTempAPB3ENR.APB3ENR &= ~((uint32_t) sPeripheral);
	  this -> m_pAPB3ENR -> APB3ENR = sTempAPB3ENR.APB3ENR;
	  break;

	case APB4_BUS:
	  sTempAPB4ENR.APB4ENR = this -> m_pAPB4ENR -> APB4ENR;
	  if(sNewState == ENABLE)
	    sTempAPB4ENR.APB4ENR |= sPeripheral;
	  else
	    sTempAPB4ENR.APB4ENR &= ~((uint32_t) sPeripheral);
	  this -> m_pAPB4ENR -> APB4ENR = sTempAPB4ENR.APB4ENR;
	  break;

	case AHB1_BUS:
	  sTempAHB1ENR.AHB1ENR = this -> m_pAHB1ENR -> AHB1ENR;
	  if(sNewState == ENABLE)
	    sTempAHB1ENR.AHB1ENR |= sPeripheral;
	  else
	    sTempAHB1ENR.AHB1ENR &= ~((uint32_t) sPeripheral);
	  this -> m_pAHB1ENR -> AHB1ENR = sTempAHB1ENR.AHB1ENR;
	  break;

	case AHB2_BUS:
	  sTempAHB2ENR.AHB2ENR = this -> m_pAHB2ENR -> AHB2ENR;
	  if(sNewState == ENABLE)
	    sTempAHB2ENR.AHB2ENR |= sPeripheral;
	  else
	    sTempAHB2ENR.AHB2ENR &= ~((uint32_t) sPeripheral);
	  this -> m_pAHB2ENR -> AHB2ENR = sTempAHB2ENR.AHB2ENR;
	  break;

	case AHB3_BUS:
	  sTempAHB3ENR.AHB3ENR = this -> m_pAHB3ENR -> AHB3ENR;
	  if(sNewState == ENABLE)
	    sTempAHB3ENR.AHB3ENR |= sPeripheral;
	  else
	    sTempAHB3ENR.AHB3ENR &= ~((uint32_t) sPeripheral);
	  this -> m_pAHB3ENR -> AHB3ENR = sTempAHB3ENR.AHB3ENR;
	  break;

	case AHB4_BUS:
	  sTempAHB4ENR.AHB4ENR = this -> m_pAHB4ENR -> AHB4ENR;
	  if(sNewState == ENABLE)
	    sTempAHB4ENR.AHB4ENR |= sPeripheral;
	  else
	    sTempAHB4ENR.AHB4ENR &= ~((uint32_t) sPeripheral);
	  this -> m_pAHB4ENR -> AHB4ENR = sTempAHB4ENR.AHB4ENR;
	  break;
	}
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool RCC::setPeripheralResetState(const tBusNames &sBusName,        \
                                      const tResetBits &sPeripheral,    \
                                      const tFunctionalState &sNewState)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_RCC_BUS_NAME(sBusName));
	assert_param(IS_FUNCTIONAL_STATE(sNewState));
	tRCC_APB1LRSTR sTempAPB1LRSTR;
	tRCC_APB1HRSTR sTempAPB1HRSTR;
	tRCC_APB2RSTR sTempAPB2RSTR;
	tRCC_APB3RSTR sTempAPB3RSTR;
	tRCC_APB4RSTR sTempAPB4RSTR;
	tRCC_AHB1RSTR sTempAHB1RSTR;
	tRCC_AHB2RSTR sTempAHB2RSTR;
	tRCC_AHB3RSTR sTempAHB3RSTR;
	tRCC_AHB4RSTR sTempAHB4RSTR;
	switch(sBusName) {
	case APB1L_BUS:
	  sTempAPB1LRSTR.APB1LRSTR = this -> m_pAPB1LRSTR -> APB1LRSTR;
	  if(sNewState == ENABLE)
	    sTempAPB1LRSTR.APB1LRSTR |= sPeripheral;
	  else
	    sTempAPB1LRSTR.APB1LRSTR &= ~((uint32_t) sPeripheral);
	  this -> m_pAPB1LRSTR -> APB1LRSTR = sTempAPB1LRSTR.APB1LRSTR;
	  break;

	case APB1H_BUS:
	  sTempAPB1HRSTR.APB1HRSTR = this -> m_pAPB1HRSTR -> APB1HRSTR;
	  if(sNewState == ENABLE)
	    sTempAPB1HRSTR.APB1HRSTR |= sPeripheral;
	  else
	    sTempAPB1HRSTR.APB1HRSTR &= ~((uint32_t) sPeripheral);
	  this -> m_pAPB1HRSTR -> APB1HRSTR = sTempAPB1HRSTR.APB1HRSTR;
	  break;

	case APB2_BUS:
	  sTempAPB2RSTR.APB2RSTR = this -> m_pAPB2RSTR -> APB2RSTR;
	  if(sNewState == ENABLE)
	    sTempAPB2RSTR.APB2RSTR |= sPeripheral;
	  else
	    sTempAPB2RSTR.APB2RSTR &= ~((uint32_t) sPeripheral);
	  this -> m_pAPB2RSTR -> APB2RSTR = sTempAPB2RSTR.APB2RSTR;
	  break;

	case APB3_BUS:
	  sTempAPB3RSTR.APB3RSTR = this -> m_pAPB3RSTR -> APB3RSTR;
	  if(sNewState == ENABLE)
	    sTempAPB3RSTR.APB3RSTR |= sPeripheral;
	  else
	    sTempAPB3RSTR.APB3RSTR &= ~((uint32_t) sPeripheral);
	  this -> m_pAPB3RSTR -> APB3RSTR = sTempAPB3RSTR.APB3RSTR;
	  break;

	case APB4_BUS:
	  sTempAPB4RSTR.APB4RSTR = this -> m_pAPB4RSTR -> APB4RSTR;
	  if(sNewState == ENABLE)
	    sTempAPB4RSTR.APB4RSTR |= sPeripheral;
	  else
	    sTempAPB4RSTR.APB4RSTR &= ~((uint32_t) sPeripheral);
	  this -> m_pAPB4RSTR -> APB4RSTR = sTempAPB4RSTR.APB4RSTR;
	  break;

	case AHB1_BUS:
	  sTempAHB1RSTR.AHB1RSTR = this -> m_pAHB1RSTR -> AHB1RSTR;
	  if(sNewState == ENABLE)
	    sTempAHB1RSTR.AHB1RSTR |= sPeripheral;
	  else
	    sTempAHB1RSTR.AHB1RSTR &= ~((uint32_t) sPeripheral);
	  this -> m_pAHB1RSTR -> AHB1RSTR = sTempAHB1RSTR.AHB1RSTR;
	  break;

	case AHB2_BUS:
	  sTempAHB2RSTR.AHB2RSTR = this -> m_pAHB2RSTR -> AHB2RSTR;
	  if(sNewState == ENABLE)
	    sTempAHB2RSTR.AHB2RSTR |= sPeripheral;
	  else
	    sTempAHB2RSTR.AHB2RSTR &= ~((uint32_t) sPeripheral);
	  this -> m_pAHB2RSTR -> AHB2RSTR = sTempAHB2RSTR.AHB2RSTR;
	  break;

	case AHB3_BUS:
	  sTempAHB3RSTR.AHB3RSTR = this -> m_pAHB3RSTR -> AHB3RSTR;
	  if(sNewState == ENABLE)
	    sTempAHB3RSTR.AHB3RSTR |= sPeripheral;
	  else
	    sTempAHB3RSTR.AHB3RSTR &= ~((uint32_t) sPeripheral);
	  this -> m_pAHB3RSTR -> AHB3RSTR = sTempAHB3RSTR.AHB3RSTR;
	  break;

	case AHB4_BUS:
	  sTempAHB4RSTR.AHB4RSTR = this -> m_pAHB4RSTR -> AHB4RSTR;
	  if(sNewState == ENABLE)
	    sTempAHB4RSTR.AHB4RSTR |= sPeripheral;
	  else
	    sTempAHB4RSTR.AHB4RSTR &= ~((uint32_t) sPeripheral);
	  this -> m_pAHB4RSTR -> AHB4RSTR = sTempAHB4RSTR.AHB4RSTR;
	  break;
	}
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool RCC::setBackupDomainResetState(const tFunctionalState &sNewState)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_FUNCTIONAL_STATE(sNewState));
	tRCC_BDCR sTempBDCR;
	sTempBDCR.BDCR = this -> m_pBDCR -> BDCR;
	sTempBDCR.BDRST = sNewState;
	this -> m_pBDCR -> BDCR = sTempBDCR.BDCR;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool RCC::setRTCClockSource(const tSourceClocks &sSource)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_RCC_RTC_CLOCK_SOURCE_NAME(sSource));
	tRCC_BDCR sTempBDCR;
	sTempBDCR.BDCR = this -> m_pBDCR -> BDCR;
	switch(sSource) {
	case NO_CLOCK:
	  sTempBDCR.RTCSEL = 0b00;
	  bReturnValue = true;
	  break;

	case LSE_CLOCK:
	  sTempBDCR.RTCSEL = 0b01;
	  bReturnValue = true;
	  break;

	case LSI_CLOCK:
	  sTempBDCR.RTCSEL = 0b10;
	  bReturnValue = true;
	  break;

	case HSE_CLOCK:
	  sTempBDCR.RTCSEL = 0b11;
	  bReturnValue = true;
	  break;

	default:
	  ;
	  break;
	}
	this -> m_pBDCR -> BDCR = sTempBDCR.BDCR;
      }
      return bReturnValue;
    }

    bool RCC::setRTCClockState(const tFunctionalState &sNewState)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_FUNCTIONAL_STATE(sNewState));
	tRCC_BDCR sTempBDCR;
	sTempBDCR.BDCR = this -> m_pBDCR -> BDCR;
	sTempBDCR.RTCEN = sNewState;
	this -> m_pBDCR -> BDCR = sTempBDCR.BDCR;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool RCC::setUSBOTG1ClockSource(const tUSBOTG1ClockSources &sSource)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_USB_CLOCK_SOURCE(sSource));
	tRCC_D2CCIP2R sTempD2CCIP2R;
	//
	sTempD2CCIP2R.D2CCIP2R = this -> m_pD2CCIP2R -> D2CCIP2R;
	sTempD2CCIP2R.USBSEL = sSource;
	this -> m_pD2CCIP2R -> D2CCIP2R = sTempD2CCIP2R.D2CCIP2R;
	bReturnValue = true;
      }
      return bReturnValue;
    }

  }

#ifdef __cplusplus
}
#endif

// end of stm32h7xx_rcc.cpp file.
