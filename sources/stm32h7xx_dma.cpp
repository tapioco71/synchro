//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_dma.cpp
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

#include "stm32h7xx_dma.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  // Globals.
  extern uint32_t nLocalTime;
  extern LOG::log< LOG_QUEUE_DEPTH > sSystemLogs;

  //
  extern void HardFault_Handler(void);

  namespace DMA {

    DMA::DMA(const uint32_t &nBase)
    {
      if(nBase != 0)
        setBase(nBase);
      else
        setBase(DMA1_BASE);
      if(getBase()) {
        this -> m_pLISR = reinterpret_cast<tDMA_LISR *>((*this)[ DMA_LISR ]);
	this -> m_pHISR = reinterpret_cast<tDMA_HISR *>((*this)[ DMA_HISR ]);
	this -> m_pLIFCR = reinterpret_cast<tDMA_LIFCR *>((*this)[ DMA_LIFCR ]);
	this -> m_pHIFCR = reinterpret_cast<tDMA_HIFCR *>((*this)[ DMA_HIFCR ]);
        for(size_t i = 0; i < 8; i++) {
          this -> m_sSCR[ i ] = reinterpret_cast< tDMA_SCR * >((*this)[ DMA_S0CR + i * 0x18 ]);
          this -> m_sSNDTR[ i ] = reinterpret_cast< tDMA_SNDTR * >((*this)[ DMA_S0NDTR + i * 0x18 ]);
          this -> m_sSPAR[ i ] = reinterpret_cast< tDMA_SPAR * >((*this)[ DMA_S0PAR + i * 0x18 ]);
          this -> m_sSM0AR[ i ] = reinterpret_cast< tDMA_SM0AR * >((*this)[ DMA_S0M0AR + i * 0x18 ]);
          this -> m_sSM1AR[ i ] = reinterpret_cast< tDMA_SM1AR * >((*this)[ DMA_S0M1AR + i * 0x18 ]);
          this -> m_sSFCR[ i ] = reinterpret_cast< tDMA_SFCR * >((*this)[ DMA_S0FCR + i * 0x18 ]);
        }
      } else {
        this -> m_pLISR = nullptr;
	this -> m_pHISR = nullptr;
        this -> m_pLIFCR = nullptr;
	this -> m_pHIFCR = nullptr;
        for(size_t i = 0; i < 8; i++) {
          this -> m_sSCR[ i ] = nullptr;
          this -> m_sSNDTR[ i ] = nullptr;
          this -> m_sSPAR[ i ] = nullptr;
          this -> m_sSM0AR[ i ] = nullptr;
          this -> m_sSM1AR[ i ] = nullptr;
          this -> m_sSFCR[ i ] = nullptr;
        }
      }
    }

    DMA::DMA(const DMA &sDMA)
    {
      *this = sDMA;
    }

    DMA::~DMA()
    {
    }

    DMA &DMA::operator=(const DMA &sDMA)
    {
      this -> m_pLISR = sDMA.m_pLISR;
      this -> m_pHISR = sDMA.m_pHISR;
      this -> m_pLIFCR = sDMA.m_pLIFCR;
      this -> m_pHIFCR = sDMA.m_pHIFCR;
      std::copy(std::begin(sDMA.m_sSCR), std::end(sDMA.m_sSCR), std::begin(this -> m_sSCR));
      std::copy(std::begin(sDMA.m_sSNDTR), std::end(sDMA.m_sSNDTR), std::begin(this -> m_sSNDTR));
      std::copy(std::begin(sDMA.m_sSPAR), std::end(sDMA.m_sSPAR), std::begin(this -> m_sSPAR));
      std::copy(std::begin(sDMA.m_sSM0AR), std::end(sDMA.m_sSM0AR), std::begin(this -> m_sSM0AR));
      std::copy(std::begin(sDMA.m_sSM1AR), std::end(sDMA.m_sSM1AR), std::begin(this -> m_sSM1AR));
      std::copy(std::begin(sDMA.m_sSFCR), std::end(sDMA.m_sSFCR), std::begin(this -> m_sSFCR));
      return *this;
    }

    tDMA_LISR *DMA::getLISR(void)
    {
      tDMA_LISR *pReturnValue = nullptr;
      //
      try {
        if(getBase()) {
          pReturnValue = this -> m_pLISR;
        } else {
	  LOG::tLog sMessage = {
	    0UL,				\
	    nLocalTime,				\
	    "DMA::getLISR",			\
	    "no DMA",				\
	    nullptr,				\
	    LOG::LOG_ERROR
	  };
          throw(sMessage);
	}
      }
      catch(LOG::tLog &sMessage) {
        sSystemLogs.push(sMessage);
      }
      return pReturnValue;
    }

    tDMA_HISR *DMA::getHISR(void)
    {
      tDMA_HISR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pHISR;
      }
      return pReturnValue;
    }

    tDMA_LIFCR *DMA::getLIFCR(void)
    {
      tDMA_LIFCR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pLIFCR;
      }
      return pReturnValue;
    }

    tDMA_HIFCR *DMA::getHIFCR(void)
    {
      tDMA_HIFCR *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pHIFCR;
      }
      return pReturnValue;
    }

    tDMA_SCR *DMA::getSCR(const size_t &nIndex)
    {
      tDMA_SCR *pReturnValue = nullptr;
      //
      if(getBase())
	if(nIndex < this -> m_sSCR.size())
	  pReturnValue = this -> m_sSCR[ nIndex ];
      return pReturnValue;
    }

    std::array< tDMA_SCR *, 8 > DMA::getSCRArray(void)
    {
      return this -> m_sSCR;
    }

    tDMA_SNDTR *DMA::getSNDTR(const size_t &nIndex)
    {
      tDMA_SNDTR *pReturnValue = nullptr;
      //
      if(getBase())
	if(nIndex < this -> m_sSNDTR.size())
	  pReturnValue = this -> m_sSNDTR[ nIndex ];
      return pReturnValue;
    }

    std::array< tDMA_SNDTR *, 8 > DMA::getSNDTRArray(void)
    {
      return this -> m_sSNDTR;
    }

    tDMA_SPAR *DMA::getSPAR(const size_t &nIndex)
    {
      tDMA_SPAR *pReturnValue = nullptr;
      //
      if(getBase())
	if(nIndex < this -> m_sSPAR.size())
	  pReturnValue = this -> m_sSPAR[ nIndex ];
      return pReturnValue;
    }

    std::array< tDMA_SPAR *, 8 > DMA::getSPARArray(void)
    {
      return this -> m_sSPAR;
    }

    tDMA_SM0AR *DMA::getSM0AR(const size_t &nIndex)
    {
      tDMA_SM0AR *pReturnValue = nullptr;
      //
      if(getBase())
	if(nIndex < this -> m_sSM0AR.size())
	  pReturnValue = this -> m_sSM0AR[ nIndex ];
      return pReturnValue;
    }

    std::array< tDMA_SM0AR *, 8 > DMA::getSM0ARArray(void)
    {
      return this -> m_sSM0AR;
    }

    tDMA_SM1AR *DMA::getSM1AR(const size_t &nIndex)
    {
      tDMA_SM1AR *pReturnValue = nullptr;
      //
      if(getBase())
	if(nIndex < this -> m_sSM1AR.size())
	  pReturnValue = this -> m_sSM1AR[ nIndex ];
      return pReturnValue;
    }

    std::array< tDMA_SM1AR *, 8 > DMA::getSM1ARArray(void)
    {
      return this -> m_sSM1AR;
    }

    tDMA_SFCR *DMA::getSFCR(const size_t &nIndex)
    {
      tDMA_SFCR *pReturnValue = nullptr;
      //
      if(getBase())
	if(nIndex < this -> m_sSFCR.size())
	  pReturnValue = this -> m_sSFCR[ nIndex ];
      return pReturnValue;
    }

    std::array< tDMA_SFCR *, 8 > DMA::getSFCRArray(void)
    {
      return this -> m_sSFCR;
    }

    bool DMA::init(std::list<tChannel> sChannels)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
	tDMA_SCR sTempSCR;
	tDMA_SNDTR sTempSNDTR;
	tDMA_SPAR sTempSPAR;
	tDMA_SM0AR sTempSM0AR;
	tDMA_SM1AR sTempSM1AR;
	tDMA_SFCR sTempSFCR;
	for(std::list<tChannel>::iterator nI = sChannels.begin();	\
	    nI != sChannels.end();					\
	    nI++) {
	  sTempSCR.SCR = this -> m_sSCR[ nI -> m_nChannelNumber ] -> SCR;
	  sTempSNDTR.SNDTR = this -> m_sSNDTR[ nI -> m_nChannelNumber ] -> SNDTR;
	  sTempSPAR.SPAR = this -> m_sSPAR[ nI -> m_nChannelNumber ] -> SPAR;
	  sTempSM0AR.SM0AR = this -> m_sSM0AR[ nI -> m_nChannelNumber ] -> SM0AR;
	  sTempSM1AR.SM1AR = this -> m_sSM1AR[ nI -> m_nChannelNumber ] -> SM1AR;
	  sTempSFCR.SFCR = this -> m_sSFCR[ nI -> m_nChannelNumber ] -> SFCR;
	  //
	  sTempSCR.DMEIE = nI -> m_sDirectModeErrorInterruptState;
	  sTempSCR.TEIE = nI -> m_sTransferCompleteInterruptState;
	  sTempSCR.HTIE = nI -> m_sHalfTransferInterruptState;
	  sTempSCR.TCIE = nI -> m_sTransferCompleteInterruptState;
	  sTempSCR.PFCTRL = nI -> m_sPeripheralFlowControllerState;
	  sTempSCR.DIR = nI -> m_sDataTransferDirection;
	  sTempSCR.CIRC = nI -> m_sCircularModeState;
	  sTempSCR.PINC = nI -> m_sPeripheralIncrementMode;
	  sTempSCR.MINC = nI -> m_sMemoryIncrementMode;
	  sTempSCR.PSIZE = nI -> m_sPeripheralDataSize;
	  sTempSCR.MSIZE = nI -> m_sMemoryDataSize;
	  sTempSCR.PINCOS = nI -> m_sPeripheralIncrementOffsetSize;
	  sTempSCR.PL = nI -> m_sPriorityLevel;
	  sTempSCR.DBM = nI -> m_sDoubleBufferModeState;
	  sTempSCR.CT = nI -> m_sCurrentTarget;
	  sTempSCR.TRBUFF = nI -> m_sBufferableTransferState;
	  sTempSCR.PBURST = nI -> m_sPeripheralBurstTransferConfiguration;
	  sTempSCR.MBURST = nI -> m_sMemoryBurstTransferConfiguration;
	  sTempSNDTR.NDT = nI -> m_nNumberOfDataItemsToTransfer;
	  sTempSPAR.PAR = (uint32_t) nI -> m_pPeripheralAddress;
	  sTempSM0AR.M0A = (uint32_t) nI -> m_pMemoryAddress0;
	  sTempSM1AR.M1A = (uint32_t) nI -> m_pMemoryAddress1;
	  sTempSFCR.FTH = nI -> m_sFIFOThresholdSelections;
	  sTempSFCR.DMDIS = !nI -> m_sDirectModeState;
	  sTempSFCR.FEIE = nI -> m_sFIFOErrorInterruptState;
	  //
	  this -> m_sSFCR[ nI -> m_nChannelNumber ] -> SFCR = sTempSFCR.SFCR;
	  this -> m_sSM1AR[ nI -> m_nChannelNumber ] -> SM1AR = sTempSM1AR.SM1AR;
	  this -> m_sSM0AR[ nI -> m_nChannelNumber ] -> SM0AR = sTempSM0AR.SM0AR;
	  this -> m_sSPAR[ nI -> m_nChannelNumber ] -> SPAR = sTempSPAR.SPAR;
	  this -> m_sSNDTR[ nI -> m_nChannelNumber ] -> SNDTR = sTempSNDTR.SNDTR;
	  this -> m_sSCR[ nI -> m_nChannelNumber ] -> SCR = sTempSCR.SCR;
	}
	bReturnValue = true;
      }
      return bReturnValue;
    }

    /*
     * brief:  Deinitializes the DMA peripheral registers to their default reset values.
     * param:  None
     * retval: None
     */
    bool DMA::deInit(const tDMAChannels &sChannel)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
	assert_param(IS_DMA_CHANNEL(sChannel));
	// to be done.
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool DMA::setState(const tDMAChannels &sChannel, \
                        const tFunctionalState &sState)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
	if(sChannel < 8) {
	  assert_param(IS_DMA_CHANNEL(sChannel));
	  assert_param(IS_FUNCTIONAL_STATE(sState));
	  tDMA_SCR sTempSCR;
	  sTempSCR.SCR = this -> m_sSCR[ sChannel ] -> SCR;
	  sTempSCR.EN = sState;
	  this -> m_sSCR[ sChannel ] -> SCR = sTempSCR.SCR;
	  bReturnValue = true;
	}
      }
      return bReturnValue;
    }

  }

#ifdef __cplusplus
}
#endif

// end of stm32h7xx_dma.cpp file.
