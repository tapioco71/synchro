//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_hsem.hpp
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

#ifndef __STM32H7XX_HSEM_HPP
#define __STM32H7XX_HSEM_HPP

#include <cstdint>
#include <cinttypes>
#include <algorithm>
#include <array>
#include <iterator>

#include "utilities.hpp"
#include "queue.hpp"
#include "error.hpp"
#include "core_cm7.hpp"
#include "stm32h7xx.hpp"
#include "stm32h7xx_it.hpp"

#define HSEM_BASE ((uint32_t) (AHB4BUS_BASE + 0x6400))

/* Exported constants --------------------------------------------------------*/

#ifdef __cplusplus
extern "C" {
#endif

#define IS_HSEM_LOCK_NAME(n) ((n >= 0) &&       \
                              (n <= 31))
#define IS_HSEM_PROCID_VALUE(n) ((n >= 0) &&    \
                                 (n <= 0b1111))
#define IS_HSEM_MASTERID_VALUE(n) ((n >= 0) &&          \
                                   (n <= 0b11111111))

  namespace HSEM {

    enum tagRCCRegistersOffsets {
      HSEM_R0 = 0x000,
      HSEM_R1 = 0x004,
      HSEM_R2 = 0x008,
      HSEM_R3 = 0x00c,
      HSEM_R4 = 0x010,
      HSEM_R5 = 0x014,
      HSEM_R6 = 0x018,
      HSEM_R7 = 0x01c,
      HSEM_R8 = 0x020,
      HSEM_R9 = 0x024,
      HSEM_R10 = 0x028,
      HSEM_R11 = 0x02c,
      HSEM_R12 = 0x030,
      HSEM_R13 = 0x034,
      HSEM_R14 = 0x038,
      HSEM_R15 = 0x03c,
      HSEM_R16 = 0x040,
      HSEM_R17 = 0x044,
      HSEM_R18 = 0x048,
      HSEM_R19 = 0x04c,
      HSEM_R20 = 0x050,
      HSEM_R21 = 0x054,
      HSEM_R22 = 0x058,
      HSEM_R23 = 0x05c,
      HSEM_R24 = 0x060,
      HSEM_R25 = 0x064,
      HSEM_R26 = 0x068,
      HSEM_R27 = 0x06c,
      HSEM_R28 = 0x070,
      HSEM_R29 = 0x074,
      HSEM_R30 = 0x078,
      HSEM_R31 = 0x07c,
      HSEM_RLR0 = 0x080,
      HSEM_RLR1 = 0x084,
      HSEM_RLR2 = 0x088,
      HSEM_RLR3 = 0x08c,
      HSEM_RLR4 = 0x090,
      HSEM_RLR5 = 0x094,
      HSEM_RLR6 = 0x098,
      HSEM_RLR7 = 0x09c,
      HSEM_RLR8 = 0x0a0,
      HSEM_RLR9 = 0x0a4,
      HSEM_RLR10 = 0x0a8,
      HSEM_RLR11 = 0x0ac,
      HSEM_RLR12 = 0x0b0,
      HSEM_RLR13 = 0x0b4,
      HSEM_RLR14 = 0x0b8,
      HSEM_RLR15 = 0x0bc,
      HSEM_RLR16 = 0x0c0,
      HSEM_RLR17 = 0x0c4,
      HSEM_RLR18 = 0x0c8,
      HSEM_RLR19 = 0x0cc,
      HSEM_RLR20 = 0x0d0,
      HSEM_RLR21 = 0x0d4,
      HSEM_RLR22 = 0x0d8,
      HSEM_RLR23 = 0x0dc,
      HSEM_RLR24 = 0x0e0,
      HSEM_RLR25 = 0x0e4,
      HSEM_RLR26 = 0x0e8,
      HSEM_RLR27 = 0x0ec,
      HSEM_RLR28 = 0x0f0,
      HSEM_RLR29 = 0x0f4,
      HSEM_RLR30 = 0x0f8,
      HSEM_RLR31 = 0x0fc,
      HSEM_IER = 0x100,
      HSEM_ICR = 0x104,
      HSEM_ISR = 0x108,
      HSEM_MISR = 0x10c,
      HSEM_CR = 0x140,
      HSEM_KEYR = 0x144,
    };

    // CR Register.
    union tagHSEM_R {
      __IO uint32_t R;
      __IO struct {
	uint32_t PROCID : 8;
	uint32_t MASTERID : 4;
	uint32_t : 19;
	uint32_t LOCK : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagHSEM_R tHSEM_R;

    union tagHSEM_RLR {
      __IO uint32_t RLR;
      __IO struct {
	uint32_t PROCID : 8;
	uint32_t MASTERID : 4;
	uint32_t : 19;
	uint32_t LOCK : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagHSEM_RLR tHSEM_RLR;

    union tagHSEM_IER {
      __IO uint32_t IER;
      __IO uint32_t ISE;
    } __attribute__ ((packed));

    typedef __IO union tagHSEM_RLR tHSEM_IER;

    union tagHSEM_ICR {
      __IO uint32_t ICR;
      __IO uint32_t ISC;
    } __attribute__ ((packed));

    typedef __IO union tagHSEM_ICR tHSEM_ICR;

    union tagHSEM_ISR {
      __IO uint32_t ISR;
      __IO uint32_t ISF;
    } __attribute__ ((packed));

    typedef __IO union tagHSEM_ISR tHSEM_ISR;

    union tagHSEM_MISR {
      __IO uint32_t MISR;
      __IO uint32_t MISF;
    } __attribute__ ((packed));

    typedef __IO union tagHSEM_MISR tHSEM_MISR;

    union tagHSEM_CR {
      __IO uint32_t CR;
      __IO struct {
	uint32_t : 8;
	uint32_t MASTERID : 4;
	uint32_t : 4;
	uint32_t KEY : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagHSEM_CR tHSEM_CR;

    union tagHSEM_KEYR {
      __IO uint32_t KEYR;
      __IO struct {
	uint32_t : 16;
	uint32_t KEY : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagHSEM_KEYR tHSEM_KEYR;

    // HSEM device class.
    class HSEM : public DEVICE::device {
    public:
      HSEM(const uint32_t &nBase = 0);
      HSEM(const HSEM &);
      ~HSEM();

    public:
      HSEM &operator=(const HSEM &);

    public:
      tHSEM_R *getR(const size_t &);
      tHSEM_RLR *getRLR(const size_t &);
      tHSEM_IER *getIER(void);
      tHSEM_ICR *getICR(void);
      tHSEM_ISR *getISR(void);
      tHSEM_MISR *getMISR(void);
      tHSEM_CR *getCR(void);
      tHSEM_KEYR *getKEYR(void);
      bool init(void);
      bool deInit(void);
      bool writeLock(const size_t &,                \
                     const uint8_t &,               \
                     const uint8_t &);
      bool readLock(const size_t &,             \
                    const uint8_t &);
      bool unlock(const size_t &,
                  const uint8_t &,              \
                  const uint8_t &);

    private:
      std::array< tHSEM_R *, 32 > m_sR;
      std::array< tHSEM_RLR *, 32 > m_sRLR;
      tHSEM_IER *m_pIER;
      tHSEM_ICR *m_pICR;
      tHSEM_ISR *m_pISR;
      tHSEM_MISR *m_pMISR;
      tHSEM_CR *m_pCR;
      tHSEM_KEYR *m_pKEYR;
    };

#ifdef __cplusplus
  }
#endif

}

#endif // __STM32H7XX_HSEM_HPP

// end of stm32h7xx_hsem.hpp file.
