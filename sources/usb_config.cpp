//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// usb_config.cpp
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

#include "usb_config.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  namespace USB {

    bool USB_AddToDescriptor(uint8_t *pData,				\
			     uint16_t *pOffset,				\
			     uint8_t *pConfigurationBuffer)
    {
      bool bReturnValue = false;
      uint16_t nLength = pData[ 0 ];
      //
      if(pData) {
	if(pOffset) {
	  if(pConfigurationBuffer) {
	    for(int i = 0; i < nLength; i++) {
	      pConfigurationBuffer[ i + *pOffset ] = pData[ i ];
	    }
	    bReturnValue = true;
	  }
	}
      }
      return bReturnValue;
    }

    uint8_t *USB_GetConfigDescriptor(uint16_t *pLength,			\
				     uint8_t *pConfigurationBuffer,	\
				     tUSB_DescriptorConfig *pDescriptorConfig, \
				     tUSB_DescriptorInterface *pDescriptorInterface, \
				     tUSB_DescriptorEndpoint *pDescriptorEndpoint)
    {
      uint8_t *pReturnValue = nullptr;
      //
      if(pConfigurationBuffer[ 0 ] == 0) {
	uint16_t nOffset = 0;
	//
	if(USB_AddToDescriptor(reinterpret_cast< uint8_t * >(pDescriptorConfig), &nOffset)) {
	  if(USB_AddToDescriptor(reinterpret_cast< uint8_t * >(&pDescriptorInterface[ 0 ]), &nOffset)) {
	    if(USB_AddToDescriptor(reinterpret_cast< uint8_t * >(&pDescriptorEndpoint[ 0 ]), &nOffset)) {
	      if(USB_AddToDescriptor(reinterpret_cast< uint8_t * >(&pDescriptorEndpoint[ 1 ]), &nOffset)) {
		*pLength = sizeof(pConfigurationBuffer);
		pReturnValue = pConfigurationBuffer;
	      }
	    }
	  }
	}
      }
      return pReturnValue;
    }

    bool USB_ClearSRAM(uint8_t *pBuffer)
    {
      bool bReturnValue = false;
      //
      if(pBuffer) {
	for(int i = 0; i < 1024; i++)
	  pBuffer[ i ] = 0;
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool USB_EndpointInit(OTG_HS::OTG_HS &sDevice,			\
			  const std::array< void *, 9 > &sOutEPBuffers, \
			  const std::array< void *, 9 > &sInEPBuffers)
    {
      bool bReturnValue = false;
      OTG_HS::tOTG_DOEPCTL0 sTempDOEPCTL0;
      OTG_HS::tOTG_DOEPCTL sTempDOEPCTL;
      OTG_HS::tOTG_DAINTMSK sTempDAINTMSK;
      OTG_HS::tOTG_DOEPMSK sTempDOEPMSK;
      OTG_HS::tOTG_DIEPMSK sTempDIEPMSK;
      OTG_HS::tOTG_GRXFSIZ sTempGRXFSIZ;
      OTG_HS::tOTG_DIEPTXF0 sTempDIEPTXF0;
      OTG_HS::tOTG_DOEPTSIZ0 sTempDOEPTSIZ0;
      //
      // 1. Set NAK for all OUT endpoints;
      sTempDOEPCTL0.DOEPCTL0 = sDevice.getDOEPCTL0() -> DOEPCTL0;
      sTempDOEPCTL0.SNAK = 1;
      sDevice.getDOEPCTL0() -> DOEPCTL0 = sTempDOEPCTL0.DOEPCTL0;
      for(auto p = sDevice.getDOEPCTLArray().begin(); p != sDevice.getDOEPCTLArray().end(); p++) {
	sTempDOEPCTL.DOEPCTL= (*p) -> DOEPCTL;
	sTempDOEPCTL.SNAK = 1;
	(*p) -> DOEPCTL = sTempDOEPCTL.DOEPCTL;
      }

      // 2. Unmask the following interrupt bits;
      sTempDAINTMSK.DAINTMSK = sDevice.getDAINTMSK() -> DAINTMSK;
      sTempDAINTMSK.IEPM = 1;
      sTempDAINTMSK.OEPM = 1;
      sDevice.getDAINTMSK() -> DAINTMSK = sTempDAINTMSK.DAINTMSK;
      //
      sTempDOEPMSK.DOEPMSK = sDevice.getDOEPMSK() -> DOEPMSK;
      sTempDOEPMSK.STUPM = 1;
      sTempDOEPMSK.XFRCM = 1;
      sDevice.getDOEPMSK() -> DOEPMSK = sTempDOEPMSK.DOEPMSK;
      //
      sTempDIEPMSK.DIEPMSK = sDevice.getDIEPMSK() -> DIEPMSK;
      sTempDIEPMSK.XFRCM = 1;
      sTempDIEPMSK.TOM = 1;
      sDevice.getDIEPMSK() -> DIEPMSK = sTempDIEPMSK.DIEPMSK;

      // 3. Setup the data FIFO RAM for each of the FIFOs;
      sTempGRXFSIZ.GRXFSIZ = sDevice.getGRXFSIZ() -> GRXFSIZ;
      sTempGRXFSIZ.RXFD = 13;
      sDevice.getGRXFSIZ() -> GRXFSIZ = sTempGRXFSIZ.GRXFSIZ;
      //
      sTempDIEPTXF0.DIEPTXF0 = sDevice.getDIEPTXF0() -> DIEPTXF0;
      sTempDIEPTXF0.TX0FD = 16;
      sTempDIEPTXF0.TX0FSA = 0;
      sDevice.getDIEPTXF0() -> DIEPTXF0 = sTempDIEPTXF0.DIEPTXF0;

      // 4. Program the following fields in the endpoint-specific registers for
      //    conrol OUT endpoint 0 to receive a SETUP packet;
      //    - STUPCNT = 3 in OTG_DOEPTSIZ0 (to receive up to 4 back-to-back
      //      SETUP packets.
      sTempDOEPTSIZ0.DOEPTSIZ0 = sDevice.getDOEPTSIZ0() -> DOEPTSIZ0;
      sTempDOEPTSIZ0.STUPCNT = 3;
      sDevice.getDOEPTSIZ0() -> DOEPTSIZ0 = sTempDOEPTSIZ0.DOEPTSIZ0;

      // 5. For USB OTG_HS in DMA mode, the OTG_DOEPDMA0 register should have a valid
      //    memory address to store any SETUP packets received.
      int i = 0;
      for(auto p = sOutEPBuffers.begin(); p != sOutEPBuffers.end(); p++) {
	sDevice.getDOEPDMA(i++) -> DOEPDMA = (uint32_t) (*p);
      }
      i = 0;
      for(auto p = sInEPBuffers.begin(); p != sInEPBuffers.end(); p++) {
	sDevice.getDIEPDMA(i++) -> DIEPDMA = (uint32_t) (*p);
      }
      //
      return bReturnValue;
    }

    bool USB_InitOnEnumeration(OTG_HS::OTG_HS &sDevice)
    {
      bool bReturnValue = false;
      OTG_HS::tDeviceSpeeds sSpeed;
      OTG_HS::tOTG_DSTS sTempDSTS;
      OTG_HS::tOTG_DIEPCTL sTempDIEPCTL;
      OTG_HS::tOTG_DOEPCTL0 sTempDOEPCTL0;
      //
      sTempDSTS.DSTS = sDevice.getDSTS() -> DSTS;
      sSpeed = (OTG_HS::tDeviceSpeeds) sTempDSTS.ENUMSPD;
      //
      sTempDIEPCTL.DIEPCTL = sDevice.getDIEPCTL(0) -> DIEPCTL;
      sTempDIEPCTL.MPSIZ = 2047;
      sDevice.getDIEPCTL(0) -> DIEPCTL = sTempDIEPCTL.DIEPCTL;
      //
      sTempDOEPCTL0.DOEPCTL0 = sDevice.getDOEPCTL0() -> DOEPCTL0;
      sTempDOEPCTL0.MPSIZ = OTG_HS::PACKET_64_BYTES;
      sDevice.getDOEPCTL0() -> DOEPCTL0 = sTempDOEPCTL0.DOEPCTL0;
      return bReturnValue;
    }

  }

#ifdef __cplusplus
}
#endif

// end of usb_config.cpp file.
