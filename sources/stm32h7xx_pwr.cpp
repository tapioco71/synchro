//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_pwr.cpp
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

#include "stm32h7xx_pwr.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  // Globals.
  extern uint32_t nLocalTime;
  extern LOG::log< LOG_QUEUE_DEPTH > sSystemLogs;

  //
  extern void HardFault_Handler(void);

  namespace PWR {

    PWR::PWR(const uint32_t &nBase)
    {
      if(nBase != 0)
	this -> setBase(nBase);
      else
	this -> setBase(PWR_BASE);
      if(this -> getBase()) {
	this -> m_pCR1 = reinterpret_cast< tPWR_CR1 * >((*this)[ PWR_CR1 ]);
	this -> m_pCSR1 = reinterpret_cast< tPWR_CSR1 * >((*this)[ PWR_CSR1 ]);
	this -> m_pCR2 = reinterpret_cast< tPWR_CR2 * >((*this)[ PWR_CR2 ]);
	this -> m_pCR3 = reinterpret_cast< tPWR_CR3 * >((*this)[ PWR_CR3 ]);
	this -> m_pCPUCR = reinterpret_cast< tPWR_CPUCR * >((*this)[ PWR_CPUCR ]);
	this -> m_pD3CR = reinterpret_cast< tPWR_D3CR * >((*this)[ PWR_D3CR ]);
	this -> m_pWKUPCR = reinterpret_cast< tPWR_WKUPCR * >((*this)[ PWR_WKUPCR ]);
	this -> m_pWKUPFR = reinterpret_cast< tPWR_WKUPFR * >((*this)[ PWR_WKUPFR ]);
	this -> m_pWKUPEPR = reinterpret_cast< tPWR_WKUPEPR * >((*this)[ PWR_WKUPEPR ]);
      } else {
	this -> m_pCR1 = nullptr;
	this -> m_pCSR1 = nullptr;
	this -> m_pCR2 = nullptr;
	this -> m_pCR3 = nullptr;
	this -> m_pCPUCR = nullptr;
	this -> m_pD3CR = nullptr;
	this -> m_pWKUPCR = nullptr;
	this -> m_pWKUPFR = nullptr;
	this -> m_pWKUPEPR = nullptr;
      }
    }

    PWR::PWR(const PWR &sPWR)
    {
      *this = sPWR;
    }

    PWR &PWR::operator=(const PWR &sPWR)
    {
      this -> m_pCR1 = sPWR.m_pCR1;
      this -> m_pCSR1 = sPWR.m_pCSR1;
      this -> m_pCR2 = sPWR.m_pCR2;
      this -> m_pCR3 = sPWR.m_pCR3;
      this -> m_pCPUCR = sPWR.m_pCPUCR;
      this -> m_pD3CR = sPWR.m_pD3CR;
      this -> m_pWKUPCR = sPWR.m_pWKUPCR;
      this -> m_pWKUPFR = sPWR.m_pWKUPFR;
      this -> m_pWKUPEPR = sPWR.m_pWKUPEPR;
      return *this;
    }

    PWR::~PWR()
    {
      this -> m_pCR1 = nullptr;
      this -> m_pCSR1 = nullptr;
      this -> m_pCR2 = nullptr;
      this -> m_pCR3 = nullptr;
      this -> m_pCPUCR = nullptr;
      this -> m_pD3CR = nullptr;
      this -> m_pWKUPCR = nullptr;
      this -> m_pWKUPFR = nullptr;
      this -> m_pWKUPEPR = nullptr;
    }

    tPWR_CR1 *PWR::getCR1(void)
    {
      tPWR_CR1 *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pCR1;
      }
      return pReturnValue;
    }

    tPWR_CSR1 *PWR::getCSR1(void)
    {
      tPWR_CSR1 *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pCSR1;
      }
      return pReturnValue;
    }

    tPWR_CR2 *PWR::getCR2(void)
    {
      tPWR_CR2 *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pCR2;
      }
      return pReturnValue;
    }

    tPWR_CR3 *PWR::getCR3(void)
    {
      tPWR_CR3 *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pCR3;
      }
      return pReturnValue;
    }

    tPWR_CPUCR *PWR::getCPUCR(void)
    {
      tPWR_CPUCR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pCPUCR;
      }
      return pReturnValue;
    }

    tPWR_D3CR *PWR::getD3CR(void)
    {
      tPWR_D3CR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pD3CR;
      }
      return pReturnValue;
    }

    tPWR_WKUPCR *PWR::getWKUPCR(void)
    {
      tPWR_WKUPCR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pWKUPCR;
      }
      return pReturnValue;
    }

    tPWR_WKUPFR *PWR::getWKUPFR(void)
    {
      tPWR_WKUPFR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pWKUPFR;
      }
      return pReturnValue;
    }

    tPWR_WKUPEPR *PWR::getWKUPEPR(void)
    {
      tPWR_WKUPEPR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pWKUPEPR;
      }
      return pReturnValue;
    }

    bool PWR::init(void)
    {
      bool bReturnValue;
      //
      if(this -> getBase()) {
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool PWR::deInit(void)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool PWR::setLowDropOutRegulatorState(const tFunctionalState &sNewState)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_FUNCTIONAL_STATE(sNewState));
	tPWR_CR3 sTempCR3;
	sTempCR3.CR3 = this -> m_pCR3 -> CR3;
	sTempCR3.LDOEN = sNewState;
	this -> m_pCR3 -> CR3 = sTempCR3.CR3;
	bReturnValue = true;
      }
      return bReturnValue;

    }

    bool PWR::setStepDownConverterState(const tFunctionalState &sNewState)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_FUNCTIONAL_STATE(sNewState));
	tPWR_CR3 sTempCR3;
	sTempCR3.CR3 = this -> m_pCR3 -> CR3;
	sTempCR3.SDEN = sNewState;
	this -> m_pCR3 -> CR3 = sTempCR3.CR3;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool PWR::setStepDownConverterVoltage(const tStepDownVoltageLevels &sVoltageLevel)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_PWR_STEP_DOWN_VOLTAGE_LEVEL(sVoltageLevel));
	tPWR_CR3 sTempCR3;
	sTempCR3.CR3 = this -> m_pCR3 -> CR3;
	sTempCR3.SDLEVEL = sVoltageLevel;
	this -> m_pCR3 -> CR3 = sTempCR3.CR3;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool PWR::setStopModeVoltageScaling(const tSystemStopModeVoltageScalingSelections &sScaling)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_PWR_STOP_MODE_VOLTAGE_SCALING_SELECTION(sScaling));
	tPWR_CR1 sTempCR1;
	sTempCR1.CR1 = this -> m_pCR1 -> CR1;
	sTempCR1.SVOS = sScaling;
	this -> m_pCR1 -> CR1 = sTempCR1.CR1;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool PWR::setSupplyConfiguration(const tSupplyConfigurations &sSupplyConfiguration, ...)
    {
      bool bReturnValue = false;
      tPWR_CR3 sTempCR3;
      //
      if(this -> getBase()) {
	switch(sSupplyConfiguration) {
	case PWR_DEFAULT_CONFIGURATION_SUPPLY:
	  sTempCR3.CR3 = this -> m_pCR3 -> CR3;
	  sTempCR3.SDLEVEL = 0;
	  sTempCR3.SDEXTHP = 0;
	  sTempCR3.SDEN = 1;
	  sTempCR3.LDOEN = 1;
	  sTempCR3.BYPASS = 0;
	  this -> m_pCR3 -> CR3 = sTempCR3.CR3;
	  break;

	case PWR_LDO_SUPPLY:
	  sTempCR3.CR3 = this -> m_pCR3 -> CR3;
	  sTempCR3.SDEN = 0;
	  sTempCR3.LDOEN = 1;
	  sTempCR3.BYPASS = 0;
	  this -> m_pCR3 -> CR3 = sTempCR3.CR3;
	  break;

	case PWR_DIRECT_SMPS_SUPPLY:
	  sTempCR3.CR3 = this -> m_pCR3 -> CR3;
	  sTempCR3.SDEXTHP = 0;
	  sTempCR3.BYPASS = 0;
	  sTempCR3.SDEN = 1;
	  sTempCR3.LDOEN = 0;
	  this -> m_pCR3 -> CR3 = sTempCR3.CR3;
	  bReturnValue = true;
	  break;

	case PWR_SMPS_LDO_SUPPLY:
	  {
	    va_list ap;
	    tStepDownVoltageLevels sStepDownVoltageLevel;
	    //
	    va_start(ap, sSupplyConfiguration);
	    sStepDownVoltageLevel = (tStepDownVoltageLevels) va_arg(ap, int);
	    va_end(ap);
	    sTempCR3.CR3 = this -> m_pCR3 -> CR3;
	    sTempCR3.SDLEVEL = sStepDownVoltageLevel;
	    sTempCR3.SDEXTHP = 0;
	    sTempCR3.SDEN = 1;
	    sTempCR3.LDOEN = 1;
	    sTempCR3.BYPASS = 0;
	    this -> m_pCR3 -> CR3 = sTempCR3.CR3;
	    bReturnValue = true;
	    break;
	  }

	case PWR_SMPS_EXTERNAL_LDO_SUPPLY:
	  {
	    va_list ap;
	    tStepDownVoltageLevels sStepDownVoltageLevel;
	    //
	    va_start(ap, sSupplyConfiguration);
	    sStepDownVoltageLevel = (tStepDownVoltageLevels) va_arg(ap, int);
	    va_end(ap);
	    sTempCR3.CR3 = this -> m_pCR3 -> CR3;
	    sTempCR3.SDLEVEL = sStepDownVoltageLevel;
	    sTempCR3.SDEXTHP = 1;
	    sTempCR3.SDEN = 1;
	    sTempCR3.LDOEN = 1;
	    sTempCR3.BYPASS = 0;
	    this -> m_pCR3 -> CR3 = sTempCR3.CR3;
	    bReturnValue = true;
	    break;
	  }

	case PWR_EXTERNAL_SMPS_EXTERNAL_LDO_SUPPLY:
	  {
	    va_list ap;
	    tStepDownVoltageLevels sStepDownVoltageLevel;
	    //
	    va_start(ap, sSupplyConfiguration);
	    sStepDownVoltageLevel = (tStepDownVoltageLevels) va_arg(ap, int);
	    va_end(ap);
	    sTempCR3.CR3 = this -> m_pCR3 -> CR3;
	    sTempCR3.SDLEVEL = sStepDownVoltageLevel;
	    sTempCR3.SDEXTHP = 1;
	    sTempCR3.SDEN = 1;
	    sTempCR3.LDOEN = 0;
	    sTempCR3.BYPASS = 1;
	    this -> m_pCR3 -> CR3 = sTempCR3.CR3;
	    bReturnValue = true;
	    break;
	  }

	case PWR_LDO_BYPASS:
	  sTempCR3.CR3 = this -> m_pCR3 -> CR3;
	  sTempCR3.SDEN = 0;
	  sTempCR3.LDOEN = 0;
	  sTempCR3.BYPASS = 1;
	  this -> m_pCR3 -> CR3 = sTempCR3.CR3;
	  bReturnValue = true;
	  break;
	}
      }
      return bReturnValue;
    }

    bool PWR::setPerformanceModeVoltageScaling(const tPerformanceModeVoltageScalingSelections &sSelection)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_PWR_PERFORMANCE_MODE_VOLTAGE_SCALING_SELECTION(sSelection));
	tPWR_D3CR sTempD3CR;
	sTempD3CR.D3CR = this -> m_pD3CR -> D3CR;
	sTempD3CR.VOS = sSelection;
	this -> m_pD3CR -> D3CR = sTempD3CR.D3CR;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool PWR::areVoltagesReady(void)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	tPWR_CSR1 sTempCSR1;
	sTempCSR1.CSR1 = this -> m_pCSR1 -> CSR1;
	bReturnValue = (sTempCSR1.ACTVOSRDY == 1);
      }
      return bReturnValue;
    }

    bool PWR::isVcoreVoltageReady(void)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	tPWR_D3CR sTempD3CR;
	sTempD3CR.D3CR = this -> m_pD3CR -> D3CR;
	bReturnValue = (sTempD3CR.VOSRDY == 1);
      }
      return bReturnValue;
    }

    bool PWR::isVOSApplied(void)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	tPWR_CSR1 sTempCSR1;
	tPWR_D3CR sTempD3CR;
	sTempCSR1.CSR1 = this -> m_pCSR1 -> CSR1;
	sTempD3CR.D3CR = this -> m_pD3CR -> D3CR;
	bReturnValue = (sTempCSR1.ACTVOS == sTempD3CR.VOS);
      }
      return bReturnValue;
    }

    bool PWR::isUSB33SupplyReady(void)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase())
	bReturnValue = (this -> m_pCR3 -> USB33RDY == 1);
      return bReturnValue;
    }

    bool PWR::setBackupDomainAccessState(const tFunctionalState &sNewState)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	tPWR_CR1 sTempCR1;
	sTempCR1.CR1 = this -> m_pCR1 -> CR1;
	sTempCR1.DBP = sNewState;
	this -> m_pCR1 -> CR1 = sTempCR1.CR1;
      }
      return bReturnValue;
    }

    bool PWR::setUSBRegulatorState(const tFunctionalState &sNewState)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	this -> m_pCR3 -> USBREGEN = (uint32_t) sNewState;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool PWR::setUSBVoltageDetectorState(const tFunctionalState &sNewState)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	this -> m_pCR3 -> USB33DEN = (uint32_t) sNewState;
	bReturnValue = true;
      }
      return bReturnValue;
    }

  }

#ifdef __cplusplus
}
#endif

// end of stm32h7xx_pwr.cpp file.
