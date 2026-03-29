//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_octospim.hpp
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

#ifndef __STM32H7XX_OCTOSPIM_HPP
#define __STM32H7XX_OCTOSPIM_HPP

#include <cstdint>
#include <cinttypes>
#include <ctime>
#include <algorithm>
#include <list>
#include <array>
#include <iterator>

#include "utilities.hpp"
#include "queue.hpp"
#include "error.hpp"
#include "stm32h7xx.hpp"
#include "core_cm7.hpp"
#include "stm32h7xx_it.hpp"


#define OCTOSPIM_BASE ((uint32_t) (AHB3BUS_BASE + 0x0000B400))

#ifdef __cplusplus
extern "C" {
#endif

  namespace OCTOSPIM {

    enum tagRegistersOffsets {
      OCTOSPIM_CR = 0x0000,
      OCTOSPIM_P1CR = 0x0004,
      OCTOSPIM_P2CR = 0x0008
    };

    typedef enum tagRegistersOffsets tRegisterOffsets;

    // OCTOSPIM device registers.
    // OCTOSPIM CR register.
    union tagOCTOSPIM_CR {
      __IO uint32_t CR;
      __IO struct {
	uint32_t MUXEN : 1;
	uint32_t : 15;
	uint32_t REQ2ACK_TIME : 8;
	uint32_t : 8;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPIM_CR tOCTOSPIM_CR;

    // OCTOSPIM PnCR register.
    union tagOCTOSPIM_PxCR {
      __IO uint32_t PCR;
      __IO struct {
	uint32_t CLKEN : 1;
	uint32_t CLKSRC : 1;
	uint32_t : 2;
	uint32_t DQSEN : 1;
	uint32_t DQSSRC : 1;
        uint32_t : 2;
	uint32_t NCSEN : 1;
	uint32_t NCSSRC : 1;
        uint32_t : 6;
	uint32_t IOLEN : 1;
	uint32_t IOLSRC : 2;
        uint32_t : 5;
	uint32_t IOHEN : 1;
	uint32_t IOHSRC : 2;
        uint32_t : 5;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPIM_PxCR tOCTOSPIM_PxCR;

    // OCTOSPIM device class.
    class OCTOSPIM : public DEVICE::device
    {
    public:
      OCTOSPIM(const uint32_t & = 0);
      OCTOSPIM(const OCTOSPIM &);
      ~OCTOSPIM();

    public:
      OCTOSPIM &operator=(const OCTOSPIM &);

    public:
      tOCTOSPIM_CR *getCR(void);
      tOCTOSPIM_PxCR *getPxCR(const size_t &);

    public:
      bool init(void);
      int deinit(void);

    private:
      tOCTOSPIM_CR *m_pCR;
      std::array< tOCTOSPIM_PxCR *, 2 > m_sPxCR;
    };

  }

#ifdef __cplusplus
}
#endif

#endif // __STM32H7XX_OCTOSPIM_HPP

// end of stm32h7xx_octospim.hpp file.
