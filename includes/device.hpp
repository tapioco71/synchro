//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// device.hpp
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

#ifndef __DEVICE_HPP
#define __DEVICE_HPP

#define __CORTEX_M 0x07
#define __FPU_PRESENT 1
#define __MPU_PRESENT 1
#define __NVIC_PRIO_BITS 4

#include <cinttypes>

#include "log.hpp"
#include "error.hpp"
#include "core_cm7_types.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  namespace DEVICE {

    class device
    {
    public:
      device(uint32_t nBase = 0);
      device(const device &);
      ~device();

    public:
      device &operator=(const device &);

    public:
      __IO uint32_t *operator[](const int32_t &);
      __IO const uint32_t *operator[](const int32_t &) const;

    public:
      void setBase(const uint32_t &nBase = 0);
      __IO uint32_t *getBase(void);
      void setRegister(const int32_t &, const uint32_t &);
      uint32_t getRegister(const int32_t &);
      bool copyRegistersBlock(__IO uint8_t *, __IO uint8_t *, const size_t &);
      bool copyRegistersBlock(__IO uint16_t *, __IO uint16_t *, const size_t &);
      bool copyRegistersBlock(__IO uint32_t *, __IO uint32_t *, const size_t &);

    private:
      __IO uint32_t *m_pBase;
    };

  }

#ifdef __cplusplus
}
#endif

#endif // __DEVICE_HPP

// end of device.hpp file.
