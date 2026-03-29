//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_ltdc.hpp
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

#include "stm32h7xx_ltdc.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  extern uint32_t nLocalTime;
  extern LOG::log < LOG_QUEUE_DEPTH > sSystemLog;
  //extern QUEUE::queue< tError, ERRORS_QUEUE_DEPTH > sSystemErrors;

  //
  extern void HardFault_Handler(void);

  namespace LTDC {

    LTDC::LTDC(const uint32_t &nBase)
    {
      if(nBase != 0)
	this -> setBase(nBase);
      else
	this -> setBase(LTDC_BASE);
      if(this -> getBase() != 0) {
	this -> m_pSSCR = reinterpret_cast<tLTDC_SSCR *>((*this)[ LTDC_SSCR ]);
	this -> m_pBPCR = reinterpret_cast<tLTDC_BPCR *>((*this)[ LTDC_BPCR ]);
	this -> m_pAWCR = reinterpret_cast<tLTDC_AWCR *>((*this)[ LTDC_AWCR ]);
	this -> m_pTWCR = reinterpret_cast<tLTDC_TWCR *>((*this)[ LTDC_TWCR ]);
	this -> m_pGCR = reinterpret_cast<tLTDC_GCR *>((*this)[ LTDC_GCR ]);
	this -> m_pSRCR = reinterpret_cast<tLTDC_SRCR *>((*this)[ LTDC_SRCR ]);
	this -> m_pBCCR = reinterpret_cast<tLTDC_BCCR *>((*this)[ LTDC_BCCR ]);
	this -> m_pIER = reinterpret_cast<tLTDC_IER *>((*this)[ LTDC_IER ]);
 	this -> m_pISR = reinterpret_cast<tLTDC_ISR *>((*this)[ LTDC_ISR ]);
	this -> m_pICR = reinterpret_cast<tLTDC_ICR *>((*this)[ LTDC_ICR ]);
	this -> m_pLIPCR = reinterpret_cast<tLTDC_LIPCR *>((*this)[ LTDC_LIPCR ]);
	this -> m_pCPSR = reinterpret_cast<tLTDC_CPSR *>((*this)[ LTDC_CPSR ]);
	this -> m_pCDSR = reinterpret_cast<tLTDC_CDSR *>((*this)[ LTDC_CDSR ]);
	for(size_t i = 0; i < 2; i++) {
	  this -> m_sLxCR[ i ] = reinterpret_cast<tLTDC_LCR *>((*this)[ LTDC_L1CR + i * 0x80 ]);
	  this -> m_sLxWHPCR[ i ] = reinterpret_cast<tLTDC_LWHPCR *>((*this)[ LTDC_L1WHPCR + i * 0x80 ]);
	  this -> m_sLxWVPCR[ i ] = reinterpret_cast<tLTDC_LWVPCR *>((*this)[ LTDC_L1WVPCR + i * 0x80 ]);
	  this -> m_sLxCKCR[ i ] = reinterpret_cast<tLTDC_LCKCR *>((*this)[ LTDC_L1CKCR + i * 0x80 ]);
	  this -> m_sLxPFCR[ i ] = reinterpret_cast<tLTDC_LPFCR *>((*this)[ LTDC_L1PFCR + i * 0x80 ]);
	  this -> m_sLxCACR[ i ] = reinterpret_cast<tLTDC_LCACR *>((*this)[ LTDC_L1PFCR + i * 0x80 ]);
	  this -> m_sLxDCCR[ i ] = reinterpret_cast<tLTDC_LDCCR *>((*this)[ LTDC_L1DCCR + i * 0x80 ]);
	  this -> m_sLxCFBAR[ i ] = reinterpret_cast<tLTDC_LCFBAR *>((*this)[ LTDC_L1CFBAR + i * 0x80 ]);
	  this -> m_sLxCFBLR[ i ] = reinterpret_cast<tLTDC_LCFBLR *>((*this)[ LTDC_L1CFBLR + i * 0x80 ]);
	  this -> m_sLxCFBLNR[ i ] = reinterpret_cast<tLTDC_LCFBLNR *>((*this)[ LTDC_L1CFBLNR + i * 0x80 ]);
	  this -> m_sLxCLUTWR[ i ] = reinterpret_cast<tLTDC_LCLUTWR *>((*this)[ LTDC_L1CLUTWR + i * 0x80 ]);
	}
      } else {
	this -> m_pSSCR = nullptr;
	this -> m_pBPCR = nullptr;
	this -> m_pAWCR = nullptr;
	this -> m_pTWCR = nullptr;
	this -> m_pGCR = nullptr;
	this -> m_pSRCR = nullptr;
	this -> m_pBCCR = nullptr;
	this -> m_pIER = nullptr;
 	this -> m_pISR = nullptr;
	this -> m_pICR = nullptr;
	this -> m_pLIPCR = nullptr;
	this -> m_pCPSR = nullptr;
	this -> m_pCDSR = nullptr;
	for(size_t i = 0; i < 2; i++) {
	  this -> m_sLxCR[ i ] = nullptr;
	  this -> m_sLxWHPCR[ i ] = nullptr;
	  this -> m_sLxWVPCR[ i ] = nullptr;
	  this -> m_sLxCKCR[ i ] = nullptr;
	  this -> m_sLxPFCR[ i ] = nullptr;
	  this -> m_sLxCACR[ i ] = nullptr;
	  this -> m_sLxDCCR[ i ] = nullptr;
	  this -> m_sLxCFBAR[ i ] = nullptr;
	  this -> m_sLxCFBLR[ i ] = nullptr;
	  this -> m_sLxCFBLNR[ i ] = nullptr;
	  this -> m_sLxCLUTWR[ i ] = nullptr;
	}
      }
    }

    LTDC::LTDC(const LTDC &sLTDC)
    {
      *this = sLTDC;
    }

    LTDC::~LTDC()
    {
      this -> m_pSSCR = nullptr;
      this -> m_pBPCR = nullptr;
      this -> m_pAWCR = nullptr;
      this -> m_pTWCR = nullptr;
      this -> m_pGCR = nullptr;
      this -> m_pSRCR = nullptr;
      this -> m_pBCCR = nullptr;
      this -> m_pIER = nullptr;
      this -> m_pISR = nullptr;
      this -> m_pICR = nullptr;
      this -> m_pLIPCR = nullptr;
      this -> m_pCPSR = nullptr;
      this -> m_pCDSR = nullptr;
      for(size_t i = 0; i < 2; i++) {
	this -> m_sLxCR[ i ] = nullptr;
	this -> m_sLxWHPCR[ i ] = nullptr;
	this -> m_sLxWVPCR[ i ] = nullptr;
	this -> m_sLxCKCR[ i ] = nullptr;
	this -> m_sLxPFCR[ i ] = nullptr;
	this -> m_sLxCACR[ i ] = nullptr;
	this -> m_sLxDCCR[ i ] = nullptr;
	this -> m_sLxCFBAR[ i ] = nullptr;
	this -> m_sLxCFBLR[ i ] = nullptr;
	this -> m_sLxCFBLNR[ i ] = nullptr;
	this -> m_sLxCLUTWR[ i ] = nullptr;
      }
    }

    LTDC &LTDC::operator=(const LTDC &sLTDC)
    {
      this -> m_pSSCR = sLTDC.m_pSSCR;
      this -> m_pBPCR = sLTDC.m_pBPCR;
      this -> m_pAWCR = sLTDC.m_pAWCR;
      this -> m_pTWCR = sLTDC.m_pTWCR;
      this -> m_pGCR = sLTDC.m_pGCR;
      this -> m_pSRCR = sLTDC.m_pSRCR;
      this -> m_pBCCR = sLTDC.m_pBCCR;
      this -> m_pIER = sLTDC.m_pIER;
      this -> m_pISR = sLTDC.m_pISR;
      this -> m_pICR = sLTDC.m_pICR;
      this -> m_pLIPCR = sLTDC.m_pLIPCR;
      this -> m_pCPSR = sLTDC.m_pCPSR;
      this -> m_pCDSR = sLTDC.m_pCDSR;
      for(size_t i = 0; i < 2; i++) {
	this -> m_sLxCR[ i ] = sLTDC.m_sLxCR[ i ];
	this -> m_sLxWHPCR[ i ] = sLTDC.m_sLxWHPCR[ i ];
	this -> m_sLxWVPCR[ i ] = sLTDC.m_sLxWVPCR[ i ];
	this -> m_sLxCKCR[ i ] = sLTDC.m_sLxCKCR[ i ];
	this -> m_sLxPFCR[ i ] = sLTDC.m_sLxPFCR[ i ];
	this -> m_sLxCACR[ i ] = sLTDC.m_sLxCACR[ i ];
	this -> m_sLxDCCR[ i ] = sLTDC.m_sLxDCCR[ i ];
	this -> m_sLxCFBAR[ i ] = sLTDC.m_sLxCFBAR[ i ];
	this -> m_sLxCFBLR[ i ] = sLTDC.m_sLxCFBLR[ i ];
	this -> m_sLxCFBLNR[ i ] = sLTDC.m_sLxCFBLNR[ i ];
	this -> m_sLxCLUTWR[ i ] = sLTDC.m_sLxCLUTWR[ i ];
      }
      return *this;
    }

    tLTDC_SSCR *LTDC::getSSCR(void)
    {
      tLTDC_SSCR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pSSCR;
      }
      return pReturnValue;
    }

    tLTDC_BPCR *LTDC::getBPCR(void)
    {
      tLTDC_BPCR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pBPCR;
      }
      return pReturnValue;
    }

    tLTDC_AWCR *LTDC::getAWCR(void)
    {
      tLTDC_AWCR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pAWCR;
      }
      return pReturnValue;
    }

    tLTDC_TWCR *LTDC::getTWCR(void)
    {
      tLTDC_TWCR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pTWCR;
      }
      return pReturnValue;
    }

    tLTDC_GCR *LTDC::getGCR(void)
    {
      tLTDC_GCR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pGCR;
      }
      return pReturnValue;
    }

    tLTDC_SRCR *LTDC::getSRCR(void)
    {
      tLTDC_SRCR *pReturnValue = nullptr;
      //
      if(this -> getBase())
	pReturnValue = this -> m_pSRCR;
      return pReturnValue;
    }

    tLTDC_BCCR *LTDC::getBCCR(void)
    {
      tLTDC_BCCR *pReturnValue = nullptr;
      //
      if(this -> getBase())
	pReturnValue = this -> m_pBCCR;
      return pReturnValue;
    }

    tLTDC_IER *LTDC::getIER(void)
    {
      tLTDC_IER *pReturnValue = nullptr;
      //
      if(this -> getBase())
	pReturnValue = this -> m_pIER;
      return pReturnValue;
    }

    tLTDC_ISR *LTDC::getISR(void)
    {
      tLTDC_ISR *pReturnValue = nullptr;
      //
      if(this -> getBase())
	pReturnValue = this -> m_pISR;
      return pReturnValue;
    }

    tLTDC_ICR *LTDC::getICR(void)
    {
      tLTDC_ICR *pReturnValue = nullptr;
      //
      if(this -> getBase())
	pReturnValue = this -> m_pICR;
      return pReturnValue;
    }

    tLTDC_LIPCR *LTDC::getLIPCR(void)
    {
      tLTDC_LIPCR *pReturnValue = nullptr;
      //
      if(this -> getBase())
	pReturnValue = this -> m_pLIPCR;
      return pReturnValue;
    }

    tLTDC_CPSR *LTDC::getCPSR(void)
    {
      tLTDC_CPSR *pReturnValue = nullptr;
      //
      if(this -> getBase())
	pReturnValue = this -> m_pCPSR;
      return pReturnValue;
    }

    tLTDC_CDSR *LTDC::getCDSR(void)
    {
      tLTDC_CDSR *pReturnValue = nullptr;
      //
      if(this -> getBase())
	pReturnValue = this -> m_pCDSR;
      return pReturnValue;
    }

    tLTDC_LCR *LTDC::getLxCR(const int &idx)
    {
      tLTDC_LCR *pReturnValue = nullptr;
      //
      if(this -> getBase())
	if((idx >= 0) && (idx < 2))
	  pReturnValue = this -> m_sLxCR[ idx ];
      return pReturnValue;
    }

    tLTDC_LWHPCR *LTDC::getLxWHPCR(const int &idx)
    {
      tLTDC_LWHPCR *pReturnValue = nullptr;
      //
      if(this -> getBase())
	if((idx >= 0) && (idx < 2))
	  pReturnValue = this -> m_sLxWHPCR[ idx ];
      return pReturnValue;
    }

    tLTDC_LWVPCR *LTDC::getLxWVPCR(const int &idx)
    {
      tLTDC_LWVPCR *pReturnValue = nullptr;
      //
      if(this -> getBase())
	if((idx >= 0) && (idx < 2))
	  pReturnValue = this -> m_sLxWVPCR[ idx ];
      return pReturnValue;
    }

    tLTDC_LCKCR *LTDC::getLxCKCR(const int &idx)
    {
      tLTDC_LCKCR *pReturnValue = nullptr;
      //
      if(this -> getBase())
	if((idx >= 0) && (idx < 2))
	  pReturnValue = this -> m_sLxCKCR[ idx ];
      return pReturnValue;
    }

    tLTDC_LPFCR *LTDC::getLxPFCR(const int &idx)
    {
      tLTDC_LPFCR *pReturnValue = nullptr;
      //
      if(this -> getBase())
	if((idx >= 0) && (idx < 2))
	  pReturnValue = this -> m_sLxPFCR[ idx ];
      return pReturnValue;
    }

    tLTDC_LCACR *LTDC::getLxCACR(const int &idx)
    {
      tLTDC_LCACR *pReturnValue = nullptr;
      //
      if(this -> getBase())
	if((idx >= 0) && (idx < 2))
	  pReturnValue = this -> m_sLxCACR[ idx ];
      return pReturnValue;
    }

    tLTDC_LDCCR *LTDC::getLxDCCR(const int &idx)
    {
      tLTDC_LDCCR *pReturnValue = nullptr;
      //
      if(this -> getBase())
	if((idx >= 0) && (idx < 2))
	  pReturnValue = this -> m_sLxDCCR[ idx ];
      return pReturnValue;
    }

    tLTDC_LBFCR *LTDC::getLxBFCR(const int &idx)
    {
      tLTDC_LBFCR *pReturnValue = nullptr;
      //
      if(this -> getBase())
	if((idx >= 0) && (idx < 2))
	  pReturnValue = this -> m_sLxBFCR[ idx ];
      return pReturnValue;
    }

    tLTDC_LCFBAR *LTDC::getLxCFBAR(const int &idx)
    {
      tLTDC_LCFBAR *pReturnValue = nullptr;
      //
      if(this -> getBase())
	if((idx >= 0) && (idx < 2))
	  pReturnValue = this -> m_sLxCFBAR[ idx ];
      return pReturnValue;
    }

    tLTDC_LCFBLR *LTDC::getLxCFBLR(const int &idx)
    {
      tLTDC_LCFBLR *pReturnValue = nullptr;
      //
      if(this -> getBase())
	if((idx >= 0) && (idx < 2))
	  pReturnValue = this -> m_sLxCFBLR[ idx ];
      return pReturnValue;
    }

    tLTDC_LCFBLNR *LTDC::getLxCFBLNR(const int &idx)
    {
      tLTDC_LCFBLNR *pReturnValue = nullptr;
      //
      if(this -> getBase())
	if((idx >= 0) && (idx < 2))
	  pReturnValue = this -> m_sLxCFBLNR[ idx ];
      return pReturnValue;
    }

    tLTDC_LCLUTWR *LTDC::getLxCLUTWR(const int &idx)
    {
      tLTDC_LCLUTWR *pReturnValue = nullptr;
      //
      if(this -> getBase())
	if((idx >= 0) && (idx < 2))
	  pReturnValue = this -> m_sLxCLUTWR[ idx ];
      return pReturnValue;
    }

    bool LTDC::init(const uint16_t &nVSH,				\
		    const uint16_t &nHSW,				\
		    const uint16_t &nAVBP,				\
		    const uint16_t &nAHBP,				\
		    const uint16_t &nAAH,				\
		    const uint16_t &nAAW,				\
		    const uint16_t &nTotalH,				\
		    const uint16_t &nTotalW,				\
		    //
		    const uint8_t &nDBW,				\
		    const uint8_t &nDGW,				\
		    const uint8_t &nDRW,				\
		    //
		    const tFunctionalState &sDEN,
		    //
		    const tLogicLevel &sPCPOL,				\
		    const tLogicLevel &sDEPOL,				\
		    const tLogicLevel &sVSPOL,				\
		    const tLogicLevel &sHSPOL,				\
		    //
		    const uint8_t &nBCBlue,				\
		    const uint8_t &nBCGreen,				\
		    const uint8_t &nBCRed,				\
		    //
		    const tFunctionalState &sLIE,			\
		    const tFunctionalState &sFUIE,			\
		    const tFunctionalState &sTERRIE,			\
		    const tFunctionalState &sRRIE,			\
		    //
		    const uint16_t &nLIPOS,	                        \
		    //
		    const tLogicLevel &sVDES,				\
		    const tLogicLevel &sHDES,				\
		    const tLogicLevel &sVSYNCS,				\
		    const tLogicLevel &sHSYNCS,				\
		    //
		    std::array< tFunctionalState, 2 > const &sLEN,	\
		    std::array< tFunctionalState, 2 > const &sCOLKEN,	\
		    std::array< tFunctionalState, 2 > const &sCLUTEN,	\
		    //
		    std::array< uint16_t, 2 > const &sWHSTPOS,		\
		    std::array< uint16_t, 2 > const &sWHSPPOS,		\
		    std::array< uint16_t, 2 > const &sWVSTPOS,		\
		    std::array< uint16_t, 2 > const &sWVSPPOS,		\
		    //
		    std::array< uint8_t, 2 > const &sCKBlue,		\
		    std::array< uint8_t, 2 > const &sCKGreen,		\
		    std::array< uint8_t, 2 > const &sCKRed,		\
		    std::array< uint8_t, 2 > const &sPF,		\
		    std::array< uint8_t, 2 > const &sCONSTA,		\
		    std::array< uint8_t, 2 > const &sDCBlue,		\
		    std::array< uint8_t, 2 > const &sDCGreen,		\
		    std::array< uint8_t, 2 > const &sDCRed,		\
		    std::array< uint8_t, 2 > const &sDCAlpha,		\
		    std::array< uint8_t, 2 > const &sBF2,		\
		    std::array< uint8_t, 2 > const &sBF1,		\
		    //
		    std::array< uint32_t, 2 > const &sCFBAddress,	\
		    //
		    std::array< uint16_t, 2 > const &sCFBLL,		\
		    std::array< uint16_t, 2 > const &sCFBP,		\
		    std::array< uint16_t, 2 > const &sCFBLNBR,		\
		    //
		    std::array< uint8_t, 2 > const &sBlue,		\
		    std::array< uint8_t, 2 > const &sGreen,		\
		    std::array< uint8_t, 2 > const &sRed,		\
		    std::array< uint8_t, 2 > const &sCLUTADD)
    {
      bool bReturnValue = false;
      //
      // LTDC timings must be extracted from panel datasheet.
      // 1 - horizontal and vertical synchronization width: 0x0a pixels and 0x02 lines.
      this -> m_pSSCR -> HSW = nHSW;
      this -> m_pSSCR -> VSH = nVSH;

      // 2 - horizontal and vertical back porch: 0x14 pixels and 0x02 lines.
      this -> m_pBPCR -> AHBP = nAHBP;
      this -> m_pBPCR -> AVBP = nAVBP;

      // 3 - active width and active height: 0x0140 pixels, 0xf0 lines (320 x 240).
      this -> m_pAWCR -> AAW = nAAW;
      this -> m_pAWCR -> AAH = nAAH;

      // 4 - horizontal front porch: 0x0a pixels.
      this -> m_pTWCR -> TOTALH = nTotalH;

      // 5 - vertical front porch: 0x04 lines
      this -> m_pTWCR -> TOTALW = nTotalW;
      bReturnValue = true;
      return bReturnValue;
    }

    bool LTDC::enableInterrupt(const uint32_t &nIRQs)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	this -> m_pIER -> IER = (nIRQs & (uint32_t) 15U);
	bReturnValue = true;
      }
      return bReturnValue;
    }

    int LTDC::getBackgroundColor(uint8_t &nRed, uint8_t &nGreen, uint8_t &nBlue)
    {
      int nReturnValue = -1;

      //
      if(this -> getBase()) {
	nRed = this -> m_pBCCR -> BCRED;
	nGreen = this -> m_pBCCR -> BCGREEN;
	nBlue = this -> m_pBCCR -> BCBLUE;
	nReturnValue = 0;
      }
      return nReturnValue;
    }

    int LTDC::setBackgroundColor(const uint8_t &nRed, const uint8_t &nGreen, const uint8_t &nBlue)
    {
      int nReturnValue = -1;
      tLTDC_BCCR sTempBCCR;

      //
      if(this -> getBase()) {
	sTempBCCR.BCCR = 0;
	sTempBCCR.BCBLUE = nBlue;
	sTempBCCR.BCGREEN = nGreen;
	sTempBCCR.BCRED = nRed;
	this -> m_pBCCR -> BCCR = sTempBCCR.BCCR;
	nReturnValue = 0;
      }
      return nReturnValue;
    }


  }

#ifdef __cplusplus
}
#endif

// end of stm32h7xx_ltdc.cpp file.
