//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_mdma.cpp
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

#include "stm32h7xx_mdma.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  extern uint32_t nLocalTime;
  extern queue<tError, ERRORS_QUEUE_DEPTH> sSystemErrors;
  extern void HardFault_Handler(void);

  namespace MDMA {

    MDMA::MDMA(const uint32_t &nBase)
    {
      if(this -> nBase != 0)
        this -> setBase(nBase);
      else
        this -> setBase(MDMA_BASE);
      if(this -> getBase()) {
        this -> m_pGISR0 = reinterpret_cast<tMDMA_GISR0 *>((*this)[ MDMA_GISR0 ]);
        for(size_t i = 0; i < 16; i++) {
          this -> m_pCISR[ i ] = reinterpret_cast<tMDMA_CISR *>((*this)[ MDMA_C0ISR + i * 0x40 ]);
          this -> m_pCIFCR[ i ] = reinterpret_cast<tMDMA_CIFCR *>((*this)[ MDMA_C0IFCR + i * 0x40 ]);
          this -> m_pCESR[ i ] = reinterpret_cast<tMDMA_CESR *>((*this)[ MDMA_C0ESR + i * 0x40 ]);
          this -> m_pCCR[ i ] = reinterpret_cast<tMDMA_CCR *>((*this)[ MDMA_C0CR + i * 0x40 ]);
          this -> m_pCTCR[ i ] = reinterpret_cast<tMDMA_CTCR *>((*this)[ MDMA_C0TCR + i * 0x40 ]);
          this -> m_pCBNDTR[ i ] = reinterpret_cast<tMDMA_CBNDTR *>((*this)[ MDMA_C0BNDTR + i * 0x40 ]);
          this -> m_pCSAR[ i ] = reinterpret_cast<tMDMA_CSAR *>((*this)[ MDMA_C0SAR + i * 0x40 ]);
          this -> m_pCDAR[ i ] = reinterpret_cast<tMDMA_CDAR *>((*this)[ MDMA_C0DAR + i * 0x40 ]);
          this -> m_pCBRUR[ i ] = reinterpret_cast<tMDMA_CBRUR *>((*this)[ MDMA_C0BRUR + i * 0x40 ]);
          this -> m_pCLAR[ i ] = reinterpret_cast<tMDMA_CLAR *>((*this)[ MDMA_C0LAR + i * 0x40 ]);
          this -> m_pCTBR[ i ] = reinterpret_cast<tMDMA_CTBR *>((*this)[ MDMA_C0TBR + i * 0x40 ]);
          this -> m_pCMAR[ i ] = reinterpret_cast<tMDMA_CMAR *>((*this)[ MDMA_C0MAR + i * 0x40 ]);
          this -> m_pCMDR[ i ] = reinterpret_cast<tMDMA_CMDR *>((*this)[ MDMA_C0MDR + i * 0x40 ]);
        }
      } else {
        this -> m_pGISR0 = nullptr;
        for(size_t i = 0; i < 16; i++) {
          this -> m_pCISR[ i ] = nullptr;
          this -> m_pCIFCR[ i ] = nullptr;
          this -> m_pCESR[ i ] = nullptr;
          this -> m_pCCR[ i ] = nullptr;
          this -> m_pCTCR[ i ] = nullptr;
          this -> m_pCBNDTR[ i ] = nullptr;
          this -> m_pCSAR[ i ] = nullptr;
          this -> m_pCDAR[ i ] = nullptr;
          this -> m_pCBRUR[ i ] = nullptr;
          this -> m_pCLAR[ i ] = nullptr;
          this -> m_pCTBR[ i ] = nullptr;
          this -> m_pCMAR[ i ] = nullptr;
          this -> m_pCMDR[ i ] = nullptr;
        }
      }
    }

    MDMA::MDMA(const MDMA &sMDMA)
    {
      *this = sMDMA;
    }

    MDMA::~MDMA()
    {
    }

    MDMA &MDMA::operator=(const MDMA &sMDMA)
    {
      this -> m_pGISR0 = sMDMA.m_pGISR0;
      for(size_t i = 0; i < 16; i++) {
        this -> m_pCISR[ i ] = sMDMA.m_pCISR[ i ];
        this -> m_pCIFCR[ i ] = sMDMA.m_pCIFCR[ i ];
        this -> m_pCESR[ i ] = sMDMA.m_pCESR[ i ];
        this -> m_pCCR[ i ] = sMDMA.m_pCCR[ i ];
        this -> m_pCTCR[ i ] = sMDMA.m_pCTCR[ i ];
        this -> m_pCBNDTR[ i ] = sMDMA.m_pCBNDTR[ i ];
        this -> m_pCSAR[ i ] = sMDMA.m_pCSAR[ i ];
        this -> m_pCDAR[ i ] = sMDMA.m_pCDAR[ i ];
        this -> m_pCBRUR[ i ] = sMDMA.m_pCBRUR[ i ];
        this -> m_pCLAR[ i ] = sMDMA.m_pCLAR[ i ];
        this -> m_pCTBR[ i ] = sMDMA.m_pCTBR[ i ];
        this -> m_pCMAR[ i ] = sMDMA.m_pCMAR[ i ];
        this -> m_pCMDR[ i ] = sMDMA.m_pCMDR[ i ];
      }
      return *this;
    }

    tMDMA_GISR0 *MDMA::getGISR0(void)
    {
      tMDMA_GISR0 *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pGISR0;
      }
      return pReturnValue;
    }

    tMDMA_CISR *MDMA::getCISR(const size_t &n)
    {
      tMDMA_CISR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	if(n < 16) {
	  pReturnValue = this -> m_pCISR[ n ];
        }
      }
      return pReturnValue;
    }

    tMDMA_CIFCR *MDMA::getCIFCR(const size_t &n)
    {
      tMDMA_CIFCR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	if(n < 16) {
	  pReturnValue = this -> m_pCIFCR[ n ];
        }
      }
      return pReturnValue;
    }

    tMDMA_CESR *MDMA::getCESR(const size_t &n)
    {
      tMDMA_CESR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	if(n < 16) {
	  pReturnValue = this -> m_pCESR[ n ];
        }
      }
      return pReturnValue;
    }

    tMDMA_CCR *MDMA::getCCR(const size_t &n)
    {
      tMDMA_CCR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	if(n < 16) {
	  pReturnValue = this -> m_pCCR[ n ];
        }
      }
      return pReturnValue;
    }

    tMDMA_CTCR *MDMA::getCTCR(const size_t &n)
    {
      tMDMA_CTCR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	if(n < 16) {
	  pReturnValue = this -> m_pCTCR[ n ];
        }
      }
      return pReturnValue;
    }

    tMDMA_CBNDTR *MDMA::getCBNDTR(const size_t &n)
    {
      tMDMA_CBNDTR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	if(n < 16) {
	  pReturnValue = this -> m_pCBNDTR[ n ];
        }
      }
      return pReturnValue;
    }

    tMDMA_CSAR *MDMA::getCSAR(const size_t &n)
    {
      tMDMA_CSAR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	if(n < 16) {
	  pReturnValue = this -> m_pCSAR[ n ];
        }
      }
      return pReturnValue;
    }

    tMDMA_CDAR *MDMA::getCDAR(const size_t &n)
    {
      tMDMA_CDAR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	if(n < 16) {
	  pReturnValue = this -> m_pCDAR[ n ];
        }
      }
      return pReturnValue;
    }

    tMDMA_CBRUR *MDMA::getCBRUR(const size_t &n)
    {
      tMDMA_CBRUR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	if(n < 16) {
	  pReturnValue = this -> m_pCBRUR[ n ];
        }
      }
      return pReturnValue;
    }

    tMDMA_CLAR *MDMA::getCLAR(const size_t &n)
    {
      tMDMA_CLAR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	if(n < 16) {
	  pReturnValue = this -> m_pCLAR[ n ];
        }
      }
      return pReturnValue;
    }

    tMDMA_CTBR *MDMA::getCTBR(const size_t &n)
    {
      tMDMA_CTBR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	if(n < 16) {
	  pReturnValue = this -> m_pCTBR[ n ];
        }
      }
      return pReturnValue;
    }

    tMDMA_CMAR *MDMA::getCMAR(const size_t &n)
    {
      tMDMA_CMAR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	if(n < 16) {
	  pReturnValue = this -> m_pCMAR[ n ];
        }
      }
      return pReturnValue;
    }

    tMDMA_CMDR *MDMA::getCMDR(const size_t &n)
    {
      tMDMA_CMDR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	if(n < 16) {
	  pReturnValue = this -> m_pCMDR[ n ];
        }
      }
      return pReturnValue;
    }

    bool MDMA::init(const tMDMAChannels &sChannel,                      \
                    const tFunctionalState &sTransferErrorInterruptState, \
                    const tFunctionalState &sChannelTransferCompleteInterruptState, \
                    const tFunctionalState &sBlockRepeatInterruptState, \
                    const tFunctionalState &sBlockTransferInterruptState, \
                    const tFunctionalState &sBufferTransferCompleteInterruptState, \
                    const tPriorityLevels &sPriorityLevel,              \
                    const tFunctionalState &sByteEndiannessExchange,    \
                    const tFunctionalState &sHalfwordEndiannessExchange, \
                    const tFunctionalState &sWordEndiannessExchange,    \
                    const tIncrementModes &sSourceIncrementMode,        \
                    const tDataSizes &sSourceDataSize,                  \
                    const tIncrementOffsetSizes &sSourceIncrementOffsetSize, \
                    const tBurstConfigurations &sSourceBurstConfiguration, \
                    const tFunctionalState &sBlockRepeatSource,         \
                    const uint16_t &nSourceAddressUpdateValue,          \
                    const tBusSelections &sSourceBusSelect,             \
                    const tIncrementModes &sDestinationIncrementMode,   \
                    const tDataSizes &sDestinationDataSize,             \
                    const tIncrementOffsetSizes &sDestinationIncrementOffsetSize, \
                    const tBurstConfigurations &sDestinationBurstConfiguration, \
                    const tFunctionalState &sBlockRepeatDestination,    \
                    const uint16_t &nDestinationAddressUpdateValue,     \
                    const tBusSelections &sDestinationBusSelect,        \
                    const uint8_t &nTransferLength,                     \
                    const tFunctionalState &sPackState,                 \
                    const tPaddingModes &sPaddingMode,                  \
                    const tTriggerModes &sTriggerMode,                  \
                    const tFunctionalState &sSoftwareRequestModeState,  \
                    const tFunctionalState &sBufferableWriteModeState,  \
                    const uint16_t &nTransferDataBytesCount,            \
                    const uint16_t &nBlockRepeatCount,                  \
                    const uint8_t &nTriggerSelection,                   \
                    void *pSource,                                      \
                    void *pDestination,                                 \
                    void *pNext,                                        \
                    void *pMaskAddress,                                 \
                    void *pMaskData)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	if(sChannel < 16) {
	  tMDMA_CCR sTempCCR;
	  tMDMA_CTCR sTempCTCR;
	  tMDMA_CBNDTR sTempCBNDTR;
	  tMDMA_CSAR sTempCSAR;
	  tMDMA_CDAR sTempCDAR;
	  tMDMA_CBRUR sTempCBRUR;
	  tMDMA_CLAR sTempCLAR;
	  tMDMA_CTBR sTempCTBR;
	  tMDMA_CMAR sTempCMAR;
	  tMDMA_CMDR sTempCMDR;
	  //
	  sTempCCR.CCR = this -> m_pCCR[ sChannel ] -> CCR;
	  sTempCTCR.CTCR = this -> m_pCTCR[ sChannel ] -> CTCR;
	  sTempCBNDTR.CBNDTR = this -> m_pCBNDTR[ sChannel ] -> CBNDTR;
	  sTempCSAR.CSAR = this -> m_pCSAR[ sChannel ] -> CSAR;
	  sTempCDAR.CDAR = this -> m_pCDAR[ sChannel ] -> CDAR;
	  sTempCBRUR.CBRUR = this -> m_pCBRUR[ sChannel ] -> CBRUR;
	  sTempCLAR.CLAR = this -> m_pCLAR[ sChannel ] -> CLAR;
	  sTempCTBR.CTBR = this -> m_pCTBR[ sChannel ] -> CTBR;
	  sTempCMAR.CMAR = this -> m_pCMAR[ sChannel ] -> CMAR;
	  sTempCMDR.CMDR = this -> m_pCMDR[ sChannel ] -> CMDR;
	  //
	  sTempCCR.EN = 0;
	  this -> m_pCCR[ sChannel ] -> CCR = sTempCCR.CCR;
	  //
	  sTempCCR.TEIE = sTransferErrorInterruptState;
	  sTempCCR.CTCIE = sChannelTransferCompleteInterruptState;
	  sTempCCR.BRTIE = sBlockRepeatInterruptState;
	  sTempCCR.BTIE = sBlockTransferInterruptState;
	  sTempCCR.TCIE = sBufferTransferCompleteInterruptState;
	  sTempCCR.PL = sPriorityLevel;
	  sTempCCR.BEX = sByteEndiannessExchange;
	  sTempCCR.HEX = sHalfwordEndiannessExchange;
	  sTempCCR.WEX = sWordEndiannessExchange;
	  sTempCTCR.SINC = sSourceIncrementMode;
	  sTempCTCR.DINC = sDestinationIncrementMode;
	  sTempCTCR.SSIZE = sSourceDataSize;
	  sTempCTCR.DSIZE = sDestinationDataSize;
	  sTempCTCR.SINCOS = sSourceIncrementOffsetSize;
	  sTempCTCR.DINCOS = sDestinationIncrementOffsetSize;
	  sTempCTCR.SBURST = sSourceBurstConfiguration;
	  sTempCTCR.DBURST = sDestinationBurstConfiguration;
	  sTempCTCR.TLEN = (nTransferLength & 0b1111111);
	  sTempCTCR.PKE = sPackState;
	  sTempCTCR.PAM = sPaddingMode;
	  sTempCTCR.TRGM = sTriggerMode;
	  sTempCTCR.SWRM = sSoftwareRequestModeState;
	  sTempCTCR.BWM = sBufferableWriteModeState;
	  sTempCBNDTR.BNDT = nTransferDataBytesCount;
	  sTempCBNDTR.BRSUM = sBlockRepeatSource;
	  sTempCBNDTR.BRDUM = sBlockRepeatDestination;
	  sTempCBNDTR.BRC = (nBlockRepeatCount & 0b111111111111);
	  sTempCSAR.CSAR = (uint32_t) pSource;
	  sTempCDAR.CDAR = (uint32_t) pDestination;
	  sTempCBRUR.SUV = nSourceAddressUpdateValue;
	  sTempCBRUR.DUV = nDestinationAddressUpdateValue;
	  sTempCLAR.CLAR = (uint32_t) pNext;
	  sTempCTBR.TSEL = (nTriggerSelection & 0b111111);
	  sTempCTBR.SBUS = sSourceBusSelect;
	  sTempCTBR.DBUS = sDestinationBusSelect;
	  sTempCMAR.MAR = (uint32_t) pMaskAddress;
	  sTempCMDR.MDR = (uint32_t) pMaskData;
	  //
	  this -> m_pCMDR[ sChannel ] -> CMDR = sTempCMDR.CMDR;
	  this -> m_pCMAR[ sChannel ] -> CMAR = sTempCMAR.CMAR;
	  this -> m_pCTBR[ sChannel ] -> CTBR = sTempCTBR.CTBR;
	  this -> m_pCLAR[ sChannel ] -> CLAR = sTempCLAR.CLAR;
	  this -> m_pCBRUR[ sChannel ] -> CBRUR = sTempCBRUR.CBRUR;
	  this -> m_pCDAR[ sChannel ] -> CDAR = sTempCDAR.CDAR;
	  this -> m_pCSAR[ sChannel ] -> CSAR = sTempCSAR.CSAR;
	  this -> m_pCBNDTR[ sChannel ] -> CBNDTR = sTempCBNDTR.CBNDTR;
	  this -> m_pCTCR[ sChannel ] -> CTCR = sTempCTCR.CTCR;
	  this -> m_pCCR[ sChannel ] -> CCR = sTempCCR.CCR;
	  bReturnValue = true;
	}
      }
      return bReturnValue;
    }

    /*
     * brief:  Deinitializes the MDMA peripheral registers to their default reset values.
     * param:  None
     * retval: None
     */
    bool MDMA::deInit(const tMDMAChannels &sChannel)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_MDMA_CHANNEL(sChannel));
	this -> m_pCIFCR[ sChannel ] -> CIFCR = 0;
	this -> m_pCCR[ sChannel ] -> CCR = 0;
	this -> m_pCTCR[ sChannel ] -> CTCR = 0;
	this -> m_pCBNDTR[ sChannel ] -> CBNDTR = 0;
	this -> m_pCSAR[ sChannel ] -> CSAR = 0;
	this -> m_pCDAR[ sChannel ] -> CDAR = 0;
	this -> m_pCBRUR[ sChannel ] -> CBRUR = 0;
	this -> m_pCLAR[ sChannel ] -> CLAR = 0;
	this -> m_pCTBR[ sChannel ] -> CTBR = 0;
	this -> m_pCMAR[ sChannel ] -> CMAR = 0;
	this -> m_pCMDR[ sChannel ] -> CMDR = 0;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool MDMA::setState(const tMDMAChannels &sChannel, \
                        const tFunctionalState &sState)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	if(sChannel < 16) {
	  assert_param(IS_MDMA_CHANNEL(sChannel));
	  assert_param(IS_FUNCTIONAL_STATE(sState));
	  tMDMA_CCR sTempCCR;
	  sTempCCR.CCR = this -> m_pCCR[ sChannel ] -> CCR;
	  sTempCCR.EN = sState;
	  this -> m_pCCR[ sChannel ] -> CCR = sTempCCR.CCR;
	  bReturnValue = true;
	}
      }
      return bReturnValue;
    }

  }

#ifdef __cplusplus
}
#endif

// end of stm32h7xx_mdma.cpp file.
