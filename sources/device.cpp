//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// device.cpp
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

#include "device.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  namespace DEVICE {

    device::device(uint32_t nBase) : m_pBase(reinterpret_cast<__IO uint32_t * const>(nBase))
    {
    }

    device::device(const device &d)
    {
      *this = d;
    }

    device::~device()
    {
    }

    device &device::operator=(const device &d)
    {
      m_pBase = d.m_pBase;
      return *this;
    }

    __IO uint32_t *device::operator[](const int32_t &offset)
    {
      __IO uint32_t *pReturnValue;
      //
      pReturnValue = reinterpret_cast< __IO uint32_t * >(m_pBase + (offset >> 2));
      return pReturnValue;
    }

    __IO const uint32_t *device::operator[](const int32_t &offset) const
    {
      __IO const uint32_t *pReturnValue;
      //
      pReturnValue = reinterpret_cast< __IO const uint32_t * >(m_pBase + (offset >> 2));
      return pReturnValue;
    }

    void device::setBase(const uint32_t &nBase)
    {
      m_pBase = reinterpret_cast< __IO uint32_t * >(nBase);
    }

    __IO uint32_t *device::getBase(void)
    {
      return m_pBase;
    }

    void device::setRegister(const int32_t &offset, const uint32_t &value)
    {
      __IO uint32_t *p = reinterpret_cast< __IO uint32_t * >(m_pBase + (offset >> 2));
      *p = value;
    }

    uint32_t device::getRegister(const int32_t &offset)
    {
      __IO uint32_t *p = reinterpret_cast< __IO uint32_t * >(m_pBase + (offset >> 2));
      return *p;
    }

    bool device::copyRegistersBlock(__IO uint8_t *pDestination,	\
				    __IO uint8_t *pSource,	\
				    const size_t &nCount)
    {
      bool bReturnValue = false;
      //
      if(pDestination && pSource) {
	for(size_t i = 0; i < nCount; i++)
	  *(pDestination + i) = *(pSource + i);
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool device::copyRegistersBlock(__IO uint16_t *pDestination,	\
				    __IO uint16_t *pSource,		\
				    const size_t &nCount)
    {
      bool bReturnValue = false;
      //
      if(pDestination && pSource) {
	for(size_t i = 0; i < nCount; i++)
	  *(pDestination + i) = *(pSource + i);
	bReturnValue = true;
      }
      return bReturnValue;
    }

    bool device::copyRegistersBlock(__IO uint32_t *pDestination,	\
				    __IO uint32_t *pSource,		\
				    const size_t &nCount)
    {
      bool bReturnValue = false;
      //
      if(pDestination && pSource) {
	for(size_t i = 0; i < nCount; i++)
	  *(pDestination + i) = *(pSource + i);
	bReturnValue = true;
      }
      return bReturnValue;
    }

  }

#ifdef __cplusplus
}
#endif

// end of device.cpp file.
