//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_dmamux.hpp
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

#ifndef __STM32H7XX_DMAMUX_HPP
#define __STM32H7XX_DMAMUX_HPP

#include <cstdint>
#include <cinttypes>
#include <ctime>
#include <iterator>
#include <list>

#include "utilities.hpp"
#include "queue.hpp"
#include "error.hpp"
#include "stm32h7xx.hpp"
#include "core_cm7.hpp"
#include "stm32h7xx_it.hpp"

#define DMAMUX1_BASE ((uint32_t) (AHB1BUS_BASE + 0x00000800))
#define DMAMUX2_BASE ((uint32_t) (AHB4BUS_BASE + 0x00005800))

#ifdef __cplusplus
extern "C" {
#endif

  namespace DMAMUX {

    enum tagPolarities {
      NO_EVENT = 0b00,
      RISING_EDGE = 0b01,
      FALLING_EDGE = 0b10,
      RISING_FALLING_EDGE = 0b11
    };

    typedef enum tagPolarities tPolarities;

    enum tagDMAMUXs {
      DMAMUX_NONE = 0x00,
      DMAMUX1,
      DMAMUX2
    };

    typedef enum tagDMAMUXs tDMAMUXs;

    enum tagDMAMUXRegistersOffsets {
      DMAMUX_C0CR = 0x000,
      DMAMUX_C1CR = 0x004,
      DMAMUX_C2CR = 0x008,
      DMAMUX_C3CR = 0x00c,
      DMAMUX_C4CR = 0x010,
      DMAMUX_C5CR = 0x014,
      DMAMUX_C6CR = 0x018,
      DMAMUX_C7CR = 0x01c,
      DMAMUX_C8CR = 0x020,
      DMAMUX_C9CR = 0x024,
      DMAMUX_C10CR = 0x028,
      DMAMUX_C11CR = 0x02c,
      DMAMUX_C12CR = 0x030,
      DMAMUX_C13CR = 0x034,
      DMAMUX_C14CR = 0x038,
      DMAMUX_C15CR = 0x03c,
      DMAMUX_CSR = 0x080,
      DMAMUX_CFR = 0x084,
      DMAMUX_RG0CR = 0x100,
      DMAMUX_RG1CR = 0x104,
      DMAMUX_RG2CR = 0x108,
      DMAMUX_RG3CR = 0x10c,
      DMAMUX_RGSR = 0x140,
      DMAMUX_RGCFR = 0x144
    };

    typedef enum tagDMAMUXRegistersOffsets tDMAMUXRegistersOffsets;

    struct tagRequestChannel {
      size_t m_nRequestChannelNumber;
      uint8_t m_nDMARequest;
      tFunctionalState m_sSynchronizationOverrunInterruptState;
      tFunctionalState m_sEventGenerationState;
      tFunctionalState m_sSynchronizationState;
      tPolarities m_sSynchronizationPolarity;
      uint8_t m_nNumberOfRequests;
      uint8_t m_nSynchronizationInputsToResources;
    };

    typedef struct tagRequestChannel tRequestChannel;

    struct tagRequestGenerator {
      uint8_t m_nRequestGeneratorNumber;
      uint8_t m_nSignalIdentification;
      tFunctionalState m_sTriggerOverrunInterruptState;
      tFunctionalState m_sRequestGeneratorChannelState;
      tPolarities m_sRequestGeneratorTriggerPolarity;
      uint8_t m_nNumberOfGeneratedRequests;
    };

    typedef struct tagRequestGenerator tRequestGenerator;

    // DMAMUX registers.
    // CCR register.
    union tagDMAMUX1_CCR {
      __IO uint32_t CCR;
      __IO struct {
	uint32_t DMAREQ_ID : 7;
	uint32_t : 1;
	uint32_t SOIE : 1;
	uint32_t EGE : 1;
	uint32_t : 6;
	uint32_t SE : 1;
	uint32_t SPOL : 2;
	uint32_t NBREQ : 5;
	uint32_t SYNC_ID : 3;
	uint32_t : 5;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagDMAMUX1_CCR tDMAMUX1_CCR;

    union tagDMAMUX2_CCR {
      __IO uint32_t CCR;
      __IO struct {
	uint32_t DMAREQ_ID : 5;
	uint32_t : 3;
	uint32_t SOIE : 1;
	uint32_t EGE : 1;
	uint32_t : 6;
	uint32_t SE : 1;
	uint32_t SPOL : 2;
	uint32_t NBREQ : 5;
	uint32_t SYNC_ID : 5;
	uint32_t : 3;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagDMAMUX2_CCR tDMAMUX2_CCR;

    union tagDMAMUX1_CSR {
      __IO uint32_t CSR;
      __IO struct {
	uint32_t SOF : 16;
	uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagDMAMUX1_CSR tDMAMUX1_CSR;

    union tagDMAMUX2_CSR {
      __IO uint32_t CSR;
      __IO struct {
	uint32_t SOF : 8;
	uint32_t : 24;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagDMAMUX2_CSR tDMAMUX2_CSR;

    union tagDMAMUX1_CFR {
      __IO uint32_t CFR;
      __IO struct {
	uint32_t CSOF : 16;
	uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagDMAMUX1_CFR tDMAMUX1_CFR;

    union tagDMAMUX2_CFR {
      __IO uint32_t CFR;
      __IO struct {
	uint32_t CSOF : 8;
	uint32_t : 24;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagDMAMUX2_CFR tDMAMUX2_CFR;

    union tagDMAMUX1_RGCR {
      __IO uint32_t RGCR;
      __IO struct {
	uint32_t SIG_ID : 3;
	uint32_t : 5;
	uint32_t OIE : 1;
	uint32_t : 7;
	uint32_t GE : 1;
	uint32_t GPOL : 2;
	uint32_t GNBREQ : 5;
	uint32_t : 8;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagDMAMUX1_RGCR tDMAMUX1_RGCR;

    union tagDMAMUX2_RGCR {
      __IO uint32_t RGCR;
      __IO struct {
	uint32_t SIG_ID : 5;
	uint32_t : 3;
	uint32_t OIE : 1;
	uint32_t : 7;
	uint32_t GE : 1;
	uint32_t GPOL : 2;
	uint32_t GNBREQ : 5;
	uint32_t : 8;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagDMAMUX2_RGCR tDMAMUX2_RGCR;

    union tagDMAMUX_RGSR {
      __IO uint32_t RGSR;
      __IO struct {
	uint32_t OF : 8;
	uint32_t : 24;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagDMAMUX_RGSR tDMAMUX_RGSR;

    union tagDMAMUX_RGCFR {
      __IO uint32_t RGCFR;
      __IO struct {
	uint32_t COF : 8;
	uint32_t : 24;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagDMAMUX_RGCFR tDMAMUX_RGCFR;

  }

  namespace DMAMUX {

    // DMAMUX device class.
    class DMAMUX : public DEVICE::device
    {
    public:
      DMAMUX(const uint32_t &nBase = 0);
      DMAMUX(const DMAMUX &);
      ~DMAMUX();

    public:
      DMAMUX &operator=(const DMAMUX &);

    public:
      __IO tDMAMUX_RGSR *getRGSR(void);
      __IO tDMAMUX_RGCFR *getRGCFR(void);

    private:
      tDMAMUX_RGSR *m_pRGSR;
      tDMAMUX_RGCFR *m_pRGCFR;
    };

    // DMAMUX_D2 derived class.
    class DMAMUX_D2 : public DMAMUX
    {
    public:
      DMAMUX_D2();
      DMAMUX_D2(const DMAMUX_D2 &);
      ~DMAMUX_D2();

    public:
      DMAMUX_D2 &operator=(const DMAMUX_D2 &);

    public:
      __IO tDMAMUX1_CCR *getCCR(const size_t &);
      __IO tDMAMUX1_CSR *getCSR(void);
      __IO tDMAMUX1_CFR *getCFR(void);
      __IO tDMAMUX1_RGCR *getRGCR(const size_t &);
      bool init(std::list<tRequestChannel>,		\
		std::list<tRequestGenerator>);

    private:
      tDMAMUX1_CCR *m_pCCR[ 16 ];
      tDMAMUX1_CSR *m_pCSR;
      tDMAMUX1_CFR *m_pCFR;
      tDMAMUX1_RGCR *m_pRGCR[ 8 ];

    };

    // DMAMUX_D3 derived class.
    class DMAMUX_D3 : public DMAMUX
    {
    public:
      DMAMUX_D3();
      DMAMUX_D3(const DMAMUX_D3 &);
      ~DMAMUX_D3();

    public:
      DMAMUX_D3 &operator=(const DMAMUX_D3 &);

    public:
      __IO tDMAMUX2_CCR *getCCR(const size_t &);
      __IO tDMAMUX2_CSR *getCSR(void);
      __IO tDMAMUX2_CFR *getCFR(void);
      __IO tDMAMUX2_RGCR *getRGCR(const size_t &);
      bool init(std::list<tRequestChannel>,			\
		std::list<tRequestGenerator>);
      bool deInit(// To do
		  );

    private:
      tDMAMUX2_CCR *m_pCCR[ 8 ];
      tDMAMUX2_CSR *m_pCSR;
      tDMAMUX2_CFR *m_pCFR;
      tDMAMUX2_RGCR *m_pRGCR[ 4 ];
    };

  }

#ifdef __cplusplus
}
#endif

#endif // STM32H7XX_DMAMUX_HPP

// end of stm32h7xx_dmamux.hpp file.
