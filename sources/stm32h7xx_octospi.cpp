//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_octospi.hpp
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

#include "stm32h7xx_octospi.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  namespace OCTOSPI {

    OCTOSPI::OCTOSPI(const size_t &nDevice, const uint32_t &nBase)
    {
      std::array< uint32_t, 2> sBases = { OCTOSPI1_BASE, OCTOSPI2_BASE };
      //
      if(nBase == 0) {
	if(nDevice < sBases.size())
	  this -> setBase(sBases[ nDevice ]);
      } else
	this -> setBase(nBase);
    }

    OCTOSPI::OCTOSPI(const OCTOSPI &sSPI)
    {
      *this = sSPI;
    }

    OCTOSPI::~OCTOSPI(void)
    {
      ;
    }

    OCTOSPI &OCTOSPI::operator=(const OCTOSPI &sSPI)
    {
      this -> m_pCR = sSPI.m_pCR;
      this -> m_pDCR1 = sSPI.m_pDCR1;
      this -> m_pDCR2 = sSPI.m_pDCR2;
      this -> m_pDCR3 = sSPI.m_pDCR3;
      this -> m_pDCR4 = sSPI.m_pDCR4;
      this -> m_pSR = sSPI.m_pSR;
      this -> m_pFCR = sSPI.m_pFCR;
      this -> m_pDLR = sSPI.m_pDLR;
      this -> m_pAR = sSPI.m_pAR;
      this -> m_pDR = sSPI.m_pDR;
      this -> m_pPSMKR = sSPI.m_pPSMKR;
      this -> m_pPSMAR = sSPI.m_pPSMAR;
      this -> m_pPIR = sSPI.m_pPIR;
      this -> m_pCCR = sSPI.m_pCCR;
      this -> m_pTCR = sSPI.m_pTCR;
      this -> m_pIR = sSPI.m_pIR;
      this -> m_pABR = sSPI.m_pABR;
      this -> m_pLPTR = sSPI.m_pLPTR;
      this -> m_pWPCCR = sSPI.m_pWPCCR;
      this -> m_pWTCR = sSPI.m_pWTCR;
      this -> m_pWPIR = sSPI.m_pWPIR;
      this -> m_pWPABR = sSPI.m_pWPABR;
      this -> m_pWCCR = sSPI.m_pWCCR;
      this -> m_pWTCR = sSPI.m_pWTCR;
      this -> m_pWIR = sSPI.m_pWIR;
      this -> m_pWABR = sSPI.m_pWABR;
      this -> m_pHLCR = sSPI.m_pHLCR;
      return *this;
    }

    tOCTOSPI_CR *OCTOSPI::getCR(void)
    {
      tOCTOSPI_CR *pReturnValue = nullptr;
      //
      if(this -> getBase() != 0)
	pReturnValue = this -> m_pCR;
      return pReturnValue;
    }

    tOCTOSPI_DCR1 *OCTOSPI::getDCR1(void)
    {
      tOCTOSPI_DCR1 *pReturnValue = nullptr;
      //
      if(this -> getBase() != 0)
	pReturnValue = this -> m_pDCR1;
      return pReturnValue;
    }

    tOCTOSPI_DCR2 *OCTOSPI::getDCR2(void)
    {
      tOCTOSPI_DCR2 *pReturnValue = nullptr;
      //
      if(this -> getBase() != 0)
	pReturnValue = this -> m_pDCR2;
      return pReturnValue;
    }

    tOCTOSPI_DCR3 *OCTOSPI::getDCR3(void)
    {
      tOCTOSPI_DCR3 *pReturnValue = nullptr;
      //
      if(this -> getBase() != 0)
	pReturnValue = this -> m_pDCR3;
      return pReturnValue;
    }

    tOCTOSPI_DCR4 *OCTOSPI::getDCR4(void)
    {
      tOCTOSPI_DCR4 *pReturnValue = nullptr;
      //
      if(this -> getBase() != 0)
	pReturnValue = this -> m_pDCR4;
      return pReturnValue;
    }

    tOCTOSPI_SR *OCTOSPI::getSR(void)
    {
      tOCTOSPI_SR *pReturnValue = nullptr;
      //
      if(this -> getBase() != 0)
	pReturnValue = this -> m_pSR;
      return pReturnValue;
    }

    tOCTOSPI_FCR *OCTOSPI::getFCR(void)
    {
      tOCTOSPI_FCR *pReturnValue = nullptr;
      //
      if(this -> getBase() != 0)
	pReturnValue = this -> m_pFCR;
      return pReturnValue;
    }

    tOCTOSPI_DLR *OCTOSPI::getDLR(void)
    {
      tOCTOSPI_DLR *pReturnValue = nullptr;
      //
      if(this -> getBase() != 0)
	pReturnValue = this -> m_pDLR;
      return pReturnValue;
    }

    tOCTOSPI_AR *OCTOSPI::getAR(void)
    {
      tOCTOSPI_AR *pReturnValue = nullptr;
      //
      if(this -> getBase() != 0)
	pReturnValue = this -> m_pAR;
      return pReturnValue;
    }

    tOCTOSPI_DR *OCTOSPI::getDR(void)
    {
      tOCTOSPI_DR *pReturnValue = nullptr;
      //
      if(this -> getBase() != 0)
	pReturnValue = this -> m_pDR;
      return pReturnValue;
    }

    tOCTOSPI_PSMKR *OCTOSPI::getPSMKR(void)
    {
      tOCTOSPI_PSMKR *pReturnValue = nullptr;
      //
      if(this -> getBase() != 0)
	pReturnValue = this -> m_pPSMKR;
      return pReturnValue;
    }

    tOCTOSPI_PSMAR *OCTOSPI::getPSMAR(void)
    {
      tOCTOSPI_PSMAR *pReturnValue = nullptr;
      //
      if(this -> getBase() != 0)
	pReturnValue = this -> m_pPSMAR;
      return pReturnValue;
    }

    tOCTOSPI_PIR *OCTOSPI::getPIR(void)
    {
      tOCTOSPI_PIR *pReturnValue = nullptr;
      //
      if(this -> getBase() != 0)
	pReturnValue = this -> m_pPIR;
      return pReturnValue;
    }

    tOCTOSPI_CCR *OCTOSPI::getCCR(void)
    {
      tOCTOSPI_CCR *pReturnValue = nullptr;
      //
      if(this -> getBase() != 0)
	pReturnValue = this -> m_pCCR;
      return pReturnValue;
    }

    tOCTOSPI_TCR *OCTOSPI::getTCR(void)
    {
      tOCTOSPI_TCR *pReturnValue = nullptr;
      //
      if(this -> getBase() != 0)
	pReturnValue = this -> m_pTCR;
      return pReturnValue;
    }

    tOCTOSPI_IR *OCTOSPI::getIR(void)
    {
      tOCTOSPI_IR *pReturnValue = nullptr;
      //
      if(this -> getBase() != 0)
	pReturnValue = this -> m_pIR;
      return pReturnValue;
    }

    tOCTOSPI_ABR *OCTOSPI::getABR(void)
    {
      tOCTOSPI_ABR *pReturnValue = nullptr;
      //
      if(this -> getBase() != 0)
	pReturnValue = this -> m_pABR;
      return pReturnValue;
    }

    tOCTOSPI_LPTR *OCTOSPI::getLPTR(void)
    {
      tOCTOSPI_LPTR *pReturnValue = nullptr;
      //
      if(this -> getBase() != 0)
	pReturnValue = this -> m_pLPTR;
      return pReturnValue;
    }

    tOCTOSPI_WPCCR *OCTOSPI::getWPCR(void)
    {
      return this -> m_pWPCCR;
    }

    tOCTOSPI_WPIR *OCTOSPI::getWPIR(void)
    {
      tOCTOSPI_WPIR *pReturnValue = nullptr;
      //
      if(this -> getBase() != 0)
	pReturnValue = this -> m_pWPIR;
      return pReturnValue;
    }

    tOCTOSPI_WPABR *OCTOSPI::getWPABR(void)
    {
      tOCTOSPI_WPABR *pReturnValue = nullptr;
      //
      if(this -> getBase() != 0)
	pReturnValue = this -> m_pWPABR;
      return pReturnValue;
    }

    tOCTOSPI_WCCR *OCTOSPI::getWCCR(void)
    {
      tOCTOSPI_WCCR *pReturnValue = nullptr;
      //
      if(this -> getBase() != 0)
	pReturnValue = this -> m_pWCCR;
      return pReturnValue;
    }

    tOCTOSPI_WTCR *OCTOSPI::getWTCR(void)
    {
      tOCTOSPI_WTCR *pReturnValue = nullptr;
      //
      if(this -> getBase() != 0)
	pReturnValue = this -> m_pWTCR;
      return pReturnValue;
    }

    tOCTOSPI_HLCR *OCTOSPI::getHLCR(void)
    {
      tOCTOSPI_HLCR *pReturnValue = nullptr;
      //
      if(this -> getBase() != 0)
	pReturnValue = this -> m_pHLCR;
      return pReturnValue;
    }

    bool OCTOSPI::init(const uint8_t &nFIFOThreshold,			\
		       const tFunctionalState &sDualQuadState,		\
		       const tMemoryTypes &sMemoryType,			\
		       const uint8_t &nDeviceSize,			\
		       const uint8_t &nChipSelectHighTime,		\
		       const tFunctionalState &sFreeRunClockState,	\
		       const tClockModes &sClockMode,			\
		       const tWrapSizes &sWrapSize,			\
		       const uint8_t &nClockPrescaler,			\
		       const tSampleShifts &sSampleShift,		\
		       const tFunctionalState &sDHQCState,		\
		       const tDelayHoldQuarterCycles &sDHQC,		\
		       const uint8_t &nChipSelectBoundary)
    {
      bool bReturnValue = false;
      uint16_t nTimeout;
      tOCTOSPI_CR sTempCR;
      tOCTOSPI_DCR1 sTempDCR1;
      //
      nTimeout = 0;
      while((this-> m_pSR -> BUSY == 1) && (nTimeout < 0xffff))
	++nTimeout;
      if(nTimeout < 0xffff) {

	// Disable OCTOSPI.
	sTempCR.CR = this -> m_pCR -> CR;
	sTempCR.EN = 0;
	this -> m_pCR -> CR = sTempCR.CR;

	// Configure FIFO threshold, Dual Quad Memory Configuration.
	sTempCR.CR = this -> m_pCR -> CR;
	sTempCR.FTHRES = (nFIFOThreshold & 0b11111);
	sTempCR.DMM = (sDualQuadState == ENABLE ? 1 : 0);
	this -> m_pCR -> CR = sTempCR.CR;

	// Configure memory type, device size, Chip Select High Time.
	sTempDCR1.DCR1 = this -> m_pDCR1 -> DCR1;
	sTempDCR1.MTYP = sMemoryType;
	sTempDCR1.DEVSIZE = (nDeviceSize & 0b11111);
	sTempDCR1.CSHT = (nChipSelectHighTime & 0b111111);
	sTempDCR1.FRCK = (sFreeRunClockState == ENABLE ? 1 : 0);
	sTempDCR1.CKMODE = (sClockMode == OCTOSPI_CLOCK_MODE_3 ? 1 : 0);
	this -> m_pDCR1 -> DCR1 = sTempDCR1.DCR1;

	// Enable OCTOSPI.
	sTempCR.CR = this -> m_pCR -> CR;
	sTempCR.EN = 1;
	this -> m_pCR -> CR = sTempCR.CR;

	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool OCTOSPI::deinit(void)
    {
      bool bReturnValue = false;
      ;
      return bReturnValue;
    }

    bool OCTOSPI::enableInterrupt(const uint8_t &nMask)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	this -> m_pCR -> CR = ((nMask & 0b11111) << 16);
	bReturnValue = true;
      }
      return bReturnValue;
    }

  }

#ifdef __cplusplus
}
#endif

// end of stm32h7xx_octospi.cpp file.
