//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_tim.cpp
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

#include "stm32h7xx_tim.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  // Globals.
  extern uint32_t nLocalTime;
  extern LOG::log< LOG_QUEUE_DEPTH > sSystemLogs;

  //
  extern void HardFault_Handler(void);

  namespace TIM {

    tTimersTable sTimersTable( {
        { TIM1, ADVANCED_CONTROL_TIMER },
        { TIM2, GENERAL_PURPOSE_TIMER_1 },
        { TIM3, GENERAL_PURPOSE_TIMER_1 },
        { TIM4, GENERAL_PURPOSE_TIMER_1 },
        { TIM5, GENERAL_PURPOSE_TIMER_1 },
        { TIM6, BASIC_TIMER },
        { TIM7, BASIC_TIMER },
        { TIM8, ADVANCED_CONTROL_TIMER },
        { TIM9, NOT_IMPLEMENTED_TIMER },
        { TIM10, NOT_IMPLEMENTED_TIMER },
        { TIM11, NOT_IMPLEMENTED_TIMER },
        { TIM12, GENERAL_PURPOSE_TIMER_2 },
        { TIM13, GENERAL_PURPOSE_TIMER_2 },
        { TIM14, GENERAL_PURPOSE_TIMER_2 },
        { TIM15, GENERAL_PURPOSE_TIMER_3 },
        { TIM16, GENERAL_PURPOSE_TIMER_3 },
        { TIM17, GENERAL_PURPOSE_TIMER_3 },
        { TIM18, NOT_IMPLEMENTED_TIMER },
        { TIM19, NOT_IMPLEMENTED_TIMER },
        { TIM20, NOT_IMPLEMENTED_TIMER },
        { TIM21, NOT_IMPLEMENTED_TIMER },
        { TIM22, NOT_IMPLEMENTED_TIMER },
        { TIM23, GENERAL_PURPOSE_TIMER_1 },
        { TIM24, GENERAL_PURPOSE_TIMER_1 }
      } );

    // TIM class.
    TIM::TIM()
    {
    }

    /*
    TIM::TIM(const uint32_t &nBase)
    {
      if(nBase != 0)
        setBase(nBase);
      else
        setBase(TIM6_BASE);
    }
    */

    TIM::TIM(const TIM &sTIM)
    {
      *this = sTIM;
    }

    TIM::~TIM()
    {
    }

    /*
    TIM &TIM::operator=(const TIM &sTIM)
    {
      this -> m_sName = sTIM.m_sName;
      return *this;
    }
    */

    tTimerTypes TIM::getTimerType(const tTimers &sTimer)
    {
      tTimerTypes sReturnValue = NOT_IMPLEMENTED_TIMER;
      //
      for(std::list<tTimersTableEntry>::iterator nI = sTimersTable.begin(); nI != sTimersTable.end(); nI++)
        if(nI -> m_sTimer == sTimer) {
          sReturnValue = nI -> m_sType;
          break;
        }
      return sReturnValue;
    }

    // Advanced control timer.

    // Basic timer.
    BTIM::BTIM(const uint32_t &nBase)
    {
      if(nBase != 0) {
	switch(nBase) {
	case TIM6_BASE:
	case TIM7_BASE:
	  setBase(nBase);
	  break;

	default:
	  throw(error("TIM::BTIM",	    \
		      "wrong timer type",   \
		      nullptr,		    \
		      ERROR_IO_DEVICE,    \
		      nLocalTime,         \
		      nullptr));
	  break;
	}
      } else
	this -> setBase(TIM6_BASE);
      if(this -> getBase()) {
	this -> m_pCR1 = reinterpret_cast<tTIM_CR1 *>((*this)[ TIM_CR1 ]);
	this -> m_pCR2 = reinterpret_cast<tTIM_CR2 *>((*this)[ TIM_CR2 ]);
	this -> m_pDIER = reinterpret_cast<tTIM_DIER *>((*this)[ TIM_DIER ]);
	this -> m_pSR = reinterpret_cast<tTIM_SR *>((*this)[ TIM_SR ]);
	this -> m_pEGR = reinterpret_cast<tTIM_EGR *>((*this)[ TIM_EGR ]);
	this -> m_pCNT = reinterpret_cast<tTIM_CNT *>((*this)[ TIM_CNT ]);
	this -> m_pPSC = reinterpret_cast<tTIM_PSC *>((*this)[ TIM_PSC ]);
	this -> m_pARR = reinterpret_cast<tTIM_ARR *>((*this)[ TIM_ARR ]);
      } else {
	this -> m_pCR1 = nullptr;
	this -> m_pCR2 = nullptr;
	this -> m_pDIER = nullptr;
	this -> m_pSR = nullptr;
	this -> m_pEGR = nullptr;
	this -> m_pCNT = nullptr;
	this -> m_pPSC = nullptr;
	this -> m_pARR = nullptr;
      }
    }

    BTIM &BTIM::operator=(const BTIM &sTIM)
    {
      this -> m_pCR1 = sTIM.m_pCR1;
      this -> m_pCR2 = sTIM.m_pCR2;
      this -> m_pDIER = sTIM.m_pDIER;
      this -> m_pSR = sTIM.m_pSR;
      this -> m_pEGR = sTIM.m_pEGR;
      this -> m_pCNT = sTIM.m_pCNT;
      this -> m_pPSC = sTIM.m_pPSC;
      this -> m_pARR = sTIM.m_pARR;
      return *this;
    }

    __IO tTIM_CR1 *BTIM::getCR1(void)
    {
      tTIM_CR1 *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pCR1;
      }
      return pReturnValue;
    }

    __IO tTIM_CR2 *BTIM::getCR2(void)
    {
      tTIM_CR2 *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pCR2;
      }
      return pReturnValue;
    }

    __IO tTIM_DIER *BTIM::getDIER(void)
    {
      tTIM_DIER *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pDIER;
      }
      return pReturnValue;
    }

    __IO tTIM_SR *BTIM::getSR(void)
    {
      tTIM_SR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pSR;
      }
      return pReturnValue;
    }

    __IO tTIM_EGR *BTIM::getEGR(void)
    {
      tTIM_EGR *pReturnValue = nullptr;
      //
      if(this -> getBase())
	pReturnValue = this -> m_pEGR;
      return pReturnValue;
    }

    __IO tTIM_CNT *BTIM::getCNT(void)
    {
      tTIM_CNT *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pCNT;
      }
      return pReturnValue;
    }

    __IO tTIM_PSC *BTIM::getPSC(void)
    {
      tTIM_PSC *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pPSC;
      }
      return pReturnValue;
    }

    __IO tTIM_ARR *BTIM::getARR(void)
    {
      tTIM_ARR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pARR;
      }
      return pReturnValue;
    }

    bool BTIM::init(const tFunctionalState &sUpdateDisable,             \
                    const tFunctionalState &sUpdateRequestSource,       \
                    const tFunctionalState &sOnePulseMode,              \
                    const tFunctionalState &sAutoReloadPreloadEnable,   \
                    const tFunctionalState &sUIFRemapping,              \
                    const tMasterModeSelections &sMasterModeSelection,  \
                    const tFunctionalState &sUpdateInterruptEnable,     \
                    const tFunctionalState &sUpdateDMARequestEnable,    \
                    const tFunctionalState &sUpdateGeneration,          \
                    const uint16_t &nCounterValue,                      \
                    const uint16_t &nPrescalerValue,                    \
                    const uint16_t &nAutoreloadValue)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	tTIM_CR1 sTempCR1;
	tTIM_CR2 sTempCR2;
	tTIM_DIER sTempDIER;
	tTIM_EGR sTempEGR;
	tTIM_CNT sTempCNT;
	tTIM_PSC sTempPSC;
	tTIM_ARR sTempARR;
	//
	sTempCR1.CR1 = this -> m_pCR1 -> CR1;
	sTempCR2.CR2 = this -> m_pCR2 -> CR2;
	sTempDIER.DIER = this -> m_pDIER -> DIER;
	sTempEGR.EGR = this -> m_pEGR -> EGR;
	sTempCNT.CNT = this -> m_pCNT -> CNT;
	sTempPSC.PSC = this -> m_pPSC -> PSC;
	sTempARR.ARR = this -> m_pARR -> ARR;
	//
	sTempCR1.UDIS = !sUpdateDisable;
	sTempCR1.URS = sUpdateRequestSource;
	sTempCR1.OPM = sOnePulseMode;
	sTempCR1.ARPE = sAutoReloadPreloadEnable;
	sTempCR1.UIFREMAP = sUIFRemapping;
	sTempCR2.MMS = sMasterModeSelection;
	sTempDIER.UIE = sUpdateInterruptEnable;
	sTempDIER.UDE = sUpdateDMARequestEnable;
	sTempEGR.UG = sUpdateGeneration;
	sTempCNT.CNT = nCounterValue;
	sTempPSC.PSC = nPrescalerValue;
	sTempARR.ARR = nAutoreloadValue;
	//
	this -> m_pARR -> ARR = sTempARR.ARR;
	this -> m_pPSC -> PSC = sTempPSC.PSC;
	this -> m_pCNT -> CNTR = sTempCNT.CNTR;
	this -> m_pEGR -> EGR = sTempEGR.EGR;
	this -> m_pDIER -> DIER = sTempDIER.DIER;
	this -> m_pCR2 -> CR2 = sTempCR2.CR2;
	this -> m_pCR1 -> CR1 = sTempCR1.CR1;
	this -> m_pSR -> SR = 0;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool BTIM::deInit(void)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool BTIM::setState(const tFunctionalState &sNewState)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_FUNCTIONAL_STATE(sNewState));
	tTIM_CR1 sTempCR1;
	sTempCR1.CR1 = this -> m_pCR1 -> CR1;
	sTempCR1.CEN = sNewState;
	this -> m_pCR1 -> CR1 = sTempCR1.CR1;
	bReturnValue = true;
      }
      return bReturnValue;
    }

  }

#ifdef __cplusplus
}
#endif

// end of stm32h7xx_tim.cpp file.
