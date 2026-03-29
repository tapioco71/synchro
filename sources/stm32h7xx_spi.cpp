//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_spi.cpp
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

#include "stm32h7xx_spi.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  // Globals.
  extern uint32_t nLocalTime;
  extern LOG::log< LOG_QUEUE_DEPTH > sSystemLogs;

  //
  extern void HardFault_Handler(void);

  namespace SPI {

    SPI::SPI(const tSPI_DeviceNames &sDeviceName)
    {
      uint32_t pSPIBases[ 6 ] = {
        SPI1_BASE, SPI2_BASE, SPI3_BASE, SPI4_BASE, SPI5_BASE, SPI6_BASE
      };
      //
      if ((sDeviceName >= SPI1) && (sDeviceName <= SPI6))
        this -> setBase(pSPIBases[ (size_t) (sDeviceName - 1) ]);
      else
        this -> setBase(0);
      if(this -> getBase()) {
        this -> m_pCR1 = reinterpret_cast<tSPI_CR1 *>((*this)[ SPI_CR1 ]);
        this -> m_pCR2 = reinterpret_cast<tSPI_CR2 *>((*this)[ SPI_CR2 ]);
        this -> m_pCFG1 = reinterpret_cast<tSPI_CFG1 *>((*this)[ SPI_CFG1 ]);
        this -> m_pCFG2 = reinterpret_cast<tSPI_CFG2 *>((*this)[ SPI_CFG2 ]);
        this -> m_pIER = reinterpret_cast<tSPI_IER *>((*this)[ SPI_IER ]);
        this -> m_pSR = reinterpret_cast<tSPI_SR *>((*this)[ SPI_SR ]);
        this -> m_pIFCR = reinterpret_cast<tSPI_IFCR *>((*this)[ SPI_IFCR ]);
        this -> m_pTXDR = reinterpret_cast<tSPI_TXDR *>((*this)[ SPI_TXDR ]);
        this -> m_pRXDR = reinterpret_cast<tSPI_RXDR *>((*this)[ SPI_RXDR ]);
        this -> m_pCRCPOLY = reinterpret_cast<tSPI_CRCPOLY *>((*this)[ SPI_CRCPOLY ]);
        this -> m_pTXCRC = reinterpret_cast<tSPI_TXCRC *>((*this)[ SPI_TXCRC ]);
        this -> m_pRXCRC = reinterpret_cast<tSPI_RXCRC *>((*this)[ SPI_RXCRC ]);
        this -> m_pUDRDR = reinterpret_cast<tSPI_UDRDR *>((*this)[ SPI_UDRDR ]);
        this -> m_pI2SCFGR = reinterpret_cast<tSPI_I2SCFGR *>((*this)[ SPI_I2SCFGR ]);
      } else {
        this -> m_pCR1 = nullptr;
        this -> m_pCR2 = nullptr;
        this -> m_pIER = nullptr;
        this -> m_pSR = nullptr;
        this -> m_pIFCR = nullptr;
        this -> m_pTXDR = nullptr;
        this -> m_pRXDR = nullptr;
        this -> m_pCRCPOLY = nullptr;
        this -> m_pTXCRC = nullptr;
        this -> m_pRXCRC = nullptr;
        this -> m_pUDRDR = nullptr;
        this -> m_pI2SCFGR = nullptr;
      }
    }

    SPI::SPI(const SPI &s)
    {
      *this = s;
    }

    SPI::~SPI(void)
    {
    }

    SPI &SPI::operator=(const SPI &s)
    {
      this -> m_nTimeOut = s.m_nTimeOut;
      this -> m_pCR1 = s.m_pCR1;
      this -> m_pCR2 = s.m_pCR2;
      this -> m_pCFG1 = s.m_pCFG1;
      this -> m_pCFG2 = s.m_pCFG2;
      this -> m_pIER = s.m_pIER;
      this -> m_pSR = s.m_pSR;
      this -> m_pIFCR = s.m_pIFCR;
      this -> m_pTXDR = s.m_pTXDR;
      this -> m_pRXDR = s.m_pRXDR;
      this -> m_pCRCPOLY = s.m_pCRCPOLY;
      this -> m_pTXCRC = s.m_pTXCRC;
      this -> m_pRXCRC = s.m_pRXCRC;
      this -> m_pUDRDR = s.m_pUDRDR;
      this -> m_pI2SCFGR = s.m_pI2SCFGR;
      return *this;
    }

    tSPI_CR1 *SPI::getCR1(void)
    {
      return this -> m_pCR1;
    }

    tSPI_CR2 *SPI::getCR2(void)
    {
      return this -> m_pCR2;
    }

    tSPI_CFG1 *SPI::getCFG1(void)
    {
      return this -> m_pCFG1;
    }

    tSPI_CFG2 *SPI::getCFG2(void)
    {
      return this -> m_pCFG2;
    }

    tSPI_IER *SPI::getIER(void)
    {
      return this -> m_pIER;
    }

    tSPI_SR *SPI::getSR(void)
    {
      return this -> m_pSR;
    }

    tSPI_TXDR *SPI::getTXDR(void)
    {
      return this -> m_pTXDR;
    }

    tSPI_RXDR *SPI::getRXDR(void)
    {
      return this -> m_pRXDR;
    }

    tSPI_CRCPOLY *SPI::getCRCPOLY(void)
    {
      return this -> m_pCRCPOLY;
    }

    tSPI_TXCRC *SPI::getTXCRC(void)
    {
      return this -> m_pTXCRC;
    }

    tSPI_RXCRC *SPI::getRXCRC(void)
    {
      return this -> m_pRXCRC;
    }

    tSPI_UDRDR *SPI::getUDRDR(void)
    {
      return this -> m_pUDRDR;
    }

    tSPI_I2SCFGR *SPI::getI2SCFGR(void)
    {
      return this -> m_pI2SCFGR;
    }

    uint16_t SPI::getTimeOut(void)
    {
      return this -> m_nTimeOut;
    }

    void SPI::setTimeOut(const uint16_t &nTimeOut)
    {
      this -> m_nTimeOut = nTimeOut;
    }

    bool SPI::initMaster(const tFlagStatus &sMasterAutomaticSUSP,
                         const tCommunicationDirection &sHDDirection,
                         const tLogicLevel &sInternalSSSignalLevel,
                         const tFunctionalState &sCRCPolynomialConfig,
                         const tFlagStatus &sRXCRCInitialization,
                         const tFlagStatus &sTXCRCInitialization,
                         const tFlagStatus &sIOLock,
                         //
                         const uint16_t &nTransferSize,
                         const uint16_t &nTransferExtensionReload,
                         //
                         const tDataFrameSizes &sDataFrameSize,
                         const uint8_t &nFIFOThresholdLevel,
                         const tFunctionalState &sRXDMAStream,
                         const tFunctionalState &sTXDMAStream,
                         const tCRCFrameSizes &sCRCFrameSize,
                         const tFunctionalState &sCRCState,
                         const tMasterBaudRates &sMasterBaudRate,
                         //
                         const tMasterIdlenesses &sMasteSSIdleness,
                         const tMasterIdlenesses &sMasterIDIdleness,
                         const tFlagStatus &sSwapMISOMOSI,
                         const tCommunicationModes &sCommunicationMode,
                         const tSerialProtocols &sSerialProtocol,
                         const tBoolean &sMasterEnable,
                         const tFlagStatus &sLSBFirst,
                         const tFlagStatus &sClockPhase,
                         const tFlagStatus &sClockPolarity,
                         const tFlagStatus &sSSSoftwareManagement,
                         const tLogicLevel &sSSPolarity,
                         const tFunctionalState &sSSOutput,
                         const tFunctionalState &sSSMasterOutput,
                         const tFlagStatus &sAFGPIOCOntrol,
                         //
                         const uint16_t &nTimeOut)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
        tSPI_CR1 sTempCR1;
        tSPI_CR2 sTempCR2;
        tSPI_CFG1 sTempCFG1;
        tSPI_CFG2 sTempCFG2;
        tSPI_I2SCFGR sTempI2SCFGR;
        //
        sTempCR1.CR1 = 0;
        this -> m_pCR1 -> CR1 = sTempCR1.CR1;
        sTempCR2.CR2 = 0;
        this -> m_pCR2 -> CR2 = sTempCR2.CR2;
        sTempCFG1.CFG1 = 0;
        this -> m_pCFG1 -> CFG1 = sTempCFG1.CFG1;
        sTempCFG2.CFG2 = 0;
        this -> m_pCFG2 -> CFG2 = sTempCFG2.CFG2;
        sTempI2SCFGR.I2SCFGR = 0;
        this -> m_pI2SCFGR -> I2SCFGR = sTempI2SCFGR.I2SCFGR;
        //


        sTempCFG1.DSIZE = sDataFrameSize;
        sTempCFG1.FTHLV = (0x0f & nFIFOThresholdLevel);
        sTempCFG1.RXDMAEN = (sRXDMAStream == ENABLE ? 1 : 0);
        sTempCFG1.TXDMAEN = (sTXDMAStream == ENABLE ? 1 : 0);
        sTempCFG1.CRCSIZE = sCRCFrameSize;

        //
        bReturnValue = true;
      }
      return bReturnValue;
    }

    bool SPI::deInit(void)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
        this -> m_pCR1 -> CR1 = 0x0000;
        this -> m_pCR2 -> CR2 = 0x0000;
        bReturnValue = true;
      }
      return bReturnValue;
    }

    bool SPI::enable(void)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
        this -> m_pCR1 -> CR1 |= (1u << 6);
        bReturnValue = true;
      }
      return bReturnValue;
    }

    bool SPI::disable(void)
    {
      uint16_t nTimeOut;
      //
      if(this -> getBase()) {
        nTimeOut = this -> m_nTimeOut;
        while(((this -> m_pSR -> SR & SPI_RXP_FLAG) == 0) ||
              ((this -> m_pSR -> SR & SPI_TXP_FLAG) == 0)) {
          if(nTimeOut > 0)
            --nTimeOut;
          else
            return false;
        }
        this -> m_pCR1 -> CR1 &= ~((uint16_t) (1u << 6));
        return true;
      }
      return false;
    }

    bool SPI::transmit(const uint32_t &nData)
    {
      uint16_t nTimeOut;
      //
      if(this -> getBase()) {
        nTimeOut = this -> m_nTimeOut;
        while(!(this -> m_pSR -> SR & SPI_TXP_FLAG)) {
          if(nTimeOut > 0)
            --nTimeOut;
          else
            return false;
        }
        this -> m_pTXDR -> TXDR = nData;
        return true;
      }
      return false;
    }

    bool SPI::receive(uint32_t *pData)
    {
      uint16_t nTimeOut;
      //
      if(this -> getBase()) {
        if(pData) {
          nTimeOut = this -> m_nTimeOut;
          while(!(this -> m_pSR -> SR & SPI_RXP_FLAG)) {
            if(nTimeOut > 0)
              --nTimeOut;
            else
              return false;
          }
          *pData = this -> m_pRXDR -> RXDR;
          return true;
        }
      }
      return false;
    }

    bool SPI::getStatus(const tSPI_StatusFlags &sStatusFlag, tFlagStatus &sStatus)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
        switch(sStatusFlag) {
        case SPI_RXP_FLAG:
          sStatus = this -> m_pSR -> RXP == 0 ? RESET : SET;
          break;

        case SPI_TXP_FLAG:
          sStatus = this -> m_pSR -> TXP == 0 ? RESET : SET;
          break;

        case SPI_DXP_FLAG:
          sStatus = this -> m_pSR -> DXP == 0 ? RESET : SET;
          break;

        case SPI_EOT_FLAG:
          sStatus = this -> m_pSR -> EOT == 0 ? RESET : SET;
          break;

        case SPI_TXTF_FLAG:
          sStatus = this -> m_pSR -> TXTF == 0 ? RESET : SET;
          break;

        case SPI_UDR_FLAG:
          sStatus = this -> m_pSR -> UDR == 0 ? RESET : SET;
          break;

        case SPI_OVR_FLAG:
          sStatus = this -> m_pSR -> OVR == 0 ? RESET : SET;
          break;

        case SPI_CRCE_FLAG:
          sStatus = this -> m_pSR -> CRCE == 0 ? RESET : SET;
          break;

        case SPI_TIFRE_FLAG:
          sStatus = this -> m_pSR -> TIFRE == 0 ? RESET : SET;
          break;

        case SPI_MODF_FLAG:
          sStatus = this -> m_pSR -> MODF == 0 ? RESET : SET;
          break;

        case SPI_TSERF_FLAG:
          sStatus = this -> m_pSR -> TSERF == 0 ? RESET : SET;
          break;

        case SPI_SUSP_FLAG:
          sStatus = this -> m_pSR -> SUSP == 0 ? RESET : SET;
          break;

        case SPI_TXC_FLAG:
          sStatus = this -> m_pSR -> TXC == 0 ? RESET : SET;
          break;

        case SPI_RXWNE_FLAG:
          sStatus = this -> m_pSR -> RXWNE == 0 ? RESET : SET;
        }
        bReturnValue = true;
      }
      return bReturnValue;
    }

  }

#ifdef __cplusplus
}
#endif

// end of stm32h7xx_spi.cpp file.
