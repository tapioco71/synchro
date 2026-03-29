//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// ota5180a.hpp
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

#ifndef __OTA5180A_HPP
#define __OTA5180A_HPP

#include <cstdint>
#include <cinttypes>
#include <algorithm>
#include <array>
#include <iterator>

#include "core_cm7.hpp"
#include "stm32h7xx.hpp"

#define OTA5180A_ADDRESS 0b01110000

#ifdef __cplusplus
extern "C" {
#endif

  namespace OTA5180A {

    enum tagRCCRegistersOffsets {
      OTA5180A_R0 = 0x00,
      OTA5180A_R1,
      OTA5180A_R2,
      OTA5180A_R3,
      OTA5180A_R4,
      OTA5180A_R5,
      OTA5180A_R6,
      OTA5180A_R7,
      OTA5180A_R8,
      OTA5180A_R9,
      OTA5180A_R10,
      OTA5180A_R11,
      OTA5180A_R12,
      OTA5180A_R13,
      OTA5180A_R14,
      OTA5180A_R15,
      OTA5180A_R16,
      OTA5180A_R17,
      OTA5180A_R18,
      OTA5180A_R23 = 0x17,
      OTA5180A_R24,
      OTA5180A_R25,
      OTA5180A_R26,
      OTA5180A_R27,
      OTA5180A_R28,
      OTA5180A_R29,
      OTA5180A_R30,
    };

    // CR Register.
    union tagOTA5180A_R0 {
      __IO uint8_t R0;
      struct {
	__IO uint8_t : 5;
	__IO uint8_t HDIR : 1;
	__IO uint8_t VDIR : 1;
	__IO uint8_t : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R0 tOTA5180A_R0;

    union tagOTA5180A_R1 {
      __IO uint8_t R1;
      struct {
	__IO uint8_t DISP : 1;
	__IO uint8_t SHDB1 : 1;
	__IO uint8_t SHDB2 : 1;
	__IO uint8_t GRB : 1;
	__IO uint8_t : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R1 tOTA5180A_R1;

    union tagOTA5180A_R2 {
      __IO uint8_t R2;
      __IO uint8_t CONTRAST;
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R2 tOTA5180A_R2;

    union tagOTA5180A_R3 {
      __IO uint8_t R3;
      struct {
	__IO uint8_t SUBCONTRAST : 7;
	__IO uint8_t : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R3 tOTA5180A_R3;

    union tagOTA5180A_R4 {
      __IO uint8_t R4;
      struct {
	__IO uint8_t SUBCONTRASTB : 7;
	__IO uint8_t : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R4 tOTA5180A_R4;

    union tagOTA5180A_R5 {
      __IO uint8_t R5;
      __IO uint8_t BRIGHTNESS;
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R5 tOTA5180A_R5;

    union tagOTA5180A_R6 {
      __IO uint8_t R6;
      struct {
	__IO uint8_t SUBBRIGHTNESS : 7;
	__IO uint8_t : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R6 tOTA5180A_R6;

    union tagOTA5180A_R7 {
      __IO uint8_t R7;
      struct {
	__IO uint8_t SUBBRIGHTNESSB : 7;
	__IO uint8_t : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R7 tOTA5180A_R7;

    union tagOTA5180A_R8 {
      __IO uint8_t R8;
      __IO uint8_t HBLANKING;
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R8 tOTA5180A_R8;

    union tagOTA5180A_R9 {
      __IO uint8_t R9;
      struct {
	__IO uint8_t VBLANKING : 6;
	__IO uint8_t HDPOL : 1;
	__IO uint8_t VDPOL : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R9 tOTA5180A_R9;

    union tagOTA5180A_R10 {
      __IO uint8_t R10;
      struct {
	__IO uint8_t PUMP1 : 2;
	__IO uint8_t PUMP2 : 2;
	__IO uint8_t PUMP3 : 2;
	__IO uint8_t DCLKPOL : 1;
	__IO uint8_t SYNC : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R10 tOTA5180A_R10;

    union tagOTA5180A_R11 {
      __IO uint8_t R11;
      struct {
	__IO uint8_t PFM_DUTY : 2;
	__IO uint8_t DRV_FREQ : 2;
	__IO uint8_t BL_DRV : 2;
	__IO uint8_t LED_VFB : 2;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R11 tOTA5180A_R11;

    union tagOTA5180A_R12 {
      __IO uint8_t R12;
      struct {
	__IO uint8_t LED_ON_RATIO : 4;
	__IO uint8_t LED_ON_CYCLE : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R12 tOTA5180A_R12;

    union tagOTA5180A_R13 {
      __IO uint8_t R13;
      struct {
	__IO uint8_t : 4;
	__IO uint8_t OP : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R13 tOTA5180A_R13;

    union tagOTA5180A_R14 {
      __IO uint8_t R14;
      struct {
	__IO uint8_t : 2;
	__IO uint8_t LC_TYPE : 3;
	__IO uint8_t : 3;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R14 tOTA5180A_R14;

    union tagOTA5180A_R15 {
      __IO uint8_t R15;
      struct {
	__IO uint8_t VGL_SEL : 3;
	__IO uint8_t VGH_SEL : 3;
	__IO uint8_t : 2;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R15 tOTA5180A_R15;

    union tagOTA5180A_R16 {
      __IO uint8_t R16;
      struct {
	__IO uint8_t : 3;
	__IO uint8_t INVERSION : 2;
	__IO uint8_t : 2;
	__IO uint8_t AUTO_DETECT : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R16 tOTA5180A_R16;

    union tagOTA5180A_R17 {
      __IO uint8_t R17;
      struct {
	__IO uint8_t VCOMH : 7;
	__IO uint8_t : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R17 tOTA5180A_R17;

    union tagOTA5180A_R18 {
      __IO uint8_t R18;
      struct {
	__IO uint8_t VCOML : 7;
	__IO uint8_t : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R18 tOTA5180A_R18;

    union tagOTA5180A_R23 {
      __IO uint8_t R23;
      struct {
	__IO uint8_t GM_V2 : 3;
	__IO uint8_t : 5;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R23 tOTA5180A_R23;

    union tagOTA5180A_R24 {
      __IO uint8_t R24;
      struct {
	__IO uint8_t GM_V3 : 3;
	__IO uint8_t : 5;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R24 tOTA5180A_R24;

    union tagOTA5180A_R25 {
      __IO uint8_t R25;
      struct {
	__IO uint8_t GM_V4 : 3;
	__IO uint8_t : 5;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R25 tOTA5180A_R25;

    union tagOTA5180A_R26 {
      __IO uint8_t R26;
      struct {
	__IO uint8_t GM_V5 : 3;
	__IO uint8_t : 5;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R26 tOTA5180A_R26;

    union tagOTA5180A_R27 {
      __IO uint8_t R27;
      struct {
	__IO uint8_t GM_V6 : 3;
	__IO uint8_t : 5;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R27 tOTA5180A_R27;

    union tagOTA5180A_R28 {
      __IO uint8_t R28;
      struct {
	__IO uint8_t GM_V7 : 3;
	__IO uint8_t : 5;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R28 tOTA5180A_R28;

    union tagOTA5180A_R29 {
      __IO uint8_t R29;
      struct {
	__IO uint8_t GM_V8 : 3;
	__IO uint8_t : 5;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R29 tOTA5180A_R29;

    union tagOTA5180A_R30 {
      __IO uint8_t R30;
      struct {
	__IO uint8_t GM_V9 : 3;
	__IO uint8_t : 5;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTA5180A_R30 tOTA5180A_R30;

    // OTA5180A device class.
    class OTA5180A {
    public:
      OTA5180A(void);
      OTA5180A(const OTA5180A &);
      ~OTA5180A(void);

    public:
      OTA5180A &operator=(const OTA5180A &);

    public:

    private:
    };

  }

#ifdef __cplusplus
}
#endif

#endif // __OTA5180A_HPP

// end of ota5180a.hpp file.
