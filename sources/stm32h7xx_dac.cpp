//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_dac.cpp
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

#include "stm32h7xx_dac.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  // Globals.
  extern uint32_t nLocalTime;
  extern LOG::log< LOG_QUEUE_DEPTH > sSystemLogs;

  //
  extern void HardFault_Handler(void);

  namespace DAC {

    DAC::DAC(const uint32_t &nBase)
    {
      if(nBase != 0)
        setBase(nBase);
      else
        setBase(DAC_BASE);
      if(getBase()) {
        size_t j;
        this -> m_pCR = reinterpret_cast<tDAC_CR *>((*this)[ DAC_CR ]);
        this -> m_pSWTRGR = reinterpret_cast<tDAC_SWTRGR *>((*this)[ DAC_SWTRGR ]);
        this -> m_pDHR12R1 = reinterpret_cast<tDAC_DHR12R1 *>((*this)[ DAC_DHR12R1 ]);
        this -> m_pDHR12L1 = reinterpret_cast<tDAC_DHR12L1 *>((*this)[ DAC_DHR12L1 ]);
        this -> m_pDHR8R1 = reinterpret_cast<tDAC_DHR8R1 *>((*this)[ DAC_DHR8R1 ]);
        this -> m_pDHR12R2 = reinterpret_cast<tDAC_DHR12R2 *>((*this)[ DAC_DHR12R2 ]);
        this -> m_pDHR12L2 = reinterpret_cast<tDAC_DHR12L2 *>((*this)[ DAC_DHR12L2 ]);
        this -> m_pDHR8R2 = reinterpret_cast<tDAC_DHR8R2 *>((*this)[ DAC_DHR8R2 ]);
        this -> m_pDHR12RD = reinterpret_cast<tDAC_DHR12RD *>((*this)[ DAC_DHR12RD ]);
        this -> m_pDHR12LD = reinterpret_cast<tDAC_DHR12LD *>((*this)[ DAC_DHR12LD ]);
        this -> m_pDHR8RD = reinterpret_cast<tDAC_DHR8RD *>((*this)[ DAC_DHR8RD ]);
        j = 0;
        for(int32_t i = DAC_DOR1; i <= DAC_DOR2; i += 4)
          this -> m_sDOR[ j++ ] = reinterpret_cast< tDAC_DOR * >((*this)[ i ]);
        this -> m_pSR = reinterpret_cast<tDAC_SR *>((*this)[ DAC_SR ]);
        this -> m_pCCR = reinterpret_cast<tDAC_CCR *>((*this)[ DAC_CCR ]);
        this -> m_pMCR = reinterpret_cast<tDAC_MCR *>((*this)[ DAC_MCR ]);
        j = 0;
        for(int32_t i = DAC_SHSR1; i <= DAC_SHSR2; i += 4) {
          this -> m_sSHSR[ j ] = reinterpret_cast< tDAC_SHSR * >((*this)[ i ]);
          ++j;
        }
        this -> m_pSHHR = reinterpret_cast<tDAC_SHHR *>((*this)[ DAC_SHHR ]);
        this -> m_pSHRR = reinterpret_cast<tDAC_SHRR *>((*this)[ DAC_SHRR ]);
      } else {
        this -> m_pCR = nullptr;
        this -> m_pSWTRGR = nullptr;
        this -> m_pDHR12R1 = nullptr;
        this -> m_pDHR12L1 = nullptr;
        this -> m_pDHR8R1 = nullptr;
        this -> m_pDHR12R2 = nullptr;
        this -> m_pDHR12L2 = nullptr;
        this -> m_pDHR8R2 = nullptr;
        this -> m_pDHR12RD = nullptr;
        this -> m_pDHR12LD = nullptr;
        this -> m_pDHR8RD = nullptr;
        for(size_t i = 0; i < 2; i++)
          this -> m_sDOR[ i ] = nullptr;
        this -> m_pSR = nullptr;
        this -> m_pCCR = nullptr;
        this -> m_pMCR = nullptr;
        for(size_t i = 0; i < 2; i++)
          this -> m_sSHSR[ i ] = nullptr;
        this -> m_pSHHR = nullptr;
        this -> m_pSHRR = nullptr;
      }
    }

    DAC::DAC(const DAC &sDAC)
    {
      *this = sDAC;
    }

    DAC::~DAC()
    {
    }

    DAC &DAC::operator=(const DAC &sDAC)
    {
      this -> m_pCR = sDAC.m_pCR;
      this -> m_pSWTRGR = sDAC.m_pSWTRGR;
      this -> m_pDHR12R1 = sDAC.m_pDHR12R1;
      this -> m_pDHR12L1 = sDAC.m_pDHR12L1;
      this -> m_pDHR8R1 = sDAC.m_pDHR8R1;
      this -> m_pDHR12R2 = sDAC.m_pDHR12R2;
      this -> m_pDHR12L2 = sDAC.m_pDHR12L2;
      this -> m_pDHR8R2 = sDAC.m_pDHR8R2;
      this -> m_pDHR12RD = sDAC.m_pDHR12RD;
      this -> m_pDHR12LD = sDAC.m_pDHR12LD;
      this -> m_pDHR8RD = sDAC.m_pDHR8RD;
      std::copy(std::begin(sDAC.m_sDOR), std::end(sDAC.m_sDOR), std::begin(this -> m_sDOR));
      this -> m_pSR = sDAC.m_pSR;
      this -> m_pCCR = sDAC.m_pCCR;
      this -> m_pMCR = sDAC.m_pMCR;
      std::copy(std::begin(sDAC.m_sSHSR), std::end(sDAC.m_sSHSR), std::begin(this -> m_sSHSR));
      this -> m_pSHHR = sDAC.m_pSHHR;
      this -> m_pSHRR = sDAC.m_pSHRR;
      return *this;
    }

    tDAC_CR *DAC::getCR(void)
    {
      tDAC_CR *pReturnValue = nullptr;
      //
      if(getBase())
	pReturnValue = this -> m_pCR;
      return pReturnValue;
    }

    tDAC_SWTRGR *DAC::getSWTRGR(void)
    {
      tDAC_SWTRGR *pReturnValue = nullptr;
      //
      if(getBase())
	pReturnValue = this -> m_pSWTRGR;
      return pReturnValue;
    }

    tDAC_DHR12R1 *DAC::getDHR12R1(void)
    {
      tDAC_DHR12R1 *pReturnValue = nullptr;
      //
      if(getBase())
	pReturnValue = this -> m_pDHR12R1;
      return pReturnValue;
    }

    tDAC_DHR12L1 *DAC::getDHR12L1(void)
    {
      tDAC_DHR12L1 *pReturnValue = nullptr;
      //
      if(getBase())
	pReturnValue = this -> m_pDHR12L1;
      return pReturnValue;
    }

    tDAC_DHR8R1 *DAC::getDHR8R1(void)
    {
      tDAC_DHR8R1 *pReturnValue = nullptr;
      //
      if(getBase())
	pReturnValue = this -> m_pDHR8R1;
      return pReturnValue;
    }

    tDAC_DHR12R2 *DAC::getDHR12R2(void)
    {
      tDAC_DHR12R2 *pReturnValue = nullptr;
      //
      if(getBase())
	pReturnValue = this -> m_pDHR12R2;
      return pReturnValue;
    }

    tDAC_DHR12L2 *DAC::getDHR12L2(void)
    {
      tDAC_DHR12L2 *pReturnValue = nullptr;
      //
      if(getBase())
	pReturnValue = this -> m_pDHR12L2;
      return pReturnValue;
    }

    tDAC_DHR8R2 *DAC::getDHR8R2(void)
    {
      tDAC_DHR8R2 *pReturnValue = nullptr;
      //
      if(getBase())
	pReturnValue = this -> m_pDHR8R2;
      return pReturnValue;
    }

    tDAC_DHR12RD *DAC::getDHR12RD(void)
    {
      tDAC_DHR12RD *pReturnValue = nullptr;
      //
      if(getBase())
	pReturnValue = this -> m_pDHR12RD;
      return pReturnValue;
    }

    tDAC_DHR12LD *DAC::getDHR12LD(void)
    {
      tDAC_DHR12LD *pReturnValue = nullptr;
      //
      if(getBase())
	pReturnValue = this -> m_pDHR12LD;
      return pReturnValue;
    }

    tDAC_DHR8RD *DAC::getDHR8RD(void)
    {
      tDAC_DHR8RD *pReturnValue = nullptr;
      //
      if(getBase())
	pReturnValue = this -> m_pDHR8RD;
      return pReturnValue;
    }

    tDAC_DOR *DAC::getDOR(const size_t &nIndex)
    {
      tDAC_DOR *pReturnValue = nullptr;
      //
      if(getBase())
	if(nIndex < this -> m_sDOR.size())
	  pReturnValue = this -> m_sDOR[ nIndex ];
      return pReturnValue;
    }

    std::array< tDAC_DOR *, 2 > DAC::getDORArray(void)
    {
      return this -> m_sDOR;
    }

    tDAC_SR *DAC::getSR(void)
    {
      tDAC_SR *pReturnValue = nullptr;
      //
      if(getBase())
	pReturnValue = this -> m_pSR;
      return pReturnValue;
    }

    tDAC_CCR *DAC::getCCR(void)
    {
      tDAC_CCR *pReturnValue = nullptr;
      //
      if(getBase())
	pReturnValue = this -> m_pCCR;
      return pReturnValue;
    }

    tDAC_MCR *DAC::getMCR(void)
    {
      tDAC_MCR *pReturnValue = nullptr;
      //
      if(getBase())
	pReturnValue = this -> m_pMCR;
      return pReturnValue;
    }

    tDAC_SHSR *DAC::getSHSR(const size_t &nIndex)
    {
      tDAC_SHSR *pReturnValue = nullptr;
      //
      if(getBase())
	if(nIndex < this -> m_sSHSR.size())
	  pReturnValue = this -> m_sSHSR[ nIndex ];
      return pReturnValue;
    }

    std::array< tDAC_SHSR *, 2 > DAC::getSHSRArray(void)
    {
      return this -> m_sSHSR;
    }

    tDAC_SHHR *DAC::getSHHR(void)
    {
      tDAC_SHHR *pReturnValue = nullptr;
      //
      if(getBase())
	pReturnValue = this -> m_pSHHR;
      return pReturnValue;
    }

    tDAC_SHRR *DAC::getSHRR(void)
    {
      tDAC_SHRR *pReturnValue = nullptr;
      //
      if(getBase())
	pReturnValue = this -> m_pSHRR;
      return pReturnValue;
    }

    bool DAC::init(const tDACs &sDAC,                                   \
                   const tFunctionalState &sTriggerState,               \
                   const tTriggerSelections &sTriggerSelection,         \
                   const tWaveforms &sWaveform,                         \
                   const tLFSRTriangleAmplitudes &sLFSRTriangleAmplitude, \
                   const tFunctionalState &sDMAState,                   \
                   const tFunctionalState &sDMAUnderrunInterruptState,  \
                   const tFunctionalState &sCalibrationState,           \
                   const tChannelModes &sChannelMode)
    {
      bool bReturnValue = false;
      tDAC_CR sTempCR;
      tDAC_MCR sTempMCR;
      //
      if(getBase()) {
	sTempCR.CR = this -> m_pCR -> CR;
	sTempMCR.MCR = this -> m_pMCR -> MCR;
	switch(sDAC) {
	case DAC1:
	  sTempCR.EN1 = 0;
	  this -> m_pCR -> CR = sTempCR.CR;
	  sTempCR.TEN1 = sTriggerState;
	  sTempCR.TSEL1 = sTriggerSelection;
	  sTempCR.WAVE1 = sWaveform;
	  sTempCR.MAMP1 = sLFSRTriangleAmplitude;
	  sTempCR.DMAEN1 = sDMAState;
	  sTempCR.DMAUDRIE1 = sDMAUnderrunInterruptState;
	  sTempCR.CEN1 = sCalibrationState;
	  sTempMCR.MODE1 = sChannelMode;
	  break;

	case DAC2:
	  sTempCR.EN2 = 0;
	  this -> m_pCR -> CR = sTempCR.CR;
	  sTempCR.TEN2 = sTriggerState;
	  sTempCR.TSEL2 = sTriggerSelection;
	  sTempCR.WAVE2 = sWaveform;
	  sTempCR.MAMP2 = sLFSRTriangleAmplitude;
	  sTempCR.DMAEN2 = sDMAState;
	  sTempCR.DMAUDRIE2 = sDMAUnderrunInterruptState;
	  sTempCR.CEN2 = sCalibrationState;
	  sTempMCR.MODE2 = sChannelMode;
	  break;

	default:
	  ;
	  break;
	}
	this -> m_pMCR -> MCR = sTempMCR.MCR;
	this -> m_pCR -> CR = sTempCR.CR;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    /*
     * brief:  Deinitializes the DAC peripheral registers to their default reset values.
     * param:  None
     * retval: None
     */
    bool DAC::deInit(const tDACs &sDAC)
    {
      bool bReturnValue = false;
      tDAC_CR sTempCR;
      tDAC_SWTRGR sTempSWTRGR;
      tDAC_MCR sTempMCR;
      tDAC_SHHR sTempSHHR;
      tDAC_SHRR sTempSHRR;
      //
      if(getBase()) {
	sTempCR.CR = this -> m_pCR -> CR;
	sTempSWTRGR.SWTRGR = this -> m_pSWTRGR -> SWTRGR;
	sTempMCR.MCR = this -> m_pMCR -> MCR;
	sTempSHHR.SHHR = this -> m_pSHHR -> SHHR;
	sTempSHRR.SHRR = this -> m_pSHRR -> SHRR;
	for(uint8_t i = 1; i <= 8; i <<= 1) {
	  switch(sDAC & i) {
	  case DAC1:
	    sTempCR.CR &= 0xffff0000;
	    sTempSWTRGR.SWTRGR &= 0b10;
	    sTempMCR.MCR &= 0x00070000;
	    this -> m_sSHSR[ 0 ] -> SHSR = 0;
	    sTempSHHR.THOLD1 = 1;
	    sTempSHRR.TREFRESH1 = 1;
	    break;

	  case DAC2:
	    sTempCR.CR &= 0x0000ffff;
	    sTempSWTRGR.SWTRGR &= 0b01;
	    sTempMCR.MCR &= 0x00000007;
	    this -> m_sSHSR[ 1 ] -> SHSR = 0;
	    sTempSHHR.THOLD2 = 1;
	    sTempSHRR.TREFRESH2 = 1;
	    break;
	  }
	}
	this -> m_pSHRR -> SHRR = sTempSHRR.SHRR;
	this -> m_pSHHR -> SHHR = sTempSHHR.SHHR;
	this -> m_pMCR -> MCR = sTempMCR.MCR;
	this -> m_pSWTRGR -> SWTRGR = sTempSWTRGR.SWTRGR;
	this -> m_pCR -> CR = sTempCR.CR;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool DAC::setState(const tDACs &sDAC, const tFunctionalState &sNewState)
    {
      bool bReturnValue = false;
      tDAC_CR sTempCR;
      //
      if(getBase()) {
	assert_param(IS_DAC_NAME(sDAC));
	assert_param(IS_FUNCTIONAL_STATE(sNewState));
	sTempCR.CR = this -> m_pCR -> CR;
	for(uint8_t i = 1; i <= 8; i <<= 1) {
	  switch(sDAC & i) {
	  case DAC_NONE:
	    ;
	    break;

	  case DAC1:
	    sTempCR.EN1 = sNewState;
	    break;

	  case DAC2:
	    sTempCR.EN2 = sNewState;
	    break;
	  }
	}
	this -> m_pCR -> CR = sTempCR.CR;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool DAC::writeDataRight(const tDACs &sDAC, const uint16_t &nData)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
	assert_param(IS_DAC_NAME(sDAC));
	tDAC_DHR12R1 sTempDHR12R1;
	tDAC_DHR12R2 sTempDHR12R2;
	for(uint8_t i = 1; i <= 8; i <<= 1) {
	  switch(sDAC & i) {
	  case DAC_NONE:
	    ;
	    break;

	  case DAC1:
	    sTempDHR12R1.DHR12R1 = this -> m_pDHR12R1 -> DHR12R1;
	    sTempDHR12R1.DACC1DHR = (nData & 0b111111111111);
	    this -> m_pDHR12R1 -> DHR12R1 = sTempDHR12R1.DHR12R1;
	    break;

	  case DAC2:
	    sTempDHR12R2.DHR12R2 = this -> m_pDHR12R2 -> DHR12R2;
	    sTempDHR12R2.DACC2DHR = (nData & 0b111111111111);
	    this -> m_pDHR12R2 -> DHR12R2 = sTempDHR12R2.DHR12R2;
	    break;
	  }
	}
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool DAC::writeDataLeft(const tDACs &sDAC, const uint16_t &nData)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
	assert_param(IS_DAC_NAME(sDAC));
	tDAC_DHR12L1 sTempDHR12L1;
	tDAC_DHR12L2 sTempDHR12L2;
	switch(sDAC) {
	case DAC_NONE:
	  ;
	  break;

	case DAC1:
	  sTempDHR12L1.DHR12L1 = this -> m_pDHR12L1 -> DHR12L1;
	  sTempDHR12L1.DACC1DHR = (nData & 0b111111111111);
	  this -> m_pDHR12L1 -> DHR12L1 = sTempDHR12L1.DHR12L1;
	  bReturnValue = true;
	  break;

	case DAC2:
	  sTempDHR12L2.DHR12L2 = this -> m_pDHR12L2 -> DHR12L2;
	  sTempDHR12L2.DACC2DHR = (nData & 0b111111111111);
	  this -> m_pDHR12L2 -> DHR12L2 = sTempDHR12L2.DHR12L2;
	  bReturnValue = true;
	  break;
	}
      }
      return bReturnValue;
    }

  }

#ifdef __cplusplus
}
#endif

// end of stm32h7xx_dac.cpp file.
