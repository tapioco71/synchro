//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_otg_hs.cpp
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

#include "stm32h7xx_otg_hs.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  // Globals
  extern uint32_t nLocalTime;
  extern LOG::log< LOG_QUEUE_DEPTH > sSystemLogs;

  //
  extern void HardFault_Handler(void);

  namespace OTG_HS {

    OTG_HS::OTG_HS(const uint32_t &nBase)
    {
      if(nBase != 0)
	this -> setBase(nBase);
      else
	this -> setBase(OTG_HS_BASE);
      if(this -> getBase()) {
	this -> m_pGOTGCTL = reinterpret_cast<tOTG_GOTGCTL *>((*this)[ OTG_GOTGCTL ]);
	this -> m_pGOTGINT = reinterpret_cast<tOTG_GOTGINT *>((*this)[ OTG_GOTGINT ]);
	this -> m_pGAHBCFG = reinterpret_cast<tOTG_GAHBCFG *>((*this)[ OTG_GAHBCFG ]);
	this -> m_pGUSBCFG = reinterpret_cast<tOTG_GUSBCFG *>((*this)[ OTG_GUSBCFG ]);
	this -> m_pGRSTCTL = reinterpret_cast<tOTG_GRSTCTL *>((*this)[ OTG_GRSTCTL ]);
	this -> m_pGINTSTS = reinterpret_cast<tOTG_GINTSTS *>((*this)[ OTG_GINTSTS ]);
	this -> m_pGINTMSK = reinterpret_cast<tOTG_GINTMSK *>((*this)[ OTG_GINTMSK ]);
	this -> m_pGRXSTSR = reinterpret_cast<tOTG_GRXSTSR *>((*this)[ OTG_GRXSTSR ]);
	this -> m_pGRXSTSP = reinterpret_cast<tOTG_GRXSTSP *>((*this)[ OTG_GRXSTSP ]);
	this -> m_pGRXFSIZ = reinterpret_cast<tOTG_GRXFSIZ *>((*this)[ OTG_GRXFSIZ ]);
	this -> m_pHNPTXFSIZ = reinterpret_cast< tOTG_HNPTXFSIZ * >((*this)[ OTG_HNPTXFSIZ ]);
	this -> m_pDIEPTXF0 = reinterpret_cast<tOTG_DIEPTXF0 *>((*this)[ OTG_DIEPTXF0 ]);
	this -> m_pHNPTXSTS = reinterpret_cast<tOTG_HNPTXSTS *>((*this)[ OTG_HNPTXSTS ]);
	this -> m_pGCCFG = reinterpret_cast<tOTG_GCCFG *>((*this)[ OTG_GCCFG ]);
	this -> m_pCID = reinterpret_cast<tOTG_CID *>((*this)[ OTG_CID ]);
	this -> m_pGLPMCFG = reinterpret_cast<tOTG_GLPMCFG *>((*this)[ OTG_GLPMCFG ]);
	this -> m_pHPTXFSIZ = reinterpret_cast<tOTG_HPTXFSIZ *>((*this)[ OTG_HPTXFSIZ ]);
	for(size_t i = 1; i < 9; i++)
	  this -> m_sDIEPTXF[ i ] = reinterpret_cast<tOTG_DIEPTXF *>((*this)[ OTG_DIEPTXF0 + (i - 1) * 0x04 ]);
	this -> m_pHCFG = reinterpret_cast<tOTG_HCFG *>((*this)[ OTG_HCFG ]);
	this -> m_pHFIR = reinterpret_cast<tOTG_HFIR *>((*this)[ OTG_HFIR ]);
	this -> m_pHFNUM = reinterpret_cast<tOTG_HFNUM *>((*this)[ OTG_HFNUM ]);
	this -> m_pHPTXSTS = reinterpret_cast<tOTG_HPTXSTS *>((*this)[ OTG_HPTXSTS ]);
	this -> m_pHAINT = reinterpret_cast<tOTG_HAINT *>((*this)[ OTG_HAINT ]);
	this -> m_pHAINTMSK = reinterpret_cast<tOTG_HAINTMSK *>((*this)[ OTG_HAINTMSK ]);
	this -> m_pHFLBADDR = reinterpret_cast<tOTG_HFLBADDR *>((*this)[ OTG_HFLBADDR ]);
	this -> m_pHPRT = reinterpret_cast<tOTG_HPRT *>((*this)[ OTG_HPRT ]);
	for(size_t i = 0; i < 16; i++) {
	  this -> m_sHCCHAR[ i ] = reinterpret_cast<tOTG_HCCHAR *>((*this)[ OTG_HCCHAR0 + 0x20 * i ]);
	  this -> m_sHCSPLT[ i ] = reinterpret_cast<tOTG_HCSPLT *>((*this)[ OTG_HCSPLT0 + 0x20 * i ]);
	  this -> m_sHCINT[ i ] = reinterpret_cast<tOTG_HCINT *>((*this)[ OTG_HCINT0 + 0x20 * i ]);
	  this -> m_sHCINTMSK[ i ] = reinterpret_cast<tOTG_HCINTMSK *>((*this)[ OTG_HCINTMSK0 + 0x20 * i ]);
	  this -> m_sHCTSIZ[ i ] = reinterpret_cast<tOTG_HCTSIZ *>((*this)[ OTG_HCTSIZ0 + 0x20 * i ]);
	  this -> m_sHCTSIZSG[ i ] = reinterpret_cast<tOTG_HCTSIZSG *>((*this)[ OTG_HCTSIZSG0 + 0x20 * i ]);
	  this -> m_sHCDMA[ i ] = reinterpret_cast<tOTG_HCDMA *>((*this)[ OTG_HCDMA0 + 0x20 * i ]);
	  this -> m_sHCDMASG[ i ] = reinterpret_cast<tOTG_HCDMASG *>((*this)[ OTG_HCDMASG0 + 0x20 * i ]);
	  this -> m_sHCDMAB[ i ] = reinterpret_cast<tOTG_HCDMAB *>((*this)[ OTG_HCDMAB0 + 0x20 * i ]);
	}
	this -> m_pDCFG = reinterpret_cast<tOTG_DCFG *>((*this)[ OTG_DCFG ]);
	this -> m_pDCTL = reinterpret_cast<tOTG_DCTL *>((*this)[ OTG_DCTL ]);
	this -> m_pDSTS = reinterpret_cast<tOTG_DSTS *>((*this)[ OTG_DSTS ]);
	this -> m_pDIEPMSK = reinterpret_cast<tOTG_DIEPMSK *>((*this)[ OTG_DIEPMSK ]);
	this -> m_pDOEPMSK = reinterpret_cast<tOTG_DOEPMSK *>((*this)[ OTG_DOEPMSK ]);
	this -> m_pDAINT = reinterpret_cast<tOTG_DAINT *>((*this)[ OTG_DAINT ]);
	this -> m_pDAINTMSK = reinterpret_cast<tOTG_DAINTMSK *>((*this)[ OTG_DAINTMSK ]);
	this -> m_pDVBUSDIS = reinterpret_cast<tOTG_DVBUSDIS *>((*this)[ OTG_DVBUSDIS ]);
	this -> m_pDVBUSPULSE = reinterpret_cast<tOTG_DVBUSPULSE *>((*this)[ OTG_DVBUSPULSE ]);
	this -> m_pDTHRCTL = reinterpret_cast<tOTG_DTHRCTL *>((*this)[ OTG_DTHRCTL ]);
	this -> m_pDIEPEMPMSK = reinterpret_cast<tOTG_DIEPEMPMSK *>((*this)[ OTG_DIEPEMPMSK ]);
	this -> m_pDEACHINT = reinterpret_cast<tOTG_DEACHINT *>((*this)[ OTG_DEACHINT ]);
	this -> m_pDEACHINTMSK = reinterpret_cast<tOTG_DEACHINTMSK *>((*this)[ OTG_DEACHINTMSK ]);
	this -> m_pHS_DIEPEACHMSK1 = reinterpret_cast<tOTG_HS_DIEPEACHMSK1 *>((*this)[ OTG_HS_DIEPEACHMSK1 ]);
	this -> m_pHS_DOEPEACHMSK1 = reinterpret_cast<tOTG_HS_DOEPEACHMSK1 *>((*this)[ OTG_HS_DOEPEACHMSK1 ]);
	for(size_t i = 0; i < 9; i++) {
	  this -> m_sDIEPCTL[ i ] = reinterpret_cast<tOTG_DIEPCTL *>((*this)[ OTG_DIEPCTL0 + 0x20 * i ]);
	  this -> m_sDIEPINT[ i ] = reinterpret_cast<tOTG_DIEPINT *>((*this)[ OTG_DIEPINT0 + 0x20 * i ]);
	  this -> m_sDIEPDMA[ i ] = reinterpret_cast<tOTG_DIEPDMA *>((*this)[ OTG_DIEPDMA0 + 0x20 * i ]);
	  this -> m_sDTXFSTS[ i ] = reinterpret_cast<tOTG_DTXFSTS *>((*this)[ OTG_DTXFSTS0 + 0x20 * i ]);
	  this -> m_sDIEPTSIZ[ i ] = reinterpret_cast<tOTG_DIEPTSIZ *>((*this)[ OTG_DIEPTSIZ0 + 0x20 * i ]);
	  this -> m_sDOEPINT[ i ] = reinterpret_cast<tOTG_DOEPINT *>((*this)[ OTG_DOEPINT0 + 0x20 * i ] );
	  this -> m_sDOEPDMA[ i ] = reinterpret_cast<tOTG_DOEPDMA *>((*this)[ OTG_DOEPDMA0 + 0x20 * i ]);
	  this -> m_sDOEPCTL[ i ] = reinterpret_cast< tOTG_DOEPCTL * >((*this)[ OTG_DOEPCTL0 + 0x20 * i ]);
	  this -> m_sDOEPTSIZ[ i ] = reinterpret_cast<tOTG_DOEPTSIZ *>((*this)[ OTG_DOEPTSIZ0 + 0x20 * i ]);
	}
	this -> m_pDIEPTSIZ0 = reinterpret_cast<tOTG_DIEPTSIZ0 *>((*this)[ OTG_DIEPTSIZ0 ]);
	this -> m_pDOEPCTL0 = reinterpret_cast<tOTG_DOEPCTL0 *>((*this)[ OTG_DOEPCTL0 ]);
	this -> m_pDOEPTSIZ0 = reinterpret_cast<tOTG_DOEPTSIZ0 *>((*this)[ OTG_DOEPTSIZ0 ]);
	this -> m_pPCGCCTL = reinterpret_cast<tOTG_PCGCCTL *>((*this)[ OTG_PCGCCTL ]);
      } else {
	this -> m_pGOTGCTL = nullptr;
	this -> m_pGOTGINT = nullptr;
	this -> m_pGAHBCFG = nullptr;
	this -> m_pGUSBCFG = nullptr;
	this -> m_pGRSTCTL = nullptr;
	this -> m_pGINTSTS = nullptr;
	this -> m_pGINTMSK = nullptr;
	this -> m_pGRXSTSR = nullptr;
	this -> m_pGRXSTSP = nullptr;
	this -> m_pGRXFSIZ = nullptr;
	this -> m_pHNPTXFSIZ = nullptr;
	this -> m_pDIEPTXF0 = nullptr;
	this -> m_pHNPTXSTS = nullptr;
	this -> m_pGCCFG = nullptr;
	this -> m_pCID = nullptr;
	this -> m_pGLPMCFG = nullptr;
	this -> m_pHPTXFSIZ = nullptr;
	for(size_t i = 0; i < 8UL; i++)
	  this -> m_sDIEPTXF[ i ] = nullptr;
	this -> m_pHCFG = nullptr;
	this -> m_pHFIR = nullptr;
	this -> m_pHFNUM = nullptr;
	this -> m_pHPTXSTS = nullptr;
	this -> m_pHAINT = nullptr;
	this -> m_pHAINTMSK = nullptr;
	this -> m_pHFLBADDR = nullptr;
	this -> m_pHPRT = nullptr;
	for(size_t i = 0; i < 16UL; i++) {
	  this -> m_sHCCHAR[ i ] = nullptr;
	  this -> m_sHCSPLT[ i ] = nullptr;
	  this -> m_sHCINT[ i ] = nullptr;
	  this -> m_sHCINTMSK[ i ] = nullptr;
	  this -> m_sHCTSIZ[ i ] = nullptr;
	  this -> m_sHCTSIZSG[ i ] = nullptr;
	  this -> m_sHCDMA[ i ] = nullptr;
	  this -> m_sHCDMASG[ i ] = nullptr;
	  this -> m_sHCDMAB[ i ] = nullptr;
	  this -> m_sDIEPTSIZ[ i ] = nullptr;
	}
	this -> m_pDCFG = nullptr;
	this -> m_pDCTL = nullptr;
	this -> m_pDSTS = nullptr;
	this -> m_pDIEPMSK = nullptr;
	this -> m_pDOEPMSK = nullptr;
	this -> m_pDAINT = nullptr;
	this -> m_pDAINTMSK = nullptr;
	this -> m_pDVBUSDIS = nullptr;
	this -> m_pDVBUSPULSE = nullptr;
	this -> m_pDTHRCTL = nullptr;
	this -> m_pDIEPEMPMSK = nullptr;
	this -> m_pDEACHINT = nullptr;
	this -> m_pDEACHINTMSK = nullptr;
	this -> m_pHS_DIEPEACHMSK1 = nullptr;
	this -> m_pHS_DOEPEACHMSK1 = nullptr;
	for(size_t i = 0; i < 9UL; i++) {
	  this -> m_sDIEPCTL[ i ] = nullptr;
	  this -> m_sDIEPINT[ i ] = nullptr;
	  this -> m_sDIEPDMA[ i ] = nullptr;
	  this -> m_sDTXFSTS[ i ] = nullptr;
	  this -> m_sDIEPTSIZ[ i ] = nullptr;
	  this -> m_sDOEPINT[ i ] = nullptr;
	  this -> m_sDOEPDMA[ i ] = nullptr;
	  this -> m_sDOEPCTL[ i ] = nullptr;
	  this -> m_sDOEPTSIZ[ i ] = nullptr;
	}
	this -> m_pDIEPTSIZ0 = nullptr;
	this -> m_pDOEPCTL0 = nullptr;
	this -> m_pDOEPTSIZ0 = nullptr;
	this -> m_pPCGCCTL = nullptr;
      }
    }

    OTG_HS::OTG_HS(const OTG_HS &sOTG_HS)
    {
      *this = sOTG_HS;
    }

    OTG_HS::~OTG_HS()
    {
    }

    OTG_HS &OTG_HS::operator=(const OTG_HS &sOTG_HS)
    {
      this -> m_pGOTGCTL = sOTG_HS.m_pGOTGCTL;
      this -> m_pGOTGINT = sOTG_HS.m_pGOTGINT;
      this -> m_pGAHBCFG = sOTG_HS.m_pGAHBCFG;
      this -> m_pGUSBCFG = sOTG_HS.m_pGUSBCFG;
      this -> m_pGRSTCTL = sOTG_HS.m_pGRSTCTL;
      this -> m_pGINTSTS = sOTG_HS.m_pGINTSTS;
      this -> m_pGINTMSK = sOTG_HS.m_pGINTMSK;
      this -> m_pGRXSTSR = sOTG_HS.m_pGRXSTSR;
      this -> m_pGRXSTSP = sOTG_HS.m_pGRXSTSP;
      this -> m_pGRXFSIZ = sOTG_HS.m_pGRXFSIZ;
      this -> m_pHNPTXFSIZ = sOTG_HS.m_pHNPTXFSIZ;
      this -> m_pDIEPTXF0 = sOTG_HS.m_pDIEPTXF0;
      this -> m_pHNPTXSTS = sOTG_HS.m_pHNPTXSTS;
      this -> m_pGCCFG = sOTG_HS.m_pGCCFG;
      this -> m_pCID = sOTG_HS.m_pCID;
      this -> m_pGLPMCFG = sOTG_HS.m_pGLPMCFG;
      this -> m_pHPTXFSIZ = sOTG_HS.m_pHPTXFSIZ;
      for(size_t i = 0; i < 8; i++)
	this -> m_sDIEPTXF[ i ] = sOTG_HS.m_sDIEPTXF[ i ];
      this -> m_pHCFG = sOTG_HS.m_pHCFG;
      this -> m_pHFIR = sOTG_HS.m_pHFIR;
      this -> m_pHFNUM = sOTG_HS.m_pHFNUM;
      this -> m_pHPTXSTS = sOTG_HS.m_pHPTXSTS;
      this -> m_pHAINT = sOTG_HS.m_pHAINT;
      this -> m_pHAINTMSK = sOTG_HS.m_pHAINTMSK;
      this -> m_pHFLBADDR = sOTG_HS.m_pHFLBADDR;
      this -> m_pHPRT = sOTG_HS.m_pHPRT;
      for(size_t i = 0; i < 16; i++) {
	this -> m_sHCCHAR[ i ] = sOTG_HS.m_sHCCHAR[ i ];
	this -> m_sHCSPLT[ i ] = sOTG_HS.m_sHCSPLT[ i ];
	this -> m_sHCINT[ i ] = sOTG_HS.m_sHCINT[ i ];
	this -> m_sHCINTMSK[ i ] = sOTG_HS.m_sHCINTMSK[ i ];
	this -> m_sHCTSIZ[ i ] = sOTG_HS.m_sHCTSIZ[ i ];
	this -> m_sHCTSIZSG[ i ] = sOTG_HS.m_sHCTSIZSG[ i ];
	this -> m_sHCDMA[ i ] = sOTG_HS.m_sHCDMA[ i ];
	this -> m_sHCDMASG[ i ] = sOTG_HS.m_sHCDMASG[ i ];
	this -> m_sHCDMAB[ i ] = sOTG_HS.m_sHCDMAB[ i ];
	this -> m_sDIEPTSIZ[ i ] = sOTG_HS.m_sDIEPTSIZ[ i ];
      }
      this -> m_pDCFG = sOTG_HS.m_pDCFG;
      this -> m_pDCTL = sOTG_HS.m_pDCTL;
      this -> m_pDSTS = sOTG_HS.m_pDSTS;
      this -> m_pDIEPMSK = sOTG_HS.m_pDIEPMSK;
      this -> m_pDOEPMSK = sOTG_HS.m_pDOEPMSK;
      this -> m_pDAINT = sOTG_HS.m_pDAINT ;
      this -> m_pDAINTMSK = sOTG_HS.m_pDAINTMSK;
      this -> m_pDVBUSDIS = sOTG_HS.m_pDVBUSDIS;
      this -> m_pDVBUSPULSE = sOTG_HS.m_pDVBUSPULSE;
      this -> m_pDTHRCTL = sOTG_HS.m_pDTHRCTL;
      this -> m_pDIEPEMPMSK = sOTG_HS.m_pDIEPEMPMSK;
      this -> m_pDEACHINT = sOTG_HS.m_pDEACHINT;
      this -> m_pDEACHINTMSK = sOTG_HS.m_pDEACHINTMSK;
      this -> m_pHS_DIEPEACHMSK1 = sOTG_HS.m_pHS_DIEPEACHMSK1;
      this -> m_pHS_DOEPEACHMSK1 = sOTG_HS.m_pHS_DOEPEACHMSK1;
      for(size_t i = 0; i < 9UL; i++) {
	this -> m_sDIEPCTL[ i ] = sOTG_HS.m_sDIEPCTL[ i ];
	this -> m_sDIEPINT[ i ] = sOTG_HS.m_sDIEPINT[ i ];
	this -> m_sDIEPDMA[ i ] = sOTG_HS.m_sDIEPDMA[ i ];
	this -> m_sDTXFSTS[ i ] = sOTG_HS.m_sDTXFSTS[ i ];
	this -> m_sDIEPTSIZ[ i ] = sOTG_HS.m_sDIEPTSIZ[ i ];
	this -> m_sDOEPINT[ i ] = sOTG_HS.m_sDOEPINT[ i ];
	this -> m_sDOEPDMA[ i ] = sOTG_HS.m_sDOEPDMA[ i ];
	this -> m_sDOEPCTL[ i ] = sOTG_HS.m_sDOEPCTL[ i ];
	this -> m_sDOEPTSIZ[ i ] = sOTG_HS.m_sDOEPTSIZ[ i ];
      }
      this -> m_pDIEPTSIZ0 = sOTG_HS.m_pDIEPTSIZ0;
      this -> m_pDOEPCTL0 = sOTG_HS.m_pDOEPCTL0;
      this -> m_pDOEPTSIZ0 = sOTG_HS.m_pDOEPTSIZ0;
      this -> m_pPCGCCTL = sOTG_HS.m_pPCGCCTL;
      return *this;
    }

    tOTG_GOTGCTL *OTG_HS::getGOTGCTL(void)
    {
      tOTG_GOTGCTL *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pGOTGCTL;
      }
      return pReturnValue;
    }

    tOTG_GOTGINT *OTG_HS::getGOTGINT(void)
    {
      tOTG_GOTGINT *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pGOTGINT;
      }
      return pReturnValue;
    }

    tOTG_DCFG *OTG_HS::getDCFG(void)
    {
      tOTG_DCFG *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pDCFG;
      }
      return pReturnValue;
    }

    tOTG_GINTSTS *OTG_HS::getGINTSTS(void)
    {
      tOTG_GINTSTS *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pGINTSTS;
      }
      return pReturnValue;
    }

    tOTG_DSTS *OTG_HS::getDSTS(void)
    {
      tOTG_DSTS *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pDSTS;
      }
      return pReturnValue;
    }

    tOTG_DOEPCTL *OTG_HS::getDOEPCTL(const size_t &nIndex)
    {
      tOTG_DOEPCTL *pReturnValue = nullptr;
      //
      if(this -> getBase())
	if(nIndex < this -> m_sDOEPCTL.size())
	  pReturnValue = reinterpret_cast< tOTG_DOEPCTL * >(this -> m_sDOEPCTL[ nIndex ]);
      return pReturnValue;
    }

    size_t OTG_HS::getDOEPCTLSize(void)
    {
      return this -> m_sDOEPCTL.size();
    }

    std::array< tOTG_DOEPCTL *, 8 > OTG_HS::getDOEPCTLArray(void)
    {
      return this -> m_sDOEPCTL;
    }

    tOTG_DAINTMSK *OTG_HS::getDAINTMSK(void)
    {
      return this -> m_pDAINTMSK;
    }

    tOTG_DOEPMSK *OTG_HS::getDOEPMSK(void)
    {
      return this -> m_pDOEPMSK;
    }

    tOTG_DIEPMSK *OTG_HS::getDIEPMSK(void)
    {
      return this -> m_pDIEPMSK;
    }

    tOTG_GRXFSIZ *OTG_HS::getGRXFSIZ(void)
    {
      return this -> m_pGRXFSIZ;
    }

    tOTG_DIEPTXF0 *OTG_HS::getDIEPTXF0(void)
    {
      return this -> m_pDIEPTXF0;
    }

    tOTG_DOEPTSIZ0 *OTG_HS::getDOEPTSIZ0(void)
    {
      return this -> m_pDOEPTSIZ0;
    }

    tOTG_DOEPCTL0 *OTG_HS::getDOEPCTL0(void)
    {
      return this -> m_pDOEPCTL0;
    }

    tOTG_DIEPCTL *OTG_HS::getDIEPCTL(const size_t &nIndex)
    {
      tOTG_DIEPCTL *pReturnValue = nullptr;
      //
      if((nIndex >= 0) && (nIndex <= 8)) {
	pReturnValue = this -> m_sDIEPCTL[ nIndex ];
      }
      return pReturnValue;
    }

    std::array< tOTG_DIEPCTL *, 9 > OTG_HS::getDIEPCTLArray(void)
    {
      return this -> m_sDIEPCTL;
    }

    tOTG_DOEPDMA *OTG_HS::getDOEPDMA(const size_t &nIndex)
    {
      tOTG_DOEPDMA *pReturnValue = nullptr;
      //
      if((nIndex >= 0) && (nIndex <= 8)) {
	pReturnValue = this -> m_sDOEPDMA[ nIndex ];
      }
      return pReturnValue;
    }

    std::array< tOTG_DOEPDMA *, 9 > OTG_HS::getDOEPDMAArray(void)
    {
      return this -> m_sDOEPDMA;
    }

    tOTG_DIEPDMA *OTG_HS::getDIEPDMA(const size_t &nIndex)
    {
      tOTG_DIEPDMA *pReturnValue = nullptr;
      //
      if((nIndex >= 0) && (nIndex <= 8)) {
	pReturnValue = this -> m_sDIEPDMA[ nIndex ];
      }
      return pReturnValue;
    }

    std::array< tOTG_DIEPDMA *, 9 > OTG_HS::getDIEPDMAArray(void)
    {
      return this -> m_sDIEPDMA;
    }

    bool OTG_HS::getOperatingMode(tOperatingModes &sNewMode)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	tOTG_GINTSTS sTempGINTSTS;
	sTempGINTSTS.GINTSTS = this -> m_pGINTSTS -> GINTSTS;
	switch(sTempGINTSTS.CMOD) {
	case 0:
	  sNewMode = DEVICE_MODE;
	  break;

	case 1:
	  sNewMode = HOST_MODE;
	  break;
	}
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool OTG_HS::setOperatingMode(const tOperatingModes &sMode)
    {
      bool bReturnValue = false;
      tOTG_GUSBCFG sTempGUSBCFG;
      //
      if(this -> getBase()) {
	switch(sMode) {
	case UNKNOWN_MODE:
	  ;
	  break;

	case DEVICE_MODE:
	  sTempGUSBCFG.GUSBCFG = this -> m_pGUSBCFG -> GUSBCFG;
	  sTempGUSBCFG.FHMOD = 0;
	  sTempGUSBCFG.FDMOD = 1;
	  this -> m_pGUSBCFG -> GUSBCFG = sTempGUSBCFG.GUSBCFG;
	  bReturnValue = true;
	  break;

	case HOST_MODE:
	  sTempGUSBCFG.GUSBCFG = this -> m_pGUSBCFG -> GUSBCFG;
	  sTempGUSBCFG.FHMOD = 1;
	  sTempGUSBCFG.FDMOD = 0;
	  this -> m_pGUSBCFG -> GUSBCFG = sTempGUSBCFG.GUSBCFG;
	  bReturnValue = true;
	  break;
	}
      }
      return bReturnValue;
    }

    bool OTG_HS::setGlobalInterruptState(const tFunctionalState &sNewState)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_FUNCTIONAL_STATE(sNewState));
	tOTG_GAHBCFG sTempGAHBCFG;
	sTempGAHBCFG.GAHBCFG = this -> m_pGAHBCFG -> GAHBCFG;
	sTempGAHBCFG.GINTMSK = 1;
	this -> m_pGAHBCFG -> GAHBCFG = sTempGAHBCFG.GINTMSK;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool OTG_HS::setRXFIFONonEmptyInterruptState(const tFunctionalState &sNewState)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_FUNCTIONAL_STATE(sNewState));
	tOTG_GINTMSK sTempGINTMSK;
	sTempGINTMSK.GINTMSK = this -> m_pGINTMSK -> GINTMSK;
	sTempGINTMSK.RXFLVLM = 1;
	this -> m_pGINTMSK -> GINTMSK = sTempGINTMSK.GINTMSK;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool OTG_HS::setTXFIFOEmptyInterruptState(const tFunctionalState &sNewState)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_FUNCTIONAL_STATE(sNewState));
	tOTG_GAHBCFG sTempGAHBCFG;
	sTempGAHBCFG.GAHBCFG = this -> m_pGAHBCFG -> GAHBCFG;
	sTempGAHBCFG.TXFELVL = 1;
	this -> m_pGAHBCFG -> GAHBCFG = sTempGAHBCFG.GAHBCFG;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool OTG_HS::setModeMismatchInterruptState(const tFunctionalState &sNewState)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_FUNCTIONAL_STATE(sNewState));
	tOTG_GINTMSK sTempGINTMSK;
	sTempGINTMSK.GINTMSK = this -> m_pGINTMSK -> GINTMSK;
	sTempGINTMSK.MMISM = sNewState;
	this -> m_pGINTMSK -> GINTMSK = sTempGINTMSK.GINTMSK;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool OTG_HS::setOTGInterruptState(const tFunctionalState &sNewState)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_FUNCTIONAL_STATE(sNewState));
	tOTG_GINTMSK sTempGINTMSK;
	sTempGINTMSK.GINTMSK = this -> m_pGINTMSK -> GINTMSK;
	sTempGINTMSK.OTGINT = sNewState;
	this -> m_pGINTMSK -> GINTMSK = sTempGINTMSK.GINTMSK;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool OTG_HS::setFSTimeoutCalibrationValue(const uint8_t &nTimeoutValue)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	tOTG_GUSBCFG sTempGUSBCFG;
	sTempGUSBCFG.GUSBCFG = this -> m_pGUSBCFG -> GUSBCFG;
	sTempGUSBCFG.TOCAL = (nTimeoutValue & 0b111);
	this -> m_pGUSBCFG -> GUSBCFG = sTempGUSBCFG.GUSBCFG;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool OTG_HS::setHNPCapabilityState(const tFunctionalState &sNewState)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_FUNCTIONAL_STATE(sNewState));
	tOTG_GUSBCFG sTempGUSBCFG;
	sTempGUSBCFG.GUSBCFG = this -> m_pGUSBCFG -> GUSBCFG;
	sTempGUSBCFG.HNPCAP = 1;
	this -> m_pGUSBCFG -> GUSBCFG = sTempGUSBCFG.GUSBCFG;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool OTG_HS::setSRPCapabilityState(const tFunctionalState &sNewState)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_FUNCTIONAL_STATE(sNewState));
	tOTG_GUSBCFG sTempGUSBCFG;
	sTempGUSBCFG.GUSBCFG = this -> m_pGUSBCFG -> GUSBCFG;
	sTempGUSBCFG.SRPCAP = 1;
	this -> m_pGUSBCFG -> GUSBCFG = sTempGUSBCFG.GUSBCFG;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool OTG_HS::setTurnaroundTimeValue(const uint8_t &nTurnaroundTimeValue)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	tOTG_GUSBCFG sTempGUSBCFG;
	sTempGUSBCFG.GUSBCFG = this -> m_pGUSBCFG -> GUSBCFG;
	sTempGUSBCFG.TRDT = ((nTurnaroundTimeValue & 0b1111) | 0b1001);
	this -> m_pGUSBCFG -> GUSBCFG = sTempGUSBCFG.GUSBCFG;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool OTG_HS::setDeviceModeScatterGatherDMAState(const tFunctionalState &sNewState)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_FUNCTIONAL_STATE(sNewState));
	tOTG_DCFG sTempDCFG;
	sTempDCFG.DCFG = this -> m_pDCFG -> DCFG;
	sTempDCFG.DESCDMA = sNewState;
	this -> m_pDCFG -> DCFG = sTempDCFG.DCFG;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool OTG_HS::setDeviceSpeed(const tDeviceSpeeds &sSpeed)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_OTG_HS_SPEED_VALUE(sSpeed));
	tOTG_DCFG sTempDCFG;
	sTempDCFG.DCFG = this -> m_pDCFG -> DCFG;
	sTempDCFG.DSPD = sSpeed;
	this -> m_pDCFG -> DCFG = sTempDCFG.DCFG;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool OTG_HS::setNonzeroLengthHandshakeState(const tFunctionalState &sNewState)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_FUNCTIONAL_STATE(sNewState));
	tOTG_DCFG sTempDCFG;
	sTempDCFG.DCFG = this -> m_pDCFG -> DCFG;
	sTempDCFG.NZLSOHSK = sNewState;
	this -> m_pDCFG -> DCFG = sTempDCFG.DCFG;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool OTG_HS::setPeriodicFrameIntervalValue(const tFrameIntervalValues &sFrameIntervalValue)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	assert_param(IS_OTG_HS_FRAME_INTERVAL_VALUE(sFrameIntervalValue));
	tOTG_DCFG sTempDCFG;
	sTempDCFG.DCFG = this -> m_pDCFG -> DCFG;
	sTempDCFG.PFIVL = sFrameIntervalValue;
	this -> m_pDCFG -> DCFG = sTempDCFG.DCFG;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool OTG_HS::getSoftDisconnect(tFlagStatus &sSoftDisconnect)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	sSoftDisconnect = ((this -> m_pDCTL -> SDIS == 1) ? SET : RESET);
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool OTG_HS::setSoftDisconnect(const tFlagStatus &sSoftDisconnect)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	tOTG_DCTL sTempDCTL;
	//
	sTempDCTL.DCTL = this -> m_pDCTL -> DCTL;
	sTempDCTL.SDIS = ((sSoftDisconnect == SET) ? 1 : 0);
	this -> m_pDCTL -> DCTL = sTempDCTL.DCTL;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool OTG_HS::isRXFIFOEmpty(void)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	tOTG_GINTSTS sTempGINTSTS;
	sTempGINTSTS.GINTSTS = this -> m_pGINTSTS -> GINTSTS;
	bReturnValue = (sTempGINTSTS.RXFLVL == 0);
      }
      return bReturnValue;
    }

    bool OTG_HS::setPHYState(const tFunctionalState &sState)
    {
      bool bReturnValue = false;
      //
      if(this -> getBase()) {
	tOTG_GUSBCFG sTempGUSBCFG;
	//
	sTempGUSBCFG.GUSBCFG = this -> m_pGUSBCFG -> GUSBCFG;
	sTempGUSBCFG.PHYSEL = 1;
	this -> m_pGUSBCFG -> GUSBCFG = sTempGUSBCFG.GUSBCFG;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool OTG_HS::isCurrentMode(const tOperatingModes &sMode)
    {
      bool bReturnValue = false;
      tOperatingModes sTempMode = UNKNOWN_MODE;
      tOTG_GINTSTS sTempGINTSTS;
      //
      if(this -> getBase()) {
	sTempGINTSTS.GINTSTS = this -> m_pGINTSTS -> GINTSTS;
	sTempMode = ((sTempGINTSTS.CMOD == 1) ? HOST_MODE : DEVICE_MODE);
	this -> m_pGINTSTS -> GINTSTS = sTempGINTSTS.GINTSTS;
	bReturnValue = (sTempMode == sMode);
      }
      return bReturnValue;
    }

    bool OTG_HS::init(const tOperatingModes &sMode)
    {
      bool bReturnValue = false;
      //
      if(coreInit(sMode)) {
	switch(sMode) {
	case UNKNOWN_MODE:
	  ;
	  break;

	case DEVICE_MODE:
	  bReturnValue = deviceInit();
	  break;

	case HOST_MODE:
	  bReturnValue = hostInit();
	  break;
	}
      }
      return bReturnValue;
    }

    bool OTG_HS::coreInit(const tOperatingModes &sOperatingMode,	\
			  const tFunctionalState &sPHYState,		\
			  const tFunctionalState &sVBusDetection,	\
			  const tFunctionalState &sHNPCapable,		\
			  const tFunctionalState &sSRPCapable,		\
			  const uint8_t &nFSTimeoutCalibration,		\
			  const uint8_t &nTurnaroundTime,		\
			  const tFunctionalState &sGlobalInterrupt,	\
			  const tFunctionalState &sMMISInterrupt,	\
			  const tFunctionalState &sOTGInterrupt,	\
			  const tFunctionalState &sSOFInterrupt,	\
			  const tFunctionalState &sRXFLVLInterrupt,	\
			  const tFunctionalState &sNPTXFEInterrupt,	\
			  const tFunctionalState &sGINAKEFFInterrupt,	\
			  const tFunctionalState &sGONAKEFFInterrupt,	\
			  const tFunctionalState &sESUSPInterrupt,	\
			  const tFunctionalState &sUSBSUSPInterrupt,	\
			  const tFunctionalState &sUSBRSTInterrupt,	\
			  const tFunctionalState &sENUMDNEInterrupt,	\
			  const tFunctionalState &sISOODRPInterrupt,	\
			  const tFunctionalState &sEOPFInterrupt,	\
			  const tFunctionalState &sIEPInterrupt,	\
			  const tFunctionalState &sOEPInterrupt,	\
			  const tFunctionalState &sIISOIXFRInterrupt,	\
			  const tFunctionalState &sIISOOXFRInterrupt,	\
			  const tFunctionalState &sFSUSPInterrupt,	\
			  const tFunctionalState &sRSTDETInterrupt,	\
			  const tFunctionalState &sPRTInterrupt,	\
			  const tFunctionalState &sHCInterrupt,		\
			  const tFunctionalState &sPTXFEInterrupt,	\
			  const tFunctionalState &sLPMInterrupt,	\
			  const tFunctionalState &sCIDSCHGInterrupt,	\
			  const tFunctionalState &sDISCInterrupt,	\
			  const tFunctionalState &sSRQInterrupt,	\
			  const tFunctionalState &sWUInterrupt)
    {
      bool bReturnValue = false;
      int nTimeout;
      tOperatingModes sTempOperatingMode;
      tOTG_GUSBCFG sTempGUSBCFG;
      tOTG_GCCFG sTempGCCFG;
      tOTG_GRSTCTL sTempGRSTCTL;
      tOTG_GAHBCFG sTempGAHBCFG;
      tOTG_GINTMSK sTempGINTMSK;
      tOTG_GINTSTS sTempGINTSTS;
      //
      // Enable the PHY.
      sTempGUSBCFG.GUSBCFG = this -> m_pGUSBCFG -> GUSBCFG;
      sTempGUSBCFG.PHYSEL = sPHYState;
      this -> m_pGUSBCFG -> GUSBCFG = sTempGUSBCFG.GUSBCFG;

      // Reset the core.
      sTempGRSTCTL.GRSTCTL = this -> m_pGRSTCTL -> GRSTCTL;
      sTempGRSTCTL.CSRST = 1;
      this -> m_pGRSTCTL -> GRSTCTL = sTempGRSTCTL.GRSTCTL;

      // Wait for core reset to occurr.
      nTimeout = 0;
      do {
	sTempGRSTCTL.GRSTCTL = this -> m_pGRSTCTL -> GRSTCTL;
      } while((sTempGRSTCTL.CSRST == 1) && (nTimeout++ <= 0xffff));
      if(nTimeout <= 0xffff) {

	// Enable HNP, SRP, TRDT and FDMOD.
	sTempGUSBCFG.GUSBCFG = this -> m_pGUSBCFG -> GUSBCFG;
	sTempGUSBCFG.TOCAL = nFSTimeoutCalibration;
	sTempGUSBCFG.SRPCAP = sSRPCapable;
	sTempGUSBCFG.HNPCAP = sHNPCapable;
	sTempGUSBCFG.TRDT = nTurnaroundTime;
	sTempGUSBCFG.FHMOD = ((sOperatingMode == HOST_MODE) ? 1 : 0);
	sTempGUSBCFG.FDMOD = ((sOperatingMode == DEVICE_MODE) ? 1 : 0);
	this -> m_pGUSBCFG -> GUSBCFG = sTempGUSBCFG.GUSBCFG;

	// Unmask the global interrupt.
	sTempGAHBCFG.GAHBCFG = this -> m_pGAHBCFG -> GAHBCFG;
	sTempGAHBCFG.GINTMSK = sGlobalInterrupt;
	this -> m_pGAHBCFG -> GAHBCFG = sTempGAHBCFG.GAHBCFG;

	// Unmask the interrupts.
	sTempGINTMSK.GINTMSK = this -> m_pGINTMSK -> GINTMSK;
	sTempGINTMSK.MMISM = sMMISInterrupt;
	sTempGINTMSK.SOFM = sSOFInterrupt;
	sTempGINTMSK.OTGINT = sOTGInterrupt;
	sTempGINTMSK.RXFLVLM = sRXFLVLInterrupt;
	sTempGINTMSK.NPTXFEM = sNPTXFEInterrupt;
	sTempGINTMSK.GINAKEFFM = sGINAKEFFInterrupt;
	sTempGINTMSK.GONAKEFFM = sGONAKEFFInterrupt;
	sTempGINTMSK.ESUSPM = sESUSPInterrupt;
	sTempGINTMSK.USBSUSPM = sUSBSUSPInterrupt;
	sTempGINTMSK.USBRST = sUSBRSTInterrupt;
	sTempGINTMSK.ENUMDNEM = sENUMDNEInterrupt;
	sTempGINTMSK.ISOODRPM = sISOODRPInterrupt;
	sTempGINTMSK.EOPFM = sEOPFInterrupt;
	sTempGINTMSK.IEPINT = sIEPInterrupt;
	sTempGINTMSK.OEPINT = sOEPInterrupt;
	sTempGINTMSK.IISOIXFRM = sIISOIXFRInterrupt;
	sTempGINTMSK.IPXFRM_IISOOXFRM = sIISOOXFRInterrupt;
	sTempGINTMSK.FSUSPM = sFSUSPInterrupt;
	sTempGINTMSK.RSTDETM = sRSTDETInterrupt;
	sTempGINTMSK.PRTIM = sPRTInterrupt;
	sTempGINTMSK.HCIM = sHCInterrupt;
	sTempGINTMSK.PTXFEM = sPTXFEInterrupt;
	sTempGINTMSK.LPMINTM = sLPMInterrupt;
	sTempGINTMSK.CIDSCHGM = sCIDSCHGInterrupt;
	sTempGINTMSK.DISCINT = sDISCInterrupt;
	sTempGINTMSK.SRQIM = sSRQInterrupt;
	sTempGINTMSK.WUIM = sWUInterrupt;
	this -> m_pGINTMSK -> GINTMSK = sTempGINTMSK.GINTMSK;

	sTempGCCFG.GCCFG = this -> m_pGCCFG -> GCCFG;
	sTempGCCFG.PWRDWN = sPHYState;
	sTempGCCFG.VBDEN = sVBusDetection;
	this -> m_pGCCFG -> GCCFG = sTempGCCFG.GCCFG;

	sTempGINTSTS.GINTSTS = this -> m_pGINTSTS -> GINTSTS;
	sTempOperatingMode = ((sTempGINTSTS.CMOD == 0) ? DEVICE_MODE : HOST_MODE);
	if(sTempOperatingMode == sOperatingMode)
	  bReturnValue = true;
      }
      return bReturnValue;
    }

    bool OTG_HS::deviceInit(const tFunctionalState &sDMAEnable,		\
			    const uint16_t &nTransmitThresholdLength,	\
			    const tFunctionalState &sReceiveThresholdEnable, \
			    const uint16_t &nReceiveThresholdLength,	\
			    const tDeviceSpeeds &sSpeed)
    {
      bool bReturnValue = false;
      tOTG_DCFG sTempDCFG;
      tOTG_DCTL sTempDCTL;
      //
      if(getBase()) {
	sTempDCFG.DCFG = this -> m_pDCFG -> DCFG;
	sTempDCFG.DESCDMA = (sDMAEnable == ENABLE ? 1 : 0);
	sTempDCFG.DSPD = sSpeed;
	sTempDCFG.NZLSOHSK = 1;
	this -> m_pDCFG -> DCFG = sTempDCFG.DCFG;
	//
	sTempDCTL.DCTL = this -> m_pDCTL -> DCTL;
	sTempDCTL.SDIS = 0;
	this -> m_pDCTL -> DCTL = sTempDCTL.DCTL;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool OTG_HS::hostInit(void)
    {
      /*
       * To initialize the core as host, the application must perform the following steps:
       *  1 - Program the HPRTINT in the OTG_GINTMSK register to unmask;
       *  2 - Program the OTG_HCFG register to select full-speed host;
       *  3 - Program the PPWR bit in OTG_HPRT to 1. This drives VBUS on the USB;
       *  4 - Wait for the PCDET interrupt in OTG_HPRT0. This indicates that a device is
       *      connecting to the port;
       *  5 - Program the PRST bit in OTG_HPRT to 1. This starts the reset process;
       *  6 - Wait at least 10 ms for the reset process to complete;
       *  7 - Program the PRST bit in OTG_HPRT to 0;
       *  8 - Wait for the PENCHNG interrupt in OTG_HPRT;
       *  9 - Read the PSPD bit in OTG_HPRT to get the enumerated speed;
       * 10 - Program the HFIR register with a value corresponding to the selected PHY clock 1;
       * 11 - Program the FSLSPCS field in the OTG_HCFG register following the speed of the
       *      device detected in step 9. If FSLSPCS has been changed a port reset must be
       *      performed;
       * 12 - Program the OTG_GRXFSIZ register to select the size of the receive FIFO;
       * 13 - Program the OTG_HNPTXFSIZ register to select the size and the start address of the
       *      Non-periodic transmit FIFO for non-periodic transactions;
       * 14 - Program the OTG_HPTXFSIZ register to select the size and start address of the
       *      periodic transmit FIFO for periodic transactions.
       * To communicate with devices, the system software must initialize and enable at least one
       * channel.
       */
      bool bReturnValue = false;
      //
      return bReturnValue;
    }

  }

#ifdef __cplusplus
}
#endif

// end of stm32h7xx_otg_hs.cpp file.
