//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// usb_config.hpp
//
// Copyright 2022-2024 Angelo Rossi <angelo.rossi.homelab@gmail.com>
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

#ifndef __USB_CONFIG_HPP
#define __USB_CONFIG_HPP

#include <cstdlib>
#include <cstdint>
#include <cmath>
#include <complex>
#include <array>
#include <vector>

#include "core_cm7_types.hpp"
#include "stm32h7xx.hpp"
#include "stm32h7xx_otg_hs.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  namespace USB {

    // Types.
    struct tagUSB_DescriptorString {
      uint8_t m_nLength;
      uint8_t m_nType;
    };

    typedef struct tagUSB_DescriptorString tUSB_DescriptorString;

    struct tagUSB_DescriptorDevice {
      uint8_t m_nLength;
      uint8_t m_nType;
      uint16_t m_nUSBVersion;
      uint8_t m_nDeviceClass;
      uint8_t m_nDeviceSubClass;
      uint8_t m_nDeviceProtocol;
      uint8_t m_nMaximumPacketSize;
      uint16_t m_nVendorID;
      uint16_t m_nProductID;
      uint16_t m_nDeviceVersion;
      uint8_t m_nManufacturer;
      uint8_t m_nProduct;
      uint8_t m_nSerialNumber;
      uint8_t m_nConfigurations;
    };

    typedef struct tagUSB_DescriptorDevice tUSB_DescriptorDevice;

    struct tagUSB_DescriptorConfig {
      uint8_t m_nLength;
      uint8_t m_nType;
      uint16_t m_nTotalLength;
      uint8_t m_nInterfaces;
      uint8_t m_nConfigurationID;
      uint8_t m_nConfiguration;
      uint8_t m_nAttributes;
      uint8_t m_nMaximumPower;
    } __attribute__ ((packed));

    typedef struct tagUSB_DescriptorConfig tUSB_DescriptorConfig;

    struct tagUSB_DescriptorInterface {
      uint8_t m_nLength;
      uint8_t m_nType;
      uint8_t m_nInterfaceID;
      uint8_t m_nAlternateID;
      uint8_t m_nEndpoints;
      uint8_t m_nClass;
      uint8_t m_nSubClass;
      uint8_t m_nProtocol;
      uint8_t m_nInterface;
    } __attribute__ ((packed));

    typedef struct tagUSB_DescriptorInterface tUSB_DescriptorInterface;

    struct tagUSB_DescriptorEndpoint {
      uint8_t m_nLength;
      uint8_t m_nType;
      uint8_t m_nAddress;
      uint8_t m_nAttributes;
      uint8_t m_nMaximumPacketSize;
      uint8_t m_nInterval;
    } __attribute__ ((packed));

    typedef struct tagUSB_DescriptorEndpoint tUSB_DescriptorEndpoint;

    struct tagUSB_BTable {
      uint16_t m_nAddressTx;
      uint16_t m_nCountTx;
      uint16_t m_nAddressRx;
      uint16_t m_nCountRx;
    };

    typedef struct tagUSB_BTable tUSB_BTable;

    // Variables

    // Functions.
    bool USB_AddToDescriptor(uint8_t * = nullptr,	\
			     uint16_t * = nullptr,	\
			     uint8_t * = nullptr);
    uint8_t *USB_GetConfigDescriptor(uint16_t * = nullptr,		\
				     uint8_t * = nullptr,		\
				     tUSB_DescriptorConfig * = nullptr, \
				     tUSB_DescriptorInterface * = nullptr, \
				     tUSB_DescriptorEndpoint * = nullptr);
    bool USB_ClearSRAM(uint8_t * = nullptr);
    bool USB_EndpointInit(OTG_HS::OTG_HS &,				\
			  const std::array< void *, 9 > & = {},		\
			  const std::array< void *, 9 > & = {});
    bool USB_InitOnEnumeration(OTG_HS::OTG_HS &);

  }

#ifdef __cplusplus
}
#endif

#endif // __USB_CONFIG_HPP

// end of usb_config.hpp file.
