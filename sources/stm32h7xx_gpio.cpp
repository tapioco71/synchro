//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_gpio.cpp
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

#include "stm32h7xx_gpio.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  // Globals
  extern uint32_t nLocalTime;
  extern LOG::log< LOG_QUEUE_DEPTH > sSystemLogs;

  //
  extern void HardFault_Handler(void);

  namespace GPIO {

    GPIO::GPIO(const uint8_t &portName)
    {
      int nCount = -1;
      //
      if ((portName >= 'a') && (portName <= 'k'))
        nCount = portName - 'a';
      else if ((portName >= 'A') && (portName <= 'K'))
        nCount = portName - 'A';
      if (nCount >= 0) {
        setBase(AHB4BUS_BASE + 0x0400 * nCount);
        m_nName = tolower(portName);
      } else {
        setBase(0);
        m_nName = 0;
      }
      if(getBase()) {
	this -> m_pMODER = reinterpret_cast<tGPIO_MODER *>((*this)[ GPIO_MODER ]);
	this -> m_pOTYPER = reinterpret_cast<tGPIO_OTYPER *>((*this)[ GPIO_OTYPER ]);
	this -> m_pOSPEEDR = reinterpret_cast<tGPIO_OSPEEDR *>((*this)[ GPIO_OSPEEDR ]);
	this -> m_pPUPDR = reinterpret_cast<tGPIO_PUPDR *>((*this)[ GPIO_PUPDR ]);
	this -> m_pIDR = reinterpret_cast<tGPIO_IDR *>((*this)[ GPIO_IDR ]);
	this -> m_pODR = reinterpret_cast<tGPIO_ODR *>((*this)[ GPIO_ODR ]);
	this -> m_pBSRR = reinterpret_cast<tGPIO_BSRR *>((*this)[ GPIO_BSRR ]);
	this -> m_pLCKR = reinterpret_cast<tGPIO_LCKR *>((*this)[ GPIO_LCKR ]);
	this -> m_pAFRL = reinterpret_cast<tGPIO_AFRL *>((*this)[ GPIO_AFRL ]);
	this -> m_pAFRH = reinterpret_cast<tGPIO_AFRH *>((*this)[ GPIO_AFRH ]);
      } else {
	this -> m_pMODER = nullptr;
	this -> m_pOTYPER = nullptr;
	this -> m_pOSPEEDR = nullptr;
	this -> m_pPUPDR = nullptr;
	this -> m_pIDR = nullptr;
	this -> m_pODR = nullptr;
	this -> m_pBSRR = nullptr;
	this -> m_pLCKR = nullptr;
	this -> m_pAFRL = nullptr;
	this -> m_pAFRH = nullptr;
      }
    }

    GPIO::GPIO(const GPIO &sGPIO)
    {
      *this = sGPIO;
    }

    GPIO::~GPIO()
    {
    }

    GPIO &GPIO::operator=(const GPIO &sGPIO)
    {
      this -> m_nName = sGPIO.m_nName;
      this -> m_pMODER = sGPIO.m_pMODER;
      this -> m_pOTYPER = sGPIO.m_pOTYPER;
      this -> m_pOSPEEDR = sGPIO.m_pOSPEEDR;
      this -> m_pPUPDR = sGPIO.m_pPUPDR;
      this -> m_pIDR = sGPIO.m_pIDR;
      this -> m_pODR = sGPIO.m_pODR;
      this -> m_pBSRR = sGPIO.m_pBSRR;
      this -> m_pLCKR = sGPIO.m_pLCKR;
      this -> m_pAFRL = sGPIO.m_pAFRL;
      this -> m_pAFRH = sGPIO.m_pAFRH;
      return *this;
    }

    __IO tGPIO_MODER *GPIO::getMODER(void)
    {
      tGPIO_MODER *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pMODER;
      }
      return pReturnValue;
    }

    __IO tGPIO_OTYPER *GPIO::getOTYPER(void)
    {
      tGPIO_OTYPER *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pOTYPER;
      }
      return pReturnValue;
    }

    __IO tGPIO_OSPEEDR *GPIO::getOSPEEDR(void)
    {
      tGPIO_OSPEEDR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pOSPEEDR;
      }
      return pReturnValue;
    }

    __IO tGPIO_PUPDR *GPIO::getPUPDR(void)
    {
      tGPIO_PUPDR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pPUPDR;
      }
      return pReturnValue;
    }

    __IO tGPIO_IDR *GPIO::getIDR(void)
    {
      tGPIO_IDR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pIDR;
      }
      return pReturnValue;
    }

    __IO tGPIO_ODR *GPIO::getODR(void)
    {
      tGPIO_ODR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pODR;
      }
      return pReturnValue;
    }

    __IO tGPIO_BSRR *GPIO::getBSRR(void)
    {
      tGPIO_BSRR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pBSRR;
      }
      return pReturnValue;
    }

    __IO tGPIO_LCKR *GPIO::getLCKR(void)
    {
      tGPIO_LCKR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pLCKR;
      }
      return pReturnValue;
    }

    __IO tGPIO_AFRL *GPIO::getAFRL(void)
    {
      tGPIO_AFRL *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pAFRL;
      }
      return pReturnValue;
    }

    __IO tGPIO_AFRH *GPIO::getAFRH(void)
    {
      tGPIO_AFRH *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pAFRH;
      }
      return pReturnValue;
    }

    bool GPIO::init(const tPortNames &sPort, \
		    const tPortModes &sMode, \
		    ...)
    {
      bool bReturnValue = false;
      va_list aplist;
      tPullupModes sPullupMode;
      tSpeedModes sSpeedMode;
      tOutputTypes sOutputMode;
      tAlternateFunctions sAlternateFunction;
      tPortNames sLockConfiguration = GPIO_PORT_NONE;
      tGPIO_MODER sTempMODER;
      tGPIO_PUPDR sTempPUPDR;
      tGPIO_OTYPER sTempOTYPER;
      tGPIO_AFRL sTempAFRL;
      tGPIO_AFRH sTempAFRH;
      tGPIO_OSPEEDR sTempOSPEEDR;
      //
      if(getBase()) {
	if(isConfigurationLocked())
	  getLockConfiguration(sLockConfiguration);
	switch(sMode) {
	case GPIO_INPUT_MODE:
	  if((sLockConfiguration & sPort) == GPIO_PORT_NONE) {
	    va_start(aplist, sMode);
	    sPullupMode = (tPullupModes) va_arg(aplist, int); // Get the push pull mode.
	    va_end(aplist);
	    sTempPUPDR.PUPDR = this -> m_pPUPDR -> PUPDR;
	    sTempMODER.MODER = this -> m_pMODER -> MODER;
	    for (uint16_t i = 0; i < 16; i++) {
	      if ((sPort & (1 << i)) != 0) {
		sTempPUPDR.PUPDR |= (sPullupMode << (i << 1));
		sTempMODER.MODER |= (sMode << (i << 1));
	      }
	    }
	    this -> m_pPUPDR -> PUPDR = sTempPUPDR.PUPDR;
	    this -> m_pMODER -> MODER = sTempMODER.MODER;
	    bReturnValue = true;
	  }
	  break;

	case GPIO_ANALOG_MODE:
	  if((sLockConfiguration & sPort) == GPIO_PORT_NONE) {
	    va_start(aplist, sMode);
	    sPullupMode = (tPullupModes) va_arg(aplist, int); // Get the push pull mode.
	    va_end(aplist);
	    sTempPUPDR.PUPDR = this -> m_pPUPDR -> PUPDR;
	    sTempMODER.MODER = this -> m_pMODER -> MODER;
	    for(uint16_t i = 0; i < 16; i++) {
	      if((sPort & (1 << i)) != 0) {
		sTempMODER.MODER |= (GPIO_ANALOG_MODE << (2 * i));
		sTempPUPDR.PUPDR |= (sPullupMode << (2 * i));
	      }
	    }
	    this -> m_pMODER -> MODER = sTempMODER.MODER;
	    this -> m_pPUPDR -> PUPDR = sTempPUPDR.PUPDR;
	    bReturnValue = true;
	  }
	  break;

	  case GPIO_GENERAL_PURPOSE_OUTPUT_MODE:
	    if((sLockConfiguration & sPort) == GPIO_PORT_NONE) {
	      va_start(aplist, sMode);
	      sOutputMode = (tOutputTypes) va_arg(aplist, int);
	      sPullupMode = (tPullupModes) va_arg(aplist, int);
	      sSpeedMode = (tSpeedModes) va_arg(aplist, int);
	      va_end(aplist);
	      sTempOTYPER.OTYPER = this -> m_pOTYPER -> OTYPER;
	      sTempOSPEEDR.OSPEEDR = this -> m_pOSPEEDR -> OSPEEDR;
	      sTempPUPDR.PUPDR = this -> m_pPUPDR -> PUPDR;
	      sTempMODER.MODER = this -> m_pMODER -> MODER;
	      for(uint16_t i = 0; i < 16; i++) {
		if(((1 << i) & sPort) != 0) {
		  sTempOTYPER.OTYPER &= ~((uint32_t) (1 << i));
		  sTempOTYPER.OTYPER |= (sOutputMode << i);
		  sTempOSPEEDR.OSPEEDR &= ~((uint32_t) (0b11 << (2 * i)));
		  sTempOSPEEDR.OSPEEDR |= (sSpeedMode << (2 * i));
		  sTempPUPDR.PUPDR &= ~((uint32_t) (0b11 << (2 * i)));
		  sTempPUPDR.PUPDR |= (sPullupMode << (2 * i));
		  sTempMODER.MODER &= ~((uint32_t) (0b11 << (2 * i)));
		  sTempMODER.MODER |= (sMode << (2 * i));
		}
	      }
	      this -> m_pOTYPER -> OTYPER = sTempOTYPER.OTYPER;
	      this -> m_pOSPEEDR -> OSPEEDR = sTempOSPEEDR.OSPEEDR;
	      this -> m_pPUPDR -> PUPDR = sTempPUPDR.PUPDR;
	      this -> m_pMODER -> MODER = sTempMODER.MODER;
	      bReturnValue = true;
	    }
	    break;

	case GPIO_ALTERNATE_FUNCTION_MODE:
	    if((sLockConfiguration & sPort) == GPIO_PORT_NONE) {
	      va_start(aplist, sMode);
	      sAlternateFunction = (tAlternateFunctions) va_arg(aplist, int);
	      sOutputMode = (tOutputTypes) va_arg(aplist, int);
	      sPullupMode = (tPullupModes) va_arg(aplist, int);
	      sSpeedMode = (tSpeedModes) va_arg(aplist, int);
	      va_end(aplist);
	      sTempAFRL.AFRL = this -> m_pAFRL -> AFRL;
	      sTempAFRH.AFRH = this -> m_pAFRH -> AFRH;
	      sTempOTYPER.OTYPER = this -> m_pOTYPER -> OTYPER;
	      sTempPUPDR.PUPDR = this -> m_pPUPDR -> PUPDR;
	      sTempMODER.MODER = this -> m_pMODER -> MODER;
	      sTempOSPEEDR.OSPEEDR = this -> m_pOSPEEDR -> OSPEEDR;
	      for(uint16_t i = 0; i < 16; i++) {
		if((sPort & (1 << i)) != 0) {
		  sTempOTYPER.OTYPER &= ~((uint32_t) (0b1 << i));
		  sTempOTYPER.OTYPER |= (sOutputMode << i);
		  sTempPUPDR.PUPDR &= ~((uint32_t) (0b11 << (2 * i)));
		  sTempPUPDR.PUPDR |= (sPullupMode << (2 * i));
		  sTempMODER.MODER &= ~((uint32_t) (0b11 << (2 * i)));
		  sTempMODER.MODER |= (sMode << (2 * i));
		  sTempOSPEEDR.OSPEEDR &= ~((uint32_t) (0b11 << (2 * i)));
		  sTempOSPEEDR.OSPEEDR |= (sSpeedMode << (2 * i));
		  if(i < 8) {
		    sTempAFRL.AFRL &= ~((uint32_t) (0b1111 << (4 * i)));
		    sTempAFRL.AFRL |= (sAlternateFunction << (4 * i));
		  } else {
		    sTempAFRH.AFRH &= ~((uint32_t) (0b1111 << (4 * i)));
		    sTempAFRH.AFRH |= (sAlternateFunction << (4 * (i - 8)));
		  }
		}
	      }
	      this -> m_pOSPEEDR -> OSPEEDR = sTempOSPEEDR.OSPEEDR;
	      this -> m_pOTYPER -> OTYPER = sTempOTYPER.OTYPER;
	      this -> m_pPUPDR -> PUPDR = sTempPUPDR.PUPDR;
	      this -> m_pMODER -> MODER = sTempMODER.MODER;
	      this -> m_pAFRL -> AFRL = sTempAFRL.AFRL;
	      this -> m_pAFRH -> AFRH = sTempAFRH.AFRH;
	      bReturnValue = true;
	    }
	    break;

	default:
	  ;
	  break;
	}
	bReturnValue = true;
      }
      return bReturnValue;
    }

    void GPIO::deInit(void)
    {
      ;
    }

    bool GPIO::getLockConfiguration(tPortNames &sPort)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
	tGPIO_LCKR sTempLCKR;
	sTempLCKR.LCKR = this -> m_pLCKR -> LCKR;
	sPort = (tPortNames) (sTempLCKR.LCKR & (uint32_t) GPIO_PORT_ALL);
      }
      return bReturnValue;
    }

    bool GPIO::setLockConfiguration(const tPortNames &sPort)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
	tGPIO_LCKR sTempLCKR;
	sTempLCKR.LCKR = this -> m_pLCKR -> LCKR;
	if(!isConfigurationLocked()) {
	  sTempLCKR.LCK = (uint16_t) sPort;
	  sTempLCKR.LCKK = 1;
	  this -> m_pLCKR -> LCKR = sTempLCKR.LCKR;
	  sTempLCKR.LCKK = 0;
	  this -> m_pLCKR -> LCKR = sTempLCKR.LCKR;
	  sTempLCKR.LCKK = 1;
	  this -> m_pLCKR -> LCKR = sTempLCKR.LCKR;
	  sTempLCKR.LCKR = this -> m_pLCKR -> LCKR;
	  bReturnValue = (sTempLCKR.LCKK == 1);
	}
      }
      return bReturnValue;
    }

    bool GPIO::isConfigurationLocked(void)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
	tGPIO_LCKR sTempLCKR;
	sTempLCKR.LCKR = this -> m_pLCKR -> LCKR;
	bReturnValue = (sTempLCKR.LCKK == 1);
      }
      return bReturnValue;
    }

    bool GPIO::setPort(const tPortNames &sPort, const tFlagStatus &sNewStatus)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
	assert_param(IS_GPIO_PORT_NAME(sPort));
	assert_param(IS_FLAG_STATUS(sNewStatus));
	tGPIO_BSRR sTempBSRR;
	sTempBSRR.BSRR = this -> m_pBSRR -> BSRR;
	for(uint8_t i = 0; i < 16; i++) {
	  if(((1 << i) & sPort) != 0) {
	    if(sNewStatus == SET)
	      sTempBSRR.BS |= (1 << i);
	    else
	      sTempBSRR.BR |= (1 << i);
	  }
	}
	this -> m_pBSRR -> BSRR = sTempBSRR.BSRR;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool GPIO::togglePort(const tPortNames &sPort)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
	assert_param(IS_GPIO_PORT_NAME(sPort));
	tGPIO_ODR sTempODR;
	sTempODR.ODR = this -> m_pODR -> ODR;
	sTempODR.ODR ^= (uint32_t) sPort;
	this -> m_pODR -> ODR = sTempODR.ODR;
      }
      return bReturnValue;
    }

  }

#ifdef __cplusplus
}
#endif

// end of stm32h7xx_gpio.cpp file.
