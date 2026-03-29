//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_flash.cpp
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

#include "stm32h7xx_flash.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  // Globals.
  extern uint32_t nLocalTime;
  extern LOG::log< LOG_QUEUE_DEPTH > sSystemLogs;

  extern void HardFault_Handler(void);

  namespace FLASH {

    FLASH::FLASH(const uint32_t &nBase)
    {
      if (nBase != 0)
	setBase(nBase);
      else
	setBase(FLASH_BASE);
      //
      if(getBase()) {
	this -> m_pACR = reinterpret_cast<tFLASH_ACR *>((*this)[ FLASH_ACR ]);
	this -> m_pKEYR = reinterpret_cast<tFLASH_KEYR *>((*this)[ FLASH_KEYR ]);
	this -> m_pOPTKEYR = reinterpret_cast<tFLASH_OPTKEYR *>((*this)[ FLASH_OPTKEYR ]);
	this -> m_pCR = reinterpret_cast<tFLASH_CR *>((*this)[FLASH_CR ]);
	this -> m_pSR = reinterpret_cast<tFLASH_SR *>((*this)[ FLASH_SR ]);
	this -> m_pCCR = reinterpret_cast<tFLASH_CCR *>((*this)[ FLASH_CCR ]);
	this -> m_pOPTCR = reinterpret_cast<tFLASH_OPTCR *>((*this)[ FLASH_OPTCR ]);
	this -> m_pOPTSR_CUR = reinterpret_cast<tFLASH_OPTSR_CUR *>((*this)[ FLASH_OPTSR_CUR ]);
	this -> m_pOPTSR_PRG = reinterpret_cast<tFLASH_OPTSR_PRG *>((*this)[ FLASH_OPTSR_PRG ]);
	this -> m_pOPTCCR = reinterpret_cast<tFLASH_OPTCCR *>((*this)[ FLASH_OPTCCR ]);
	this -> m_pPRAR_CUR = reinterpret_cast<tFLASH_PRAR_CUR *>((*this)[ FLASH_PRAR_CUR ]);
	this -> m_pPRAR_PRG = reinterpret_cast<tFLASH_PRAR_PRG *>((*this)[ FLASH_PRAR_PRG ]);
	this -> m_pSCAR_CUR = reinterpret_cast<tFLASH_SCAR_CUR *>((*this)[ FLASH_SCAR_CUR ]);
	this -> m_pSCAR_PRG = reinterpret_cast<tFLASH_SCAR_PRG *>((*this)[ FLASH_SCAR_PRG ]);
	this -> m_pWPSN_CUR = reinterpret_cast<tFLASH_WPSN_CUR *>((*this)[ FLASH_WPSN_CUR ]);
	this -> m_pWPSN_PRG = reinterpret_cast<tFLASH_WPSN_PRG *>((*this)[ FLASH_WPSN_PRG ]);
	this -> m_pBOOT_CUR = reinterpret_cast<tFLASH_BOOT_CUR *>((*this)[ FLASH_BOOT_CUR ]);
	this -> m_pBOOT_PRG = reinterpret_cast<tFLASH_BOOT_PRG *>((*this)[ FLASH_BOOT_PRG ]);
	this -> m_pCRCCR = reinterpret_cast<tFLASH_CRCCR *>((*this)[ FLASH_CRCCR ]);
	this -> m_pCRCSADDR = reinterpret_cast<tFLASH_CRCSADDR *>((*this)[ FLASH_CRCSADDR ]);
	this -> m_pCRCEADDR = reinterpret_cast<tFLASH_CRCEADDR *>((*this)[ FLASH_CRCEADDR ]);
	this -> m_pCRCDATAR = reinterpret_cast<tFLASH_CRCDATAR *>((*this)[ FLASH_CRCDATAR ]);
	this -> m_pECC_FAR = reinterpret_cast<tFLASH_ECC_FAR *>((*this)[ FLASH_ECC_FAR ]);
	this -> m_pOPTSR2_CUR = reinterpret_cast<tFLASH_OPTSR2_CUR *>((*this)[ FLASH_OPTSR2_CUR ]);
	this -> m_pOPTSR2_PRG = reinterpret_cast<tFLASH_OPTSR2_PRG *>((*this)[ FLASH_OPTSR2_PRG ]);
      } else {
	this -> m_pACR = nullptr;
	this -> m_pKEYR = nullptr;
	this -> m_pOPTKEYR = nullptr;
	this -> m_pCR = nullptr;
	this -> m_pSR = nullptr;
	this -> m_pCCR = nullptr;
	this -> m_pOPTCR = nullptr;
	this -> m_pOPTSR_CUR = nullptr;
	this -> m_pOPTSR_PRG = nullptr;
	this -> m_pOPTCCR = nullptr;
	this -> m_pPRAR_CUR = nullptr;
	this -> m_pPRAR_PRG = nullptr;
	this -> m_pSCAR_CUR = nullptr;
	this -> m_pSCAR_PRG = nullptr;
	this -> m_pWPSN_CUR = nullptr;
	this -> m_pWPSN_PRG = nullptr;
	this -> m_pBOOT_CUR = nullptr;
	this -> m_pBOOT_PRG = nullptr;
	this -> m_pCRCCR = nullptr;
	this -> m_pCRCSADDR = nullptr;
	this -> m_pCRCEADDR = nullptr;
	this -> m_pCRCDATAR = nullptr;
	this -> m_pECC_FAR = nullptr;
	this -> m_pOPTSR2_CUR = nullptr;
	this -> m_pOPTSR2_PRG = nullptr;
      }
    }

    FLASH::FLASH(const FLASH &sFLASH)
    {
      *this = sFLASH;
    }

    FLASH::~FLASH()
    {
    }

    FLASH &FLASH::operator=(const FLASH &sFLASH)
    {
      this -> m_pACR = sFLASH.m_pACR;
      this -> m_pKEYR = sFLASH.m_pKEYR;
      this -> m_pOPTKEYR = sFLASH.m_pOPTKEYR;
      this -> m_pCR = sFLASH.m_pCR;
      this -> m_pSR = sFLASH.m_pSR;
      this -> m_pCCR = sFLASH.m_pCCR;
      this -> m_pOPTCR = sFLASH.m_pOPTCR;
      this -> m_pOPTSR_CUR = sFLASH.m_pOPTSR_CUR;
      this -> m_pOPTSR_PRG = sFLASH.m_pOPTSR_PRG;
      this -> m_pOPTCCR = sFLASH.m_pOPTCCR;
      this -> m_pPRAR_CUR = sFLASH.m_pPRAR_CUR;
      this -> m_pPRAR_PRG = sFLASH.m_pPRAR_PRG;
      this -> m_pSCAR_CUR = sFLASH.m_pSCAR_CUR;
      this -> m_pSCAR_PRG = sFLASH.m_pSCAR_PRG;
      this -> m_pWPSN_CUR = sFLASH.m_pWPSN_CUR;
      this -> m_pWPSN_PRG = sFLASH.m_pWPSN_PRG;
      this -> m_pBOOT_CUR = sFLASH.m_pBOOT_CUR;
      this -> m_pBOOT_PRG = sFLASH.m_pBOOT_PRG;
      this -> m_pCRCCR = sFLASH.m_pCRCCR;
      this -> m_pCRCSADDR = sFLASH.m_pCRCSADDR;
      this -> m_pCRCEADDR = sFLASH.m_pCRCEADDR;
      this -> m_pCRCDATAR = sFLASH.m_pCRCDATAR;
      this -> m_pECC_FAR = sFLASH.m_pECC_FAR;
      this -> m_pOPTSR2_CUR = sFLASH.m_pOPTSR2_CUR;
      this -> m_pOPTSR2_PRG = sFLASH.m_pOPTSR2_PRG;
      return *this;
    }

    tFLASH_ACR *FLASH::getACR(void)
    {
      tFLASH_ACR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pACR;
      }
      return pReturnValue;
    }

    tFLASH_KEYR *FLASH::getKEYR(void)
    {
      tFLASH_KEYR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pKEYR;
      }
      return pReturnValue;
    }

    tFLASH_OPTKEYR *FLASH::getOPTKEYR(void)
    {
      tFLASH_OPTKEYR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pOPTKEYR;
      }
      return pReturnValue;
    }

    tFLASH_CR *FLASH::getCR(void)
    {
      tFLASH_CR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pCR;
      }
      return pReturnValue;
    }

    tFLASH_SR *FLASH::getSR(void)
    {
      tFLASH_SR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pSR;
      }
      return pReturnValue;
    }

    tFLASH_CCR *FLASH::getCCR(void)
    {
      tFLASH_CCR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pCCR;
      }
      return pReturnValue;
    }

    tFLASH_OPTCR *FLASH::getOPTCR(void)
    {
      tFLASH_OPTCR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pOPTCR;
      }
      return pReturnValue;
    }

    tFLASH_OPTSR_CUR *FLASH::getOPTSR_CUR(void)
    {
      tFLASH_OPTSR_CUR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pOPTSR_CUR;
      }
      return pReturnValue;
    }

    tFLASH_OPTCCR *FLASH::getOPTCCR(void)
    {
      tFLASH_OPTCCR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pOPTCCR;
      }
      return pReturnValue;
    }

    tFLASH_PRAR_CUR *FLASH::getPRAR_CUR(void)
    {
      tFLASH_PRAR_CUR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pPRAR_CUR;
      }
      return pReturnValue;
    }

    tFLASH_PRAR_PRG *FLASH::getPRAR_PRG(void)
    {
      tFLASH_PRAR_PRG *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pPRAR_PRG;
      }
      return pReturnValue;
    }

    tFLASH_SCAR_CUR *FLASH::getSCAR_CUR(void)
    {
      tFLASH_SCAR_CUR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pSCAR_CUR;
      }
      return pReturnValue;
    }

    tFLASH_SCAR_PRG *FLASH::getSCAR_PRG(void)
    {
      tFLASH_SCAR_PRG *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pSCAR_PRG;
      }
      return pReturnValue;
    }

    tFLASH_WPSN_CUR *FLASH::getWPSN_CUR(void)
    {
      tFLASH_WPSN_CUR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pWPSN_CUR;
      }
      return pReturnValue;
    }

    tFLASH_WPSN_PRG *FLASH::getWPSN_PRG(void)
    {
      tFLASH_WPSN_PRG *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pWPSN_PRG;
      }
      return pReturnValue;
    }

    tFLASH_BOOT_CUR *FLASH::getBOOT_CUR(void)
    {
      tFLASH_BOOT_CUR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pBOOT_CUR;
      }
      return pReturnValue;
    }

    tFLASH_BOOT_PRG *FLASH::getBOOT_PRG(void)
    {
      tFLASH_BOOT_PRG *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pBOOT_PRG;
      }
      return pReturnValue;
    }

    tFLASH_CRCCR *FLASH::getCRCCR(void)
    {
      tFLASH_CRCCR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pCRCCR;
      }
      return pReturnValue;
    }

    tFLASH_CRCSADDR *FLASH::getCRCSADDR(void)
    {
      tFLASH_CRCSADDR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pCRCSADDR;
      }
      return pReturnValue;
    }

    tFLASH_CRCEADDR *FLASH::getCRCEADDR(void)
    {
      tFLASH_CRCEADDR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pCRCEADDR;
      }
      return pReturnValue;
    }

    tFLASH_CRCDATAR *FLASH::getCRCDATAR(void)
    {
      tFLASH_CRCDATAR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pCRCDATAR;
      }
      return pReturnValue;
    }

    tFLASH_ECC_FAR *FLASH::getECC_FAR(void)
    {
      tFLASH_ECC_FAR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pECC_FAR;
      }
      return pReturnValue;
    }

    tFLASH_OPTSR2_CUR *FLASH::getOPTSR2_CUR(void)
    {
      tFLASH_OPTSR2_CUR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pOPTSR2_CUR;
      }
      return pReturnValue;
    }

    tFLASH_OPTSR2_PRG *FLASH::getOPTSR2_PRG(void)
    {
      tFLASH_OPTSR2_PRG *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pOPTSR2_PRG;
      }
      return pReturnValue;
    }

    bool FLASH::init(void)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
	;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool FLASH::deInit(void)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
	;
      }
      return bReturnValue;
    }

    bool FLASH::setConfig(const tWaitStates &sWaitState, \
			  const tProgrammingDelays &sProgrammingDelay)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
	assert_param(IS_FLASH_WAIT_STATE(sWaitState));
	assert_param(IS_FLASH_PROGRAMMING_DELAY(sProgrammingDelay));
	tFLASH_ACR sTempACR;
	sTempACR.ACR = this -> m_pACR -> ACR;
	sTempACR.LATENCY = sWaitState;
	sTempACR.WRHIGHFREQ = sProgrammingDelay;
	this -> m_pACR -> ACR = sTempACR.ACR;
	do {
	  sTempACR.ACR = this -> m_pACR -> ACR;
	} while(sTempACR.LATENCY != sWaitState);
	bReturnValue = true;
      }
      return bReturnValue;
    }


    bool FLASH::setWaitStates(const tWaitStates &sWaitState)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
	assert_param(IS_FLASH_WAIT_STATE(sWaitState));
	tFLASH_ACR sTempACR;
	sTempACR.ACR = this -> m_pACR -> ACR;
	sTempACR.LATENCY = sWaitState;
	this -> m_pACR -> ACR = sTempACR.ACR;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool FLASH::setProgrammingDelay(const tProgrammingDelays &sProgrammingDelay)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
	assert_param(IS_FLASH_PROGRAMMING_DELAY(sProgrammingDelay));
	tFLASH_ACR sTempACR;
	sTempACR.ACR = this -> m_pACR -> ACR;
	sTempACR.WRHIGHFREQ = sProgrammingDelay;
	this -> m_pACR -> ACR = sTempACR.ACR;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool FLASH::setCPUBoostMode(const tFunctionalState &sCPUBoostMode)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
	assert_param(IS_FUNCTIONAL_STATE(sCPUBoostMode));
	tFLASH_OPTSR2_PRG sTempOPTSR2_PRG;
	sTempOPTSR2_PRG.CPUFREQ_BOOST = sCPUBoostMode;
	this -> m_pOPTSR2_PRG -> OPTSR2_PRG = sTempOPTSR2_PRG.OPTSR2_PRG;
	bReturnValue = true;
      }
      return bReturnValue;
    }

  }

#ifdef __cplusplus
}
#endif

// end of stm32h7xx_flash.cpp file.
