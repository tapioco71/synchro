//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_adc.cpp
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

#include "stm32h7xx_adc.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  // Globals.
  extern uint32_t nLocalTime;
  extern LOG::log< LOG_QUEUE_DEPTH > sSystemLogs;

  //
  extern void HardFault_Handler(void);

  namespace ADC {

    ADC::ADC(const uint32_t &nBase, const tADCRoles &sRole)
    {
      if(nBase != 0) {
	switch(sRole) {
	case ROLE_MASTER:
	  setBase(nBase + ADC_MASTER);
	  break;

	case ROLE_SLAVE:
	  setBase(nBase + ADC_SLAVE);
	  break;

	default:
	  setBase(0);
	  break;
	}
      }
      if(getBase()) {
	this -> m_pIER = reinterpret_cast<tADC_IER *>((*this)[ ADC_IER ]);
	this -> m_pSQR1 = reinterpret_cast<tADC_SQR1 *>((*this)[ ADC_SQR1 ]);
	this -> m_pSQR2 = reinterpret_cast<tADC_SQR2 *>((*this)[ ADC_SQR2 ]);
	this -> m_pSQR3 = reinterpret_cast<tADC_SQR3 *>((*this)[ ADC_SQR3 ]);
	this -> m_pSQR4 = reinterpret_cast<tADC_SQR4 *>((*this)[ ADC_SQR4 ]);
      } else {
	this -> m_pIER = nullptr;
	this -> m_pSQR1 = nullptr;
	this -> m_pSQR2 = nullptr;
	this -> m_pSQR3 = nullptr;
	this -> m_pSQR4 = nullptr;
      }
    }

    ADC::ADC(const ADC &sADC)
    {
      *this = sADC;
    }

    ADC::~ADC()
    {
    }

    ADC &ADC::operator=(const ADC &sADC)
    {
      this -> m_pIER = sADC.m_pIER;
      this -> m_pSQR1 = sADC.m_pSQR1;
      this -> m_pSQR2 = sADC.m_pSQR2;
      this -> m_pSQR3 = sADC.m_pSQR3;
      this -> m_pSQR4 = sADC.m_pSQR4;
      return *this;
    }

    tADC_IER *ADC::getIER(void)
    {
      tADC_IER *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pIER;
      }
      return pReturnValue;
    }

    tADC_SQR1 *ADC::getSQR1(void)
    {
      tADC_SQR1 *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pSQR1;
      }
      return pReturnValue;
    }

    tADC_SQR2 *ADC::getSQR2(void)
    {
      tADC_SQR2 *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pSQR2;
      }
      return pReturnValue;
    }

    tADC_SQR3 *ADC::getSQR3(void)
    {
      tADC_SQR3 *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pSQR3;
      }
      return pReturnValue;
    }

    tADC_SQR4 *ADC::getSQR4(void)
    {
      tADC_SQR4 *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pSQR4;
      }
      return pReturnValue;
    }

    // ADC1 and 2.
    ADC12::ADC12(const uint32_t &nBase, const tADCRoles &sRole) : ADC(nBase, sRole)
    {
      if(getBase()) {
	this -> m_pISR = reinterpret_cast<tADC12_ISR *>((*this)[ ADC_ISR ]);
	this -> m_pCR = reinterpret_cast<tADC12_CR *>((*this)[ ADC_CR ]);
	this -> m_pCFGR = reinterpret_cast<tADC12_CFGR *>((*this)[ ADC_CFGR ]);
	this -> m_pCFGR2 = reinterpret_cast<tADC12_CFGR2 *>((*this)[ ADC_CFGR2 ]);
	for(size_t i = 0; i < 2; i++)
	  this -> m_sSMPR[ i ] = reinterpret_cast< tADC12_SMPR * >((*this)[ ADC_SMPR1 + 0x04 * i ]);
	this -> m_pPCSEL = reinterpret_cast<tADC12_PCSEL *>((*this)[ ADC_PCSEL ]);
	this -> m_sLTR[ 0 ] = reinterpret_cast< tADC12_LTR * >((*this)[ ADC_LTR1 ]);
	this -> m_sHTR[ 0 ] = reinterpret_cast< tADC12_HTR * >((*this)[ ADC_HTR1 ]);
	this -> m_pDR = reinterpret_cast<tADC12_DR *>((*this)[ ADC_DR ]);
	this -> m_pJSQR = reinterpret_cast<tADC12_JSQR *>((*this)[ ADC_JSQR ]);
	for(size_t i = 0; i < 4; i++) {
	  this -> m_sOFR[ i ] = reinterpret_cast< tADC12_OFR * >((*this)[ ADC_OFR1 + 0x04 * i ]);
	  this -> m_sJDR[ i ] = reinterpret_cast< tADC12_JDR * >((*this)[ ADC_JDR1 + 0x04 * i ]);
	}
	for(size_t i = 0; i < 2; i++)
	  this -> m_sAWDCR[ i ] = reinterpret_cast< tADC12_AWDCR * >((*this)[ ADC_AWD2CR + 0x04 * i ]);
	for(size_t i = 1; i < 3; i++) {
	  this -> m_sLTR[ i ] = reinterpret_cast< tADC12_LTR * >((*this)[ ADC_LTR2 + 0x08 * (i - 1) ]);
	  this -> m_sHTR[ i ] = reinterpret_cast< tADC12_HTR * >((*this)[ ADC_HTR2 + 0x08 * (i - 1) ]);
	}
	this -> m_pDIFSEL = reinterpret_cast<tADC12_DIFSEL *>((*this)[ ADC_DIFSEL ]);
	this -> m_pCALFACT = reinterpret_cast<tADC12_CALFACT *>((*this)[ ADC_CALFACT ]);
	this -> m_pCALFACT2 = reinterpret_cast<tADC12_CALFACT2 *>((*this)[ ADC_CALFACT2 ]);
	this -> m_pCSR = reinterpret_cast<tADC12_CSR *>(ADC12_BASE + ADC_COMMON + ADC_CSR);
	this -> m_pCCR = reinterpret_cast<tADC12_CCR *>(ADC12_BASE + ADC_COMMON + ADC_CCR);
	this -> m_pCDR = reinterpret_cast<tADC12_CDR *>(ADC12_BASE + ADC_COMMON + ADC_CDR);
	this -> m_pCDR2 = reinterpret_cast<tADC12_CDR2 *>(ADC12_BASE + ADC_COMMON + ADC_CDR2);
      } else {
	this -> m_pISR = nullptr;
	this -> m_pCR = nullptr;
	this -> m_pCFGR = nullptr;
	this -> m_pCFGR2 = nullptr;
	for(size_t i = 0; i < 2; i++)
	  this -> m_sSMPR[ i ] = nullptr;
	this -> m_pPCSEL = nullptr;
	this -> m_sLTR[ 0 ] = nullptr;
	this -> m_sHTR[ 0 ] = nullptr;
	this -> m_pDR = nullptr;
	this -> m_pJSQR = nullptr;
	for(size_t i = 0; i < 4; i++) {
	  this -> m_sOFR[ i ] = nullptr;
	  this -> m_sJDR[ i ] = nullptr;
	}
	for(size_t i = 0; i < 2; i++)
	  this -> m_sAWDCR[ i ] = nullptr;
	for(size_t i = 1; i < 3; i++) {
	  this -> m_sLTR[ i ] = nullptr;
	  this -> m_sHTR[ i ] = nullptr;
	}
	this -> m_pDIFSEL = nullptr;
	this -> m_pCALFACT = nullptr;
	this -> m_pCALFACT2 = nullptr;
	this -> m_pCSR = nullptr;
	this -> m_pCCR = nullptr;
	this -> m_pCDR = nullptr;
	this -> m_pCDR2 = nullptr;
      }
    }

    ADC12::ADC12(const ADC12 &sADC)
    {
      *this = sADC;
    }

    ADC12 &ADC12::operator=(const ADC12 &sADC)
    {
      this -> ADC::operator=(sADC);
      this -> m_pISR = sADC.m_pISR;
      this -> m_pCR = sADC.m_pCR;
      this -> m_pCFGR = sADC.m_pCFGR;
      this -> m_pCFGR2 = sADC.m_pCFGR2;
      std::copy(std::begin(sADC.m_sSMPR), std::end(sADC.m_sSMPR), std::begin(this -> m_sSMPR));
      this -> m_pPCSEL = sADC.m_pPCSEL;
      this -> m_sLTR[ 0 ] = sADC.m_sLTR[ 0 ];
      this -> m_sHTR[ 0 ] = sADC.m_sHTR[ 0 ];
      this -> m_pDR = sADC.m_pDR;
      this -> m_pJSQR = sADC.m_pJSQR;
      std::copy(std::begin(sADC.m_sOFR), std::end(sADC.m_sOFR), std::begin(this -> m_sOFR));
      std::copy(std::begin(sADC.m_sJDR), std::end(sADC.m_sJDR), std::begin(this -> m_sJDR));
      std::copy(std::begin(sADC.m_sAWDCR), std::end(sADC.m_sAWDCR), std::begin(this -> m_sAWDCR));
      std::copy(std::begin(sADC.m_sLTR) + 1, std::end(sADC.m_sLTR), std::begin(this -> m_sLTR) + 1);
      std::copy(std::begin(sADC.m_sHTR) + 1, std::end(sADC.m_sHTR), std::begin(this -> m_sHTR) + 1);
      this -> m_pDIFSEL = sADC.m_pDIFSEL;
      this -> m_pCALFACT = sADC.m_pCALFACT;
      this -> m_pCALFACT2 = sADC.m_pCALFACT2;
      this -> m_pCSR = sADC.m_pCSR;
      this -> m_pCCR = sADC.m_pCCR;
      this -> m_pCDR = sADC.m_pCDR;
      this -> m_pCDR2 = sADC.m_pCDR2;
      return *this;
    }

    tADC12_ISR *ADC12::getISR(void)
    {
      tADC12_ISR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pISR;
      }
      return pReturnValue;
    }

    tADC12_CR *ADC12::getCR(void)
    {
      tADC12_CR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pCR;
      }
      return pReturnValue;
    }

    tADC12_CFGR *ADC12::getCFGR(void)
    {
      tADC12_CFGR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pCFGR;
      }
      return pReturnValue;
    }

    tADC12_CFGR2 *ADC12::getCFGR2(void)
    {
      tADC12_CFGR2 *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pCFGR2;
      }
      return pReturnValue;
    }

    tADC12_SMPR *ADC12::getSMPR(const size_t &nIndex)
    {
      tADC12_SMPR *pReturnValue = nullptr;
      //
      if(getBase())
	if(nIndex < this -> m_sSMPR.size())
	  pReturnValue = this -> m_sSMPR[ nIndex ];
      return pReturnValue;
    }

    std::array< tADC12_SMPR *, 2 > ADC12::getSMPRArray(void)
    {
      return this -> m_sSMPR;
    }

    tADC12_PCSEL *ADC12::getPCSEL(void)
    {
      tADC12_PCSEL *pReturnValue = nullptr;
      //
      if(getBase())
	pReturnValue = this -> m_pPCSEL;
      return pReturnValue;
    }

    tADC12_LTR *ADC12::getLTR(const size_t &nIndex)
    {
      tADC12_LTR *pReturnValue = nullptr;
      //
      if(getBase())
	if(nIndex < this -> m_sLTR.size())
	  pReturnValue = this -> m_sLTR[ nIndex ];
      return pReturnValue;
    }

    std::array< tADC12_LTR *, 3 > ADC12::getLTRArray(void)
    {
      return this -> m_sLTR;
    }

    tADC12_HTR *ADC12::getHTR(const size_t &nIndex)
    {
      tADC12_HTR *pReturnValue = nullptr;
      //
      if(getBase())
	if(nIndex < this -> m_sHTR.size())
	  pReturnValue = this -> m_sHTR[ nIndex ];
      return pReturnValue;
    }

    std::array< tADC12_HTR *, 3 > ADC12::getHTRArray(void)
    {
      return this -> m_sHTR;
    }

    tADC12_DR *ADC12::getDR(void)
    {
      tADC12_DR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pDR;
      }
      return pReturnValue;
    }

    tADC12_JSQR *ADC12::getJSQR(void)
    {
      tADC12_JSQR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pJSQR;
      }
      return pReturnValue;
    }

    tADC12_OFR *ADC12::getOFR(const size_t &nIndex)
    {
      tADC12_OFR *pReturnValue = nullptr;
      //
      if(getBase())
	if(nIndex < this -> m_sOFR.size())
	  pReturnValue = this -> m_sOFR[ nIndex ];
      return pReturnValue;
    }

    std::array< tADC12_OFR *, 4 > ADC12::getOFRArray(void)
    {
      return this -> m_sOFR;
    }

    tADC12_JDR *ADC12::getJDR(const size_t &nIndex)
    {
      tADC12_JDR *pReturnValue = nullptr;
      //
      if(getBase())
	if(nIndex < this -> m_sJDR.size())
	  pReturnValue = this -> m_sJDR[ nIndex ];
      return pReturnValue;
    }

    std::array< tADC12_JDR *, 4 > ADC12::getJDRArray(void)
    {
      return this -> m_sJDR;
    }

    tADC12_AWDCR *ADC12::getAWDCR(const size_t &nIndex)
    {
      tADC12_AWDCR *pReturnValue = nullptr;
      //
      if(getBase())
	if(nIndex < this -> m_sAWDCR.size())
	  pReturnValue = this -> m_sAWDCR[ nIndex ];
      return pReturnValue;
    }

    std::array< tADC12_AWDCR *, 2 > ADC12::getAWDCRArray(void)
    {
      return this -> m_sAWDCR;
    }

    tADC12_DIFSEL *ADC12::getDIFSEL(void)
    {
      tADC12_DIFSEL *pReturnValue = nullptr;
      //
      if(getBase())
	pReturnValue = this -> m_pDIFSEL;
      return pReturnValue;
    }

    tADC12_CALFACT *ADC12::getCALFACT(void)
    {
      tADC12_CALFACT *pReturnValue = nullptr;
      //
      if(getBase())
	pReturnValue = this -> m_pCALFACT;
      return pReturnValue;
    }

    tADC12_CALFACT2 *ADC12::getCALFACT2(void)
    {
      tADC12_CALFACT2 *pReturnValue = nullptr;
      //
      if(getBase())
	pReturnValue = this -> m_pCALFACT2;
      return pReturnValue;
    }

    tADC12_CSR *ADC12::getCSR(void)
    {
      tADC12_CSR *pReturnValue = nullptr;
      //
      if(getBase())
	pReturnValue = this -> m_pCSR;
      return pReturnValue;
    }

    tADC12_CCR *ADC12::getCCR(void)
    {
      tADC12_CCR *pReturnValue = nullptr;
      //
      if(getBase())
	pReturnValue = this -> m_pCCR;
      return pReturnValue;
    }

    tADC12_CDR *ADC12::getCDR(void)
    {
      tADC12_CDR *pReturnValue = nullptr;
      //
      if(getBase())
	pReturnValue = this -> m_pCDR;
      return pReturnValue;
    }

    tADC12_CDR2 *ADC12::getCDR2(void)
    {
      tADC12_CDR2 *pReturnValue = nullptr;
      //
      if(getBase())
	pReturnValue = this -> m_pCDR2;
      return pReturnValue;
    }

    // ADC3.
    ADC3::ADC3(const uint32_t &nBase,				\
	       const tADCRoles &sRole) : ADC(nBase, sRole)
    {
      if(nBase) {
	this -> m_pISR = reinterpret_cast<tADC3_ISR *>((*this)[ ADC_ISR ]);
	this -> m_pCR = reinterpret_cast<tADC3_CR *>((*this)[ ADC_CR ]);
	this -> m_pCFGR = reinterpret_cast<tADC3_CFGR *>((*this)[ ADC_CFGR ]);
	this -> m_pCFGR2 = reinterpret_cast<tADC3_CFGR2 *>((*this)[ ADC_CFGR2 ]);
	this -> m_pSMPR1 = reinterpret_cast<tADC3_SMPR1 *>((*this)[ ADC_SMPR1 ]);
	this -> m_pSMPR2 = reinterpret_cast<tADC3_SMPR2 *>((*this)[ ADC_SMPR2 ]);
	this -> m_pTR1 = reinterpret_cast<tADC3_TR1 *>((*this)[ ADC_TR1 ]);
	this -> m_pTR2 = reinterpret_cast<tADC3_TR2 *>((*this)[ ADC_TR2 ]);
	this -> m_pTR3 = reinterpret_cast<tADC3_TR3 *>((*this)[ ADC_TR3 ]);
	this -> m_pDR = reinterpret_cast<tADC3_DR *>((*this)[ ADC_DR ]);
	this -> m_pJSQR = reinterpret_cast<tADC3_JSQR *>((*this)[ ADC_JSQR ]);
	for(size_t i = 0; i < 4; i++) {
	  this -> m_sOFR[ i ] = reinterpret_cast< tADC3_OFR * >((*this)[ ADC_OFR1 + 0x04 * i ]);
	  this -> m_sJDR[ i ] = reinterpret_cast< tADC3_JDR * >((*this)[ ADC_JDR1 + 0x04 * i ]);
	}
	for(size_t i = 0; i < 2; i++)
	  this -> m_sAWDCR[ i ] = reinterpret_cast< tADC3_AWDCR * >((*this)[ ADC_AWD2CR + 0x04 * i ]);
	this -> m_pDIFSEL = reinterpret_cast<tADC3_DIFSEL *>((*this)[ ADC_DIFSEL ]);
	this -> m_pCALFACT = reinterpret_cast<tADC3_CALFACT *>((*this)[ ADC_CALFACT ]);
	this -> m_pCCR = reinterpret_cast<tADC3_CCR *>(ADC3_BASE + ADC_COMMON + ADC_CCR);
      } else {
	this -> m_pISR = nullptr;
	this -> m_pCR = nullptr;
	this -> m_pCFGR = nullptr;
	this -> m_pCFGR2 = nullptr;
	this -> m_pSMPR1 = nullptr;
	this -> m_pSMPR2 = nullptr;
	this -> m_pTR1 = nullptr;
	this -> m_pTR2 = nullptr;
	this -> m_pTR3 = nullptr;
	this -> m_pDR = nullptr;
	this -> m_pJSQR = nullptr;
	for(size_t i = 0; i < 4; i++) {
	  this -> m_sOFR[ i ] = nullptr;
	  this -> m_sJDR[ i ] = nullptr;
	}
	for(size_t i = 0; i < 2; i++)
	  this -> m_sAWDCR[ i ] = nullptr;
	this -> m_pDIFSEL = nullptr;
	this -> m_pCALFACT = nullptr;
	this -> m_pCCR = nullptr;
      }
    }

    ADC3::ADC3(const ADC3 &sADC)
    {
      *this = sADC;
    }

    ADC3::~ADC3()
    {
    }

    ADC3 &ADC3::operator=(const ADC3 &sADC)
    {
      this -> ADC::operator=(sADC);
      this -> m_pISR = sADC.m_pISR;
      this -> m_pCR = sADC.m_pCR;
      this -> m_pCFGR = sADC.m_pCFGR;
      this -> m_pCFGR2 = sADC.m_pCFGR2;
      this -> m_pSMPR1 = sADC.m_pSMPR1;
      this -> m_pSMPR2 = sADC.m_pSMPR2;
      this -> m_pTR1 = sADC.m_pTR1;
      this -> m_pTR2 = sADC.m_pTR2;
      this -> m_pTR3 = sADC.m_pTR3;
      this -> m_pDR = sADC.m_pDR;
      this -> m_pJSQR = sADC.m_pJSQR;
      std::copy(std::begin(sADC.m_sOFR), std::end(sADC.m_sOFR), std::begin(this -> m_sOFR));
      std::copy(std::begin(sADC.m_sJDR), std::end(sADC.m_sJDR), std::begin(this -> m_sJDR));
      std::copy(std::begin(sADC.m_sAWDCR), std::end(sADC.m_sAWDCR), std::begin(this -> m_sAWDCR));
      this -> m_pDIFSEL = sADC.m_pDIFSEL;
      this -> m_pCALFACT = sADC.m_pCALFACT;
      this -> m_pCCR = sADC.m_pCCR;
      return *this;
    }

    tADC3_ISR *ADC3::getISR(void)
    {
      tADC3_ISR *pReturnValue = nullptr;
      //
      if(getBase())
	pReturnValue = this -> m_pISR;
      return pReturnValue;
    }

    tADC3_CR *ADC3::getCR(void)
    {
      tADC3_CR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pCR;
      }
      return pReturnValue;
    }

    tADC3_CFGR *ADC3::getCFGR(void)
    {
      tADC3_CFGR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pCFGR;
      }
      return pReturnValue;
    }

    tADC3_CFGR2 *ADC3::getCFGR2(void)
    {
      tADC3_CFGR2 *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pCFGR2;
      }
      return pReturnValue;
    }

    tADC3_SMPR1 *ADC3::getSMPR1(void)
    {
      tADC3_SMPR1 *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pSMPR1;
      }
      return pReturnValue;
    }

    tADC3_SMPR2 *ADC3::getSMPR2(void)
    {
      tADC3_SMPR2 *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pSMPR2;
      }
      return pReturnValue;
    }

    tADC3_TR1 *ADC3::getTR1(void)
    {
      tADC3_TR1 *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pTR1;
      }
      return pReturnValue;
    }

    tADC3_TR2 *ADC3::getTR2(void)
    {
      tADC3_TR2 *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pTR2;
      }
      return pReturnValue;
    }

    tADC3_TR3 *ADC3::getTR3(void)
    {
      tADC3_TR3 *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pTR3;
      }
      return pReturnValue;
    }

    tADC3_DR *ADC3::getDR(void)
    {
      tADC3_DR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pDR;
      }
      return pReturnValue;
    }

    tADC3_JSQR *ADC3::getJSQR(void)
    {
      tADC3_JSQR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pJSQR;
      }
      return pReturnValue;
    }

    tADC3_OFR *ADC3::getOFR(const size_t &nIndex)
    {
      tADC3_OFR *pReturnValue = nullptr;
      //
      if(getBase())
	if(nIndex < this -> m_sOFR.size())
	  pReturnValue = this -> m_sOFR[ nIndex ];
      return pReturnValue;
    }

    std::array< tADC3_OFR *, 4 > ADC3::getOFRArray(void)
    {
      return this -> m_sOFR;
    }

    tADC3_JDR *ADC3::getJDR(const size_t &nIndex)
    {
      tADC3_JDR *pReturnValue = nullptr;
      //
      if(getBase())
	if(nIndex < this -> m_sJDR.size())
	  pReturnValue = this -> m_sJDR[ nIndex ];
      return pReturnValue;
    }

    std::array< tADC3_JDR *, 4 > ADC3::getJDRArray(void)
    {
      return this -> m_sJDR;
    }

    tADC3_AWDCR *ADC3::getAWDCR(const size_t &nIndex)
    {
      tADC3_AWDCR *pReturnValue = nullptr;
      //
      if(getBase())
	if(nIndex < this -> m_sAWDCR.size())
	  pReturnValue = this -> m_sAWDCR[ nIndex ];
      return pReturnValue;
    }

    std::array< tADC3_AWDCR *, 2 > ADC3::getAWDCRArray(void)
    {
      return this -> m_sAWDCR;
    }

    tADC3_DIFSEL *ADC3::getDIFSEL(void)
    {
      tADC3_DIFSEL *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pDIFSEL;
      }
      return pReturnValue;
    }

    tADC3_CALFACT *ADC3::getCALFACT(void)
    {
      tADC3_CALFACT *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pCALFACT;
      }
      return pReturnValue;
    }

    tADC3_CCR *ADC3::getCCR(void)
    {
      tADC3_CCR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pCCR;
      }
      return pReturnValue;
    }

    bool ADC3::init(const tFunctionalState &sADCReadyInterruptState,	\
		    const tFunctionalState &sEndOfSamplingInterruptState, \
		    const tFunctionalState &sEndOfRegularConversionInterruptState, \
		    const tFunctionalState &sEndOfRegularSequenceConversionInterruptState, \
		    const tFunctionalState &sOverrunInterruptEnable,	\
		    const tFunctionalState &sEndOfInjectedConversionInterruptState, \
		    const tFunctionalState &sEndOfInjectedSequenceConversionsInterruptState, \
		    const tFunctionalState &sAnalogWatchdog1InterruptState, \
		    const tFunctionalState &sAnalogWatchdog2InterruptState, \
		    const tFunctionalState &sAnalogWatchdog3InterruptState, \
		    const tFunctionalState &sInjectedContextQueueOverflowInterruptState, \
		    const tFunctionalState &sADCVoltageRegulatorState,	\
		    const tFunctionalState &sDMAAccessState,		\
		    const tFunctionalState &sDMAAccessConfigurationState, \
		    const tFunctionalState &sDFSDMModeState,		\
		    const tDataResolutions &sDataResolution,		\
		    const uint8_t &nRegularExternalTriggerSelection, \
		    const tExternalTriggerPolaritySelections &sRegularExternalTriggerPolaritySelection, \
		    const uint8_t &nInjectedExternalTriggerSelection,	\
		    const tExternalTriggerPolaritySelections &sInjectedExternalTriggerPolaritySelection, \
		    const tFunctionalState &sOverrunMode,		\
		    const tConversionModes &sConversionMode,		\
		    const tFunctionalState &sDelayedConversionModeState, \
		    const tDataAlignments &sDataAlignment,		\
		    const tFunctionalState &sDiscontinuousModeState,	\
		    const uint8_t &nDiscontinuousModeChannelCount,	\
		    const tFunctionalState &sInjectedChannelDiscontinuousModeState, \
		    const tJSQRQueueModes &sJSQRQueueMode,		\
		    const tAnalogWatchdog1ChannelsSpanModes &sAnalogWatchdog1SpanMode, \
		    const tFunctionalState &sAnalogWatchdog1State,	\
		    const tFunctionalState &sInjectedChannelsAnalogWatchdog1State, \
		    const tFunctionalState &sAutomaticInjectedGroupConversionState, \
		    const uint8_t &nAnalogWatchdog1ChannelSelection,	\
		    const tFunctionalState &sInjectedQueueState,	\
		    const tFunctionalState &sRegularOversamplingState,	\
		    const tFunctionalState &sInjectedOversamplingState,	\
		    const tOversamplingRatios &sOversamplingRatio,	\
		    const tOversamplingShifts &sOversamplingShift,	\
		    const tFunctionalState &sTriggerRegularOversamplingState, \
		    const tRegularOversamplingModes &sRegularOversamplingMode, \
		    const tFunctionalState &sSoftwareTriggerMode,	\
		    const tFunctionalState &sBulbModeState,		\
		    const tFunctionalState &sSamplingTimeControlTriggerModeState, \
		    const tFunctionalState &sSMPPlus,			\
		    std::list<tChannelConfiguration> sChannelConfigurations, \
		    const uint16_t &nAnalogWatchdog1LowerThreshold,	\
		    const uint16_t &nAnalogWatchdog1HigherThreshold,	\
		    const uint16_t &nAnalogWatchdog2LowerThreshold,	\
		    const uint16_t &nAnalogWatchdog2HigherThreshold,	\
		    const uint16_t &nAnalogWatchdog3LowerThreshold,	\
		    const uint16_t &nAnalogWatchdog3HigherThreshold,	\
		    const tAnalogWatchdogFilteringParameters &sAnalogWatchdogFiltering, \
		    std::list<tChannelOffsetConfiguration> sChannelOffsetConfigurations, \
		    const uint32_t &nAnalogWatchdog2ChannelSelection,	\
		    const uint32_t &nAnalogWatchdog3ChannelSelection,	\
		    const tClockModes &sClockModes,			\
		    const tPrescalerValues &sPrescalerValue,		\
		    const tFunctionalState &sVREFINTState,		\
		    const tFunctionalState &sVSENSEState,		\
		    const tFunctionalState &sVBATState)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
	assert_param(IS_FUNCTIONAL_STATE(sADCReadyInterruptState));
	assert_param(IS_FUNCTIONAL_STATE(sEndOfSamplingInterruptState));
	assert_param(IS_FUNCTIONAL_STATE(sEndOfRegularConversionInterruptState));
	assert_param(IS_FUNCTIONAL_STATE(sEndOfRegularSequenceConversionInterruptState));
	assert_param(IS_FUNCTIONAL_STATE(sOverrunInterruptEnable));
	assert_param(IS_FUNCTIONAL_STATE(sEndOfInjectedConversionInterruptState));
	assert_param(IS_FUNCTIONAL_STATE(sEndOfInjectedSequenceConversionsInterruptState));
	assert_param(IS_FUNCTIONAL_STATE(sAnalogWatchdog1InterruptState));
	assert_param(IS_FUNCTIONAL_STATE(sAnalogWatchdog2InterruptState));
	assert_param(IS_FUNCTIONAL_STATE(sAnalogWatchdog3InterruptState));
	assert_param(IS_FUNCTIONAL_STATE(sInjectedContextQueueOverflowInterruptState));
	assert_param(IS_FUNCTIONAL_STATE(sADCVoltageRegulatorState));
	assert_param(IS_FUNCTIONAL_STATE(sDMAAccessState));
	assert_param(IS_FUNCTIONAL_STATE(sDMAAccessConfigurationState));
	assert_param(IS_FUNCTIONAL_STATE(sDFSDMModeState));
	assert_param(IS_ADC_DATA_RESOLUTION(sDataResolution));
	assert_param(IS_ADC_EXTERNAL_TRIGGER_SELECTION(nRegularExternalTriggerSelection));
	assert_param(IS_ADC_EXTERNAL_TRIGGER_POLARITY_SELECTION(sRegularExternalTriggerPolaritySelection));
	assert_param(IS_ADC_EXTERNAL_TRIGGER_SELECTION(nInjectedExternalTriggerSelection));
	assert_param(IS_ADC_EXTERNAL_TRIGGER_POLARITY_SELECTION(sInjectedExternalTriggerPolaritySelection));
	assert_param(IS_FUNCTIONAL_STATE(sOverrunMode));
	assert_param(IS_FUNCTIONAL_STATE(sDelayedConversionModeState));
	assert_param(IS_ADC_DATA_ALIGNMENT(sDataAlignment));
	assert_param(IS_FUNCTIONAL_STATE(sDiscontinuousModeState));
	assert_param(IS_ADC_DISCONTINUOUS_MODE_CHANNEL(sDiscontinuousModeChannelCount));
	assert_param(IS_FUNCTIONAL_STATE(sInjectedChannelDiscontinuousModeState));
	assert_param(IS_ADC_JSQR_MODE(sJSQRQueueMode));
	assert_param(IS_FUNCTIONAL_STATE(sAnalogWatchdog1State));
	assert_param(IS_ADC_ANALOG_WATCHDOG1_CHANNEL_SPAN_MODE(sAnalogWatchdog1SpanMode));
	assert_param(IS_FUNCTIONAL_STATE(sInjectedChannelsAnalogWatchdog1State));
	assert_param(IS_FUNCTIONAL_STATE(sAutomaticInjectedGroupConversionState));
	assert_param(IS_ADC_ANALOG_WATCHDOG_CHANNEL_SELECTION(nAnalogWatchdog1ChannelSelection));
	assert_param(IS_FUNCTIONAL_STATE(sInjectedQueueState));
	assert_param(IS_FUNCTIONAL_STATE(sRegularOversamplingState));
	assert_param(IS_FUNCTIONAL_STATE(sInjectedOversamplingState));
	assert_param(IS_ADC_OVERSAMPLING_RATIO(sOversamplingRatio));
	assert_param(IS_ADC_OVERSAMPLING_SHIFT(sOversamplingShift));
	assert_param(IS_FUNCTIONAL_STATE(sTriggerRegularOversamplingState));
	assert_param(IS_ADC_REGULAR_OVERSAMPLING_MODE(sRegularOversamplingMode));
	assert_param(IS_FUNCTIONAL_STATE(sSoftwareTriggerMode));
	assert_param(IS_FUNCTIONAL_STATE(sBulbModeState));
	assert_param(IS_FUNCTIONAL_STATE(sSamplingTimeControlTriggerModeState));
	assert_param(IS_ADC_ANALOG_WATCHDOG_LOWER_THRESHOLD_VALUE(nAnalogWatchdog1LowerThreshold));
	assert_param(IS_ADC_ANALOG_WATCHDOG_HIGHER_THRESHOLD_VALUE(nAnalogWatchdog1HigherThreshold));
	assert_param(IS_ADC_ANALOG_WATCHDOG_FILTERING_PARAMETER(sAnalogWatchdogFiltering));
	assert_param(IS_ADC_ANALOG_WATCHDOG_LOWER_THRESHOLD_VALUE(nAnalogWatchdog2LowerThreshold));
	assert_param(IS_ADC_ANALOG_WATCHDOG_HIGHER_THRESHOLD_VALUE(nAnalogWatchdog2HigherThreshold));
	assert_param(IS_ADC_ANALOG_WATCHDOG_LOWER_THRESHOLD_VALUE(nAnalogWatchdog3LowerThreshold));
	assert_param(IS_ADC_ANALOG_WATCHDOG_HIGHER_THRESHOLD_VALUE(nAnalogWatchdog3HigherThreshold));
	assert_param(IS_ADC_CLOCK_MODE(sClockModes));
	assert_param(IS_ADC_PRESCALER_VALUE(sPrescalerValue));
	assert_param(IS_FUNCTIONAL_STATE(sVREFINTState));
	assert_param(IS_FUNCTIONAL_STATE(sVSENSEState));
	assert_param(IS_FUNCTIONAL_STATE(sVBATState));
	tADC_IER sTempIER;
	tADC3_CR sTempCR;
	tADC3_CFGR sTempCFGR;
	tADC3_CFGR2 sTempCFGR2;
	tADC3_SMPR1 sTempSMPR1;
	tADC3_SMPR2 sTempSMPR2;
	tADC3_TR1 sTempTR1;
	tADC3_TR2 sTempTR2;
	tADC3_TR3 sTempTR3;
	tADC_SQR1 sTempSQR1;
	tADC_SQR2 sTempSQR2;
	tADC_SQR3 sTempSQR3;
	tADC_SQR4 sTempSQR4;
	tADC3_JSQR sTempJSQR;
	tADC3_AWDCR pTempAWDCR[ 2 ];
	tADC3_DIFSEL sTempDIFSEL;
	tADC3_CCR sTempCCR;
	//
	sTempIER.IER = this -> ADC::getIER() -> IER;
	sTempCR.CR = this -> m_pCR -> CR;
	sTempCFGR.CFGR = this -> m_pCFGR -> CFGR;
	sTempCFGR2.CFGR2 = this -> m_pCFGR2 -> CFGR2;
	sTempSMPR1.SMPR1 = this -> m_pSMPR1 -> SMPR1;
	sTempSMPR2.SMPR2 = this -> m_pSMPR2 -> SMPR2;
	sTempTR1.TR1 = this -> m_pTR1 -> TR1;
	sTempTR2.TR2 = this -> m_pTR2 -> TR2;
	sTempTR3.TR3 = this -> m_pTR3 -> TR3;
	sTempSQR1.SQR1 = this -> ADC::getSQR1() -> SQR1;
	sTempSQR2.SQR2 = this -> ADC::getSQR2() -> SQR2;
	sTempSQR3.SQR3 = this -> ADC::getSQR3() -> SQR3;
	sTempSQR4.SQR4 = this -> ADC::getSQR4() -> SQR4;
	sTempJSQR.JSQR = this -> m_pJSQR -> JSQR;
	for(size_t i = 0; i < 2; i++)
	  pTempAWDCR[ i ].AWDCR = this -> m_sAWDCR[ i ] -> AWDCR;
	sTempDIFSEL.DIFSEL = this -> m_pDIFSEL -> DIFSEL;
	sTempIER.ADRDYIE = sADCReadyInterruptState;
	sTempIER.EOSMPIE = sEndOfSamplingInterruptState;
	sTempIER.EOCIE = sEndOfRegularConversionInterruptState;
	sTempIER.EOSIE = sEndOfRegularSequenceConversionInterruptState;
	sTempIER.OVRIE = sOverrunInterruptEnable;
	sTempIER.JEOCIE = sEndOfInjectedConversionInterruptState;
	sTempIER.JEOSIE = sEndOfInjectedSequenceConversionsInterruptState;
	sTempIER.AWD1IE = sAnalogWatchdog1InterruptState;
	sTempIER.AWD2IE = sAnalogWatchdog2InterruptState;
	sTempIER.AWD3IE = sAnalogWatchdog3InterruptState;
	sTempIER.JQOVFIE = sInjectedContextQueueOverflowInterruptState;
	sTempCR.ADVREGEN = sADCVoltageRegulatorState;
	sTempCFGR.DMAEN = sDMAAccessState;
	sTempCFGR.DMACFG = sDMAAccessConfigurationState;
	sTempCFGR.DFSDMCFG = sDFSDMModeState;
	sTempCFGR.RES = sDataResolution;
	sTempCFGR.EXTSEL = nRegularExternalTriggerSelection;
	sTempCFGR.EXTEN = sRegularExternalTriggerPolaritySelection;
	sTempCFGR.OVRMOD = sOverrunMode;
	sTempCFGR.CONT = sConversionMode;
	sTempCFGR.AUTDLY = sDelayedConversionModeState;
	sTempCFGR.ALIGN = sDataAlignment;
	sTempCFGR.DISCEN = sDiscontinuousModeState;
	sTempCFGR.DISCNUM = nDiscontinuousModeChannelCount;
	sTempCFGR.JDISCEN = sInjectedChannelDiscontinuousModeState;
	sTempCFGR.JQM = sJSQRQueueMode;
	sTempCFGR.AWD1SGL = sAnalogWatchdog1SpanMode;
	sTempCFGR.AWD1EN = sAnalogWatchdog1State;
	sTempCFGR.JAWD1EN = sInjectedChannelsAnalogWatchdog1State;
	sTempCFGR.JAUTO = sAutomaticInjectedGroupConversionState;
	sTempCFGR.AWD1CH = nAnalogWatchdog1ChannelSelection;
	sTempCFGR.JQDIS = !sInjectedQueueState;
	sTempCFGR2.ROVSE = sRegularOversamplingState;
	sTempCFGR2.JOVSE = sInjectedOversamplingState;
	sTempCFGR2.OVSR = sOversamplingRatio;
	sTempCFGR2.OVSS = sOversamplingShift;
	sTempCFGR2.TROVS = sTriggerRegularOversamplingState;
	sTempCFGR2.ROVSM = sRegularOversamplingMode;
	sTempCFGR2.SWTRIG = sSoftwareTriggerMode;
	sTempCFGR2.BULB = sBulbModeState;
	sTempCFGR2.SMPTRIG = sSamplingTimeControlTriggerModeState;
	sTempSMPR1.SMPPLUS = sSMPPlus;
	int nRegular = 0, nInjected = 0;
	for(std::list<tChannelConfiguration>::iterator nI = sChannelConfigurations.begin(); \
	    nI != sChannelConfigurations.end();			\
	    nI++) {
	  assert_param(IS_ADC_CHANNEL_NUMBER(nI -> m_sChannelNumber));


	  if((nI -> m_sChannelNumber >= 0) && \
	     (nI -> m_sChannelNumber <= 9)) {
	    sTempSMPR1.SMPR1 &= ~(0b111 << (3 * nI -> m_sChannelNumber));
	    sTempSMPR1.SMPR1 |= ((nI -> m_sSamplingTimeSelections & 0b111) << (3 * nI -> m_sChannelNumber));
	  } else if((nI -> m_sChannelNumber > 9) &&	\
		    (nI -> m_sChannelNumber <= 18)) {
	    sTempSMPR1.SMPR1 &= ~(0b111 << (3 * (nI -> m_sChannelNumber - 10)));
	    sTempSMPR1.SMPR1 |= (((nI -> m_sSamplingTimeSelections - 10) & 0b111) << (3 * (nI -> m_sChannelNumber - 10)));
	  }
	  sTempDIFSEL.DIFMSEL &= (~(1 << nI -> m_sChannelNumber) & 0b1111111111111111111);
	  if(nI -> m_sDifferentialModeState == ENABLE)
	    sTempDIFSEL.DIFMSEL |= (1 << nI -> m_sChannelNumber);
	  assert_param(IS_ADC_REGULAR_SEQUENCE_NUMBER(nI -> m_nRegularSequenceNumber));
	  if(nI -> m_nRegularSequenceNumber != 0) {
	    ++nRegular;
	    if((nI -> m_nRegularSequenceNumber >= 1) &&	\
	       (nI -> m_nRegularSequenceNumber <= 4)) {
	      sTempSQR1.SQR1 &= ~(0b11111 << (nI -> m_nRegularSequenceNumber * 6));
	      sTempSQR1.SQR1 |= ((nI -> m_sChannelNumber & 0b11111) << (nI -> m_nRegularSequenceNumber * 6));
	    } else if((nI -> m_nRegularSequenceNumber >= 5) &&	\
		      (nI -> m_nRegularSequenceNumber <= 9)) {
	      sTempSQR2.SQR2 &= ~(0b11111 << ((nI -> m_nRegularSequenceNumber - 5) * 6));
	      sTempSQR2.SQR2 |= ((nI -> m_sChannelNumber & 0b11111) << ((nI -> m_nRegularSequenceNumber - 5) * 6));
	    } else if((nI -> m_nRegularSequenceNumber >= 10) &&	\
		      (nI -> m_nRegularSequenceNumber <=  14)) {
	      sTempSQR3.SQR3 &= ~(0b11111 << ((nI -> m_nRegularSequenceNumber - 10) * 6));
	      sTempSQR3.SQR3 |= ((nI -> m_sChannelNumber & 0b11111) << ((nI -> m_nRegularSequenceNumber - 10) * 6));
	    } else if((nI -> m_nRegularSequenceNumber >= 15) &&	\
		      (nI -> m_nRegularSequenceNumber <= 16)) {
	      sTempSQR3.SQR3 &= ~(0b11111 << ((nI -> m_nRegularSequenceNumber - 15) * 6));
	      sTempSQR3.SQR3 |= ((nI -> m_sChannelNumber & 0b11111) << ((nI -> m_nRegularSequenceNumber - 15) * 6));
	    }
	  }
	  assert_param(IS_ADC_INJECTED_SEQUENCE_NUMBER(nI -> m_nInjectedSequenceNumber));
	  if(nI -> m_nInjectedSequenceNumber != 0) {
	    ++nInjected;
	    sTempJSQR.JSQR &= ~(0b11111 << (((nI -> m_nInjectedSequenceNumber - 1) * 6) + 9));
	    sTempJSQR.JSQR |= ((nI -> m_sChannelNumber & 0b11111) << (((nI -> m_nInjectedSequenceNumber - 1) * 6) + 9));
	  }
	}
	sTempSQR1.L = (nRegular & 0b1111);
	sTempJSQR.JL = (nInjected & 0b11);
	sTempTR1.LT1 = nAnalogWatchdog1LowerThreshold;
	sTempTR1.AWDFILT = sAnalogWatchdogFiltering;
	sTempTR1.HT1 = nAnalogWatchdog1HigherThreshold;
	sTempTR2.LT2 = nAnalogWatchdog2LowerThreshold;
	sTempTR2.HT2 = nAnalogWatchdog2HigherThreshold;
	sTempTR3.LT3 = nAnalogWatchdog3LowerThreshold;
	sTempTR3.HT3 = nAnalogWatchdog3HigherThreshold;

	sTempJSQR.JEXTSEL = nInjectedExternalTriggerSelection;
	sTempJSQR.JEXTEN = sInjectedExternalTriggerPolaritySelection;
	for(std::list<tChannelOffsetConfiguration>::iterator nI = sChannelOffsetConfigurations.begin(); \
	    nI != sChannelOffsetConfigurations.end(); \
	    nI++) {
	  assert_param(IS_ADC_CHANNEL_NUMBER(nI -> m_nChannelNumber));
	  assert_param(IS_ASC_OFFSET_NUMBER(nI -> m_nOffsetNumber));
	  if(nI -> m_nOffsetNumber > 0) {
	    tADC3_OFR sTempOFR;
	    sTempOFR.OFR = this -> m_sOFR[ nI -> m_nOffsetNumber ] -> OFR;
	    sTempOFR.OFFSET = (nI -> m_nValue & 0b111111111111);
	    sTempOFR.OFFSETPOS = nI -> m_sPositive;
	    sTempOFR.SATEN = nI -> m_sSaturation;
	    sTempOFR.OFFSET_EN = nI -> m_sEnable;
	    this -> m_sOFR[ nI -> m_nOffsetNumber ] -> OFR = sTempOFR.OFR;
	  }
	}
	pTempAWDCR[ 0 ].AWDCH = (nAnalogWatchdog2ChannelSelection & 0b0000000000000000000);
	pTempAWDCR[ 1 ].AWDCH = (nAnalogWatchdog3ChannelSelection & 0b0000000000000000000);
	sTempCCR.CKMODE = sClockModes;
	sTempCCR.PRESC = sPrescalerValue;
	sTempCCR.VREFEN = sVREFINTState;
	sTempCCR.TSEN = sVSENSEState;
	sTempCCR.VBATEN = sVBATState;
	this -> m_pCCR -> CCR = sTempCCR.CCR;
	this -> m_pDIFSEL -> DIFSEL = sTempDIFSEL.DIFSEL;
	for(size_t i = 0; i < 2; i++)
	  this -> m_sAWDCR[ i ] -> AWDCR = pTempAWDCR[ i ].AWDCR;
	this -> m_pJSQR -> JSQR = sTempJSQR.JSQR;
	this -> ADC::getSQR4() -> SQR4 = sTempSQR4.SQR4;
	this -> ADC::getSQR3() -> SQR3 = sTempSQR3.SQR3;
	this -> ADC::getSQR2() -> SQR2 = sTempSQR2.SQR2;
	this -> ADC::getSQR1() -> SQR1 = sTempSQR1.SQR1;
	this -> m_pTR3 -> TR3 = sTempTR3.TR3;
	this -> m_pTR2 -> TR2 = sTempTR2.TR2;
	this -> m_pTR1 -> TR1 = sTempTR1.TR1;
	this -> m_pSMPR2 -> SMPR2 = sTempSMPR2.SMPR2;
	this -> m_pSMPR1 -> SMPR1 = sTempSMPR1.SMPR1;
	this -> m_pCFGR2 -> CFGR2 = sTempCFGR2.CFGR2;
	this -> m_pCFGR -> CFGR = sTempCFGR.CFGR;
	this -> m_pCR -> CR = sTempCR.CR;
	this -> ADC::getIER() -> IER = sTempIER.IER;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool ADC3::setState(const tFunctionalState &sNewState)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
	assert_param(IS_FUNCTIONAL_STATE(sNewState));
	tADC3_ISR sTempISR;
	tADC3_CR sTempCR;
	if(sNewState == ENABLE) {
	  sTempISR.ISR = this -> m_pISR -> ISR;
	  sTempISR.ADRDY = 1;
	  this -> m_pISR -> ISR = sTempISR.ISR;
	  sTempCR.CR = this -> m_pCR -> CR;
	  sTempCR.ADEN = sNewState;
	  this -> m_pCR -> CR = sTempCR.CR;
	  do {
	    sTempISR.ISR = this -> m_pISR -> ISR;
	  } while(sTempISR.ADRDY != 1);
	  sTempISR.ADRDY = 1;
	  this -> m_pISR -> ISR = sTempISR.ISR;
	} else {
	  sTempCR.CR = this -> m_pCR -> CR;
	  sTempCR.ADSTP = 1;
	  sTempCR.JADSTP = 1;
	  this -> m_pCR -> CR = sTempCR.CR;
	  do {
	    sTempCR.CR = this -> m_pCR -> CR;
	  } while((sTempCR.ADSTP == 1) || (sTempCR.JADSTP == 1));
	  sTempCR.ADDIS = 1;
	  this -> m_pCR -> CR = sTempCR.CR;
	  do {
	    sTempCR.CR = this -> m_pCR -> CR;
	  } while(sTempCR.ADEN != 0);
	}
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool ADC3::setDeepPowerDownMode(const tFunctionalState &sNewState)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
	assert_param(IS_FUNCTIONAL_STATE(sNewState));
	tADC3_CR sTempCR;
	sTempCR.CR = this -> m_pCR -> CR;
	sTempCR.DEEPPWD = sNewState;
	this -> m_pCR -> CR = sTempCR.CR;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool ADC3::startConversion(void)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
	assert_param(IS_FUNCTIONAL_STATE(sNewState));
	tADC3_CR sTempCR;
	sTempCR.CR = this -> m_pCR -> CR;
	sTempCR.ADSTART = 1;
	this -> m_pCR -> CR = sTempCR.CR;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool ADC3::isReady(void)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
	tADC3_ISR sTempISR;
	sTempISR.ISR = this -> m_pISR -> ISR;
	bReturnValue = sTempISR.ADRDY;
      }
      return bReturnValue;
    }

  }

#ifdef __cplusplus
}
#endif

// end of stm32h7xx_adc.cpp file.
