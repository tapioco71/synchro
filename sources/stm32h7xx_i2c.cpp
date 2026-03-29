//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32f4xx_i2c.cpp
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

#include "stm32h7xx_i2c.hpp"

// Globals.
extern uint32_t nLocalTime;
extern LOG::log< LOG_QUEUE_DEPTH > sSystemLogs;

//
extern void HardFault_Handler(void);

namespace I2C {

  I2C::I2C(const tI2CDevices &sI2C)
  {
    std::array< uint32_t, 6 > sBases = { 0UL, I2C1, I2C2, I2C3, I2C4, I2C5 };
    //
    if(sI2C < sBases.size())
      setBase(sBases[ sI2C ]);
    if(getBase()) {
      this -> m_pCR1 = reinterpret_cast< tI2C_CR1 * >((*this)[ I2C_CR1 ]);
      this -> m_pCR2 = reinterpret_cast< tI2C_CR2 * >((*this)[ I2C_CR2 ]);
      this -> m_pOAR1 = reinterpret_cast< tI2C_OAR1 * >((*this)[ I2C_OAR1 ]);
      this -> m_pOAR2 = reinterpret_cast< tI2C_OAR2 * >((*this)[ I2C_OAR2 ]);
      this -> m_pTIMINGR = reinterpret_cast< tI2C_TIMINGR * >((*this)[ I2C_TIMINGR ]);
      this -> m_pTIMEOUTR = reinterpret_cast< tI2C_TIMEOUTR * >((*this)[ I2C_TIMEOUTR ]);
      this -> m_pISR = reinterpret_cast< tI2C_ISR * >((*this)[ I2C_ISR ]);
      this -> m_pICR = reinterpret_cast< tI2C_ICR * >((*this)[ I2C_ICR ]);
      this -> m_pPECR = reinterpret_cast< tI2C_PECR * >((*this)[ I2C_PECR ]);
      this -> m_pRXDR = reinterpret_cast< tI2C_RXDR * >((*this)[ I2C_RXDR ]);
      this -> m_pTXDR = reinterpret_cast< tI2C_TXDR * >((*this)[ I2C_TXDR ]);
    } else {
      this -> m_pCR1 = nullptr;
      this -> m_pCR2 = nullptr;
      this -> m_pOAR1 = nullptr;
      this -> m_pOAR2 = nullptr;
      this -> m_pTIMINGR = nullptr;
      this -> m_pTIMEOUTR = nullptr;
      this -> m_pISR = nullptr;
      this -> m_pICR = nullptr;
      this -> m_pPECR = nullptr;
      this -> m_pRXDR = nullptr;
      this -> m_pTXDR = nullptr;
    }
  }

  I2C::I2C(const I2C &sI2C)
  {
    *this = sI2C;
  }

  I2C::~I2C(void)
  {
    this -> m_pCR1 = nullptr;
    this -> m_pCR2 = nullptr;
    this -> m_pOAR1 = nullptr;
    this -> m_pOAR2 = nullptr;
    this -> m_pTIMINGR = nullptr;
    this -> m_pTIMEOUTR = nullptr;
    this -> m_pISR = nullptr;
    this -> m_pICR = nullptr;
    this -> m_pPECR = nullptr;
    this -> m_pRXDR = nullptr;
    this -> m_pTXDR = nullptr;
  }

  I2C &I2C::operator=(const I2C &sI2C)
  {
    this -> m_pCR1 = sI2C.m_pCR1;
    this -> m_pCR2 = sI2C.m_pCR2;
    this -> m_pOAR1 = sI2C.m_pOAR1;
    this -> m_pOAR2 = sI2C.m_pOAR2;
    this -> m_pTIMINGR = sI2C.m_pTIMINGR;
    this -> m_pTIMEOUTR = sI2C.m_pTIMEOUTR;
    this -> m_pISR = sI2C.m_pISR;
    this -> m_pICR = sI2C.m_pICR;
    this -> m_pPECR = sI2C.m_pPECR;
    this -> m_pRXDR = sI2C.m_pRXDR;
    this -> m_pTXDR = sI2C.m_pTXDR;
    return *this;
  }

  tI2C_CR1 *I2C::getCR1(void)
  {
    tI2C_CR1 *pReturnValue = nullptr;
    //
    if(this -> getBase())
      pReturnValue = this -> m_pCR1;
    return pReturnValue;
  }

  tI2C_CR2 *I2C::getCR2(void)
  {
    tI2C_CR2 *pReturnValue = nullptr;
    //
    if(this -> getBase())
      pReturnValue = this -> m_pCR2;
    return pReturnValue;
  }

  tI2C_OAR1 *I2C::getOAR1(void)
  {
    tI2C_OAR1 *pReturnValue = nullptr;
    //
    if(this -> getBase())
      pReturnValue = this -> m_pOAR1;
    return pReturnValue;
  }

  tI2C_OAR2 *I2C::getOAR2(void)
  {
    tI2C_OAR2 *pReturnValue = nullptr;
    //
    if(this -> getBase())
      pReturnValue = this -> m_pOAR2;
    return pReturnValue;
  }

  tI2C_TIMINGR *I2C::getTIMINGR(void)
  {
    tI2C_TIMINGR *pReturnValue = nullptr;
    //
    if(this -> getBase())
      pReturnValue = this -> m_pTIMINGR;
    return pReturnValue;
  }

  tI2C_TIMEOUTR *I2C::getTIMEOUTR(void)
  {
    tI2C_TIMEOUTR *pReturnValue = nullptr;
    //
    if(this -> getBase())
      pReturnValue = this -> m_pTIMEOUTR;
    return pReturnValue;
  }

  tI2C_ISR *I2C::getISR(void)
  {
    tI2C_ISR *pReturnValue = nullptr;
    //
    if(this -> getBase())
      pReturnValue = this -> m_pISR;
    return pReturnValue;
  }

  tI2C_ICR *I2C::getICR(void)
  {
    tI2C_ICR *pReturnValue = nullptr;
    //
    if(this -> getBase())
      pReturnValue = this -> m_pICR;
    return pReturnValue;
  }

  tI2C_PECR *I2C::getPECR(void)
  {
    tI2C_PECR *pReturnValue = nullptr;
    //
    if(this -> getBase())
      pReturnValue = this -> m_pPECR;
    return pReturnValue;
  }

  tI2C_RXDR *I2C::getRXDR(void)
  {
    tI2C_RXDR *pReturnValue = nullptr;
    //
    if(this -> getBase())
      pReturnValue = this -> m_pRXDR;
    return pReturnValue;
  }

  tI2C_TXDR *I2C::getTXDR(void)
  {
    tI2C_TXDR *pReturnValue = nullptr;
    //
    if(this -> getBase())
      pReturnValue = this -> m_pTXDR;
    return pReturnValue;
  }

  bool I2C::init(const tI2CModes &sMode,	\
		 ...)
  {
    bool bReturnValue = false;
    va_list ap;
    tI2C_CR1 sTempCR1;
    tI2C_TIMINGR sTempTIMINGR;
    tI2C_OAR1 sTempOAR1;
    tI2C_OAR2 sTempOAR2;
    //
    if(this -> getBase()) {
      sTempCR1.CR1 = this -> getCR1() -> CR1;
      sTempCR1.PE = 0;
      this -> getCR1() -> CR1 = sTempCR1.CR1;
      va_start(ap, sMode);
      switch(sMode) {
      case I2C_MASTER_TRANSMITTER:
      case I2C_MASTER_RECEIVER:
	{
	  tFunctionalState sAnalogNoiseFilterStatus;
	  tDigitalNoiseFilterCapabilities sDigitalNoiseFilterCapability;
	  uint8_t nSCLLowPeriod;
	  uint8_t nSCLHighPeriod;
	  uint8_t nDataHoldTime;
	  uint8_t nDataSetupTime;
	  uint8_t nPrescaler;
	  tBoolean sClockStretchingDisable;
	  //
	  sAnalogNoiseFilterStatus = (tFunctionalState) va_arg(ap, int);
	  sDigitalNoiseFilterCapability = (tDigitalNoiseFilterCapabilities) va_arg(ap, int);
	  nSCLLowPeriod = (uint8_t) va_arg(ap, int);
	  nSCLHighPeriod = (uint8_t) va_arg(ap, int);
	  nDataHoldTime = (uint8_t) va_arg(ap, int);
	  nDataSetupTime = (uint8_t) va_arg(ap, int);
	  nPrescaler = (uint8_t) va_arg(ap, int);
	  sClockStretchingDisable = (tBoolean) va_arg(ap, int);
	  sTempCR1.CR1 = this -> getCR1() -> CR1;
	  sTempCR1.PE = 0;
	  sTempCR1.ANFOFF = sAnalogNoiseFilterStatus;
	  sTempCR1.DNF = sDigitalNoiseFilterCapability;
	  this -> getCR1() -> CR1 = sTempCR1.CR1;
	  sTempTIMINGR.TIMINGR = this -> getTIMINGR() -> TIMINGR;
	  sTempTIMINGR.SCLL = nSCLLowPeriod;
	  sTempTIMINGR.SCLH = nSCLHighPeriod;
	  sTempTIMINGR.SDADEL = nDataHoldTime;
	  sTempTIMINGR.SCLDEL = nDataSetupTime;
	  sTempTIMINGR.PRESC = nPrescaler;
	  this -> getTIMINGR() -> TIMINGR = sTempTIMINGR.TIMINGR;
	  sTempCR1.CR1 = this -> getCR1() -> CR1;
	  sTempCR1.NOSTRETCH = sClockStretchingDisable;
	  this -> getCR1() -> CR1 = sTempCR1.CR1;
	  this -> getTIMINGR() -> TIMINGR = sTempTIMINGR.TIMINGR;
	  break;
	}

      case I2C_SLAVE_TRANSMITTER:
      case I2C_SLAVE_RECEIVER:
	{
	  tFunctionalState sSlaveByteControl;
	  uint16_t nInterfaceOwnSlaveAddress;
	  tOwnAddressModes sOwnAddress1Mode;
	  tFunctionalState sOwnAddress1State;
	  uint8_t nInterfaceAddress;
	  uint8_t nOwnAddress2Mask;
	  tFunctionalState sOwnAddress2State;
	  tFunctionalState sGeneralCallState;
	  //
	  sSlaveByteControl = (tFunctionalState) va_arg(ap, int);
	  nInterfaceOwnSlaveAddress = (uint16_t) va_arg(ap, int);
	  sOwnAddress1Mode = (tOwnAddressModes) va_arg(ap, int);
	  sOwnAddress1State = (tFunctionalState) va_arg(ap, int);
	  nInterfaceAddress = (uint8_t) va_arg(ap, int);
	  nOwnAddress2Mask = (uint8_t) va_arg(ap, int);
	  sOwnAddress2State = (tFunctionalState) va_arg(ap, int);
	  sGeneralCallState = (tFunctionalState) va_arg(ap, int);
	  sTempOAR1.OAR1 = this -> getOAR1() -> OAR1;
	  sTempOAR1.OA1EN = 0;
	  this -> getOAR1() -> OAR1 = sTempOAR1.OAR1;
	  sTempOAR2.OAR2 = this -> getOAR2() -> OAR2;
	  sTempOAR2.OA2EN = 0;
	  this -> getOAR2() -> OAR2 = sTempOAR2.OAR2;
	  sTempOAR1.OAR1 = this -> getOAR1() -> OAR1;
	  sTempOAR1.OA1 = nInterfaceOwnSlaveAddress;
	  sTempOAR1.OA1MODE = sOwnAddress1Mode;
	  sTempOAR1.OA1EN = sOwnAddress1State;
	  this -> getOAR1() -> OAR1 = sTempOAR1.OAR1;
	  sTempOAR2.OAR2 = this -> getOAR2() -> OAR2;
	  sTempOAR2.OA2 = nInterfaceAddress;
	  sTempOAR2.OA2MSK = nOwnAddress2Mask;
	  sTempOAR2.OA2EN = sOwnAddress2State;
	  this -> getOAR2() -> OAR2 = sTempOAR2.OAR2;
	  sTempCR1.CR1 = this -> getCR1() -> CR1;
	  sTempCR1.SBC = sSlaveByteControl;
	  this -> getCR1() -> CR1 = sTempCR1.CR1;
	  sTempCR1.CR1 = this -> getCR1() -> CR1;
	  sTempCR1.GCEN = sGeneralCallState;
	  this -> getCR1() -> CR1 = sTempCR1.CR1;
	  break;
	}
      }
      va_end(ap);
      sTempCR1.CR1 = this -> getCR1() -> CR1;
      sTempCR1.PE = 1;
      this -> getCR1() -> CR1 = sTempCR1.CR1;
      bReturnValue = true;
    }
    return bReturnValue;
  }

  bool I2C::reset(void)
  {
    bool bReturnValue = false;
    tI2C_CR1 sTempCR1;
    //
    if(this -> getBase()) {
      sTempCR1.CR1 = this -> getCR1() -> CR1;
      sTempCR1.PE = 0;
      this -> getCR1() -> CR1 = sTempCR1.CR1;
      bReturnValue = true;
    }
    return bReturnValue;
  }

  bool I2C::start(void)
  {
    bool bReturnValue = false;
    tI2C_CR2 sTempCR2;
    //
    if(this -> getBase()) {
      sTempCR2.CR2 = this -> getCR2() -> CR2;
      sTempCR2.START = 1;
      this -> getCR2() -> CR2 = sTempCR2.CR2;
      bReturnValue = true;
    }
    return bReturnValue;
  }

  bool I2C::stop(void)
  {
    bool bReturnValue = false;
    tI2C_CR2 sTempCR2;
    //
    if(this -> getBase()) {
      sTempCR2.CR2 = this -> getCR2() -> CR2;
      sTempCR2.STOP = 1;
      this -> getCR2() -> CR2 = sTempCR2.CR2;
      bReturnValue = true;
    }
    return bReturnValue;
  }

  bool I2C::nack(void)
  {
    bool bReturnValue = false;
    tI2C_CR2 sTempCR2;
    //
    if(this -> getBase()) {
      sTempCR2.CR2 = this -> getCR2() -> CR2;
      sTempCR2.NACK = 1;
      this -> getCR2() -> CR2 = sTempCR2.CR2;
      bReturnValue = true;
    }
    return bReturnValue;
  }

}

// end of stm32fxx_i2c.cpp file.
