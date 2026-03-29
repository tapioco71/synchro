//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_octospi.hpp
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

#ifndef __STM32H7XX_OCTOSPI_HPP
#define __STM32H7XX_OCTOSPI_HPP

#include <cstdint>
#include <cinttypes>
#include <ctime>
#include <list>
#include <array>
#include <iterator>

#include "utilities.hpp"
#include "queue.hpp"
#include "error.hpp"
#include "stm32h7xx.hpp"
#include "core_cm7.hpp"
#include "stm32h7xx_it.hpp"


#define OCTOSPI1_BASE ((uint32_t) (AHB3BUS_BASE + 0x00005000))
#define OCTOSPI2_BASE ((uint32_t) (AHB3BUS_BASE + 0x0000a000))

#ifdef __cplusplus
extern "C" {
#endif

  namespace OCTOSPI {

    enum tagFunctionalModes {
      OCTOSPI_INDIRECT_WRITE_MODE = 0,
      OCTOSPI_INDIRECT_READ_MODE,
      OCTOSPI_AUTOMATIC_STATUS_POLLING_MODE,
      OCTOSPI_MEMORY_MAPPED_MODE
    };

    typedef enum tagFunctionalModes tFunctionalModes;

    enum tagMemoryTypes {
      OCTOSPI_MICRON_MEMORY_MODE = 0,
      OCTOSPI_MACRONIX_MEMORY_MODE,
      OCTOSPI_HYPERBUS_MEMORY_MODE,
      OCTOSPI_HYPERBUS_REGISTER_MODE,
    };

    typedef enum tagMemoryTypes tMemoryTypes;

    enum tagClockModes {
      OCTOSPI_CLOCK_MODE_0 = 0,
      OCTOSPI_CLOCK_MODE_3,
    };

    typedef enum tagClockModes tClockModes;

    enum tagWrapSizes {
      OCTOSPI_WRAPPED_READS_NOT_SUPPORTED = 0,
      OCTOSPI_WRAP_SIZE_16_BYTES = 2,
      OCTOSPI_WRAP_SIZE_32_BYTES,
      OCTOSPI_WRAP_SIZE_64_BYTES,
      OCTOSPI_WRAP_SIZE_128_BYTES,
    };

    typedef enum tagWrapSizes tWrapSizes;

    enum tagDataModes {
      OCTOSPI_NO_DATA = 0,
      OCTOSPI_SINGLE_LINE,
      OCTOSPI_TWO_LINES,
      OCTOSPI_FOUR_LINES,
      OCTOSPI_EIGHT_LINES,
    };

    typedef enum tagDataModes tDataModes;

    enum tagAlternateBytesSizes {
      OCTOSPI_8_BIT_ALTERNATE_BYTES = 0,
      OCTOSPI_16_BIT_ALTERNATE_BYTES,
      OCTOSPI_24_BIT_ALTERNATE_BYTES,
      OCTOSPI_32_BIT_ALTERNATE_BYTES,
    };

    typedef enum tagAlternateBytesSizes tAlternateBytesSizes;

    enum tagAlternateBytesModes {
      OCTOSPI_NO_ALTERNATE_BYTES = 0,
      OCTOSPI_ALTERNATE_BYTES_ON_SINGLE_LINE,
      OCTOSPI_ALTERNATE_BYTES_ON_TWO_LINES,
      OCTOSPI_ALTERNATE_BYTES_ON_FOUR_LINES,
      OCTOSPI_ALTERNATE_BYTES_ON_EIGHT_LINES,
    };

    typedef enum tagAlternateBytesModes tAlternateBytesModes;

    enum tagAddressSizes {
      OCTOSPI_8_BIT_ADDRESS = 0,
      OCTOSPI_16_BIT_ADDRESS,
      OCTOSPI_24_BIT_ADDRESS,
      OCTOSPI_32_BIT_ADDRESS,
    };

    typedef enum tagAddressSizes tAddressSizes;

    enum tagAddressModes {
      OCTOSPI_NO_ADDRESS = 0,
      OCTOSPI_ADDRESS_ON_A_SINGLE_LINE,
      OCTOSPI_ADDRESS_ON_TWO_LINES,
      OCTOSPI_ADDRESS_ON_FOUR_LINES,
      OCTOSPI_ADDRESS_ON_EIGHT_LINES,
    };

    typedef enum tagAddressModes tAddressModes;

    enum tagInstructionSizes {
      OCTOSPI_8_BIT_INSTRUCTION = 0,
      OCTOSPI_16_BIT_INSTRUCTION,
      OCTOSPI_24_BIT_INSTRUCTION,
      OCTOSPI_32_BIT_INSTRUCTION,
    };

    typedef enum tagInstructionSizes tInstructionSizes;

    enum tagInstructionModes {
      OCTOSPI_NO_INSTRUCTION = 0,
      OCTOSPI_INSTRUCTION_ON_A_SINGLE_LINE,
      OCTOSPI_INSTRUCTION_ON_TWO_LINES,
      OCTOSPI_INSTRUCTION_ON_FOUR_LINES,
      OCTOSPI_INSTRUCTION_ON_EIGHT_LINES,
    };

    typedef enum tagInstructionModes tInstructionModes;

    enum tagSampleShifts {
      OCTOSPI_NO_SHIFT = 0,
      OCTOSPI_HALF_CYCLE_SHIFT,
    };

    typedef enum tagSampleShifts tSampleShifts;

    enum tagDelayHoldQuarterCycles {
      OCTOSPI_NO_DELAY_HOLD = 0,
      OCTOSPI_ONE_FOURTH_CYCLE_HOLD,
    };

    typedef enum tagDelayHoldQuarterCycles tDelayHoldQuarterCycles;

    enum tagRegistersOffsets {
      OCTOSPI_CR = 0x0000,
      OCTOSPI_DCR1 = 0x0008,
      OCTOSPI_DCR2 = 0x000c,
      OCTOSPI_DCR3 = 0x0010,
      OCTOSPI_DCR4 = 0x0014,
      OCTOSPI_SR = 0x0020,
      OCTOSPI_FCR = 0x0024,
      OCTOSPI_DLR = 0x0040,
      OCTOSPI_AR = 0x0048,
      OCTOSPI_DR = 0x0050,
      OCTOSPI_PSMKR = 0x0080,
      OCTOSPI_PSMAR = 0x0088,
      OCTOSPI_PIR = 0x0090,
      OCTOSPI_CCR = 0x0100,
      OCTOSPI_TCR = 0x0108,
      OCTOSPI_IR = 0x0110,
      OCTOSPI_ABR = 0x0120,
      OCTOSPI_LPTR = 0x0130,
      OCTOSPI_WPCCR = 0x0140,
      OCTOSPI_WPTCR = 0x0148,
      OCTOSPI_WPIR = 0x0150,
      OCTOSPI_WPABR = 0x0160,
      OCTOSPI_WCCR = 0x0180,
      OCTOSPI_WTCR = 0x0188,
      OCTOSPI_WIR = 0x0190,
      OCTOSPI_WABR = 0x01a0,
      OCTOSPI_HLCR = 0x0200
    };

    typedef enum tagRegistersOffsets tRegisterOffsets;

    // OCTOSPI device registers.
    // OCTOSPI CR register.
    union tagOCTOSPI_CR {
      __IO uint32_t CR;
      __IO struct {
	uint32_t EN : 1;
	uint32_t ABORT : 1;
	uint32_t DMAEN : 1;
	uint32_t TCEN : 1;
        uint32_t : 2;
	uint32_t DMM : 1;
	uint32_t FSEL : 1;
	uint32_t FTHRES : 5;
        uint32_t : 3;
	uint32_t TEIE : 1;
	uint32_t TCIE : 1;
	uint32_t FTIE : 1;
	uint32_t SMIE : 1;
	uint32_t TOIE : 1;
        uint32_t : 1;
	uint32_t APMS : 1;
	uint32_t PMM : 1;
        uint32_t : 4;
	uint32_t FMODE : 2;
        uint32_t : 2;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_CR tOCTOSPI_CR;

    // OCTOSPI DCR1 register.
    union tagOCTOSPI_DCR1 {
      __IO uint32_t DCR1;
      __IO struct {
	uint32_t CKMODE : 1;
	uint32_t FRCK : 1;
        uint32_t : 1;
	uint32_t DLYBYP : 1;
	uint32_t : 4;
	uint32_t CSHT : 6;
        uint32_t : 2;
	uint32_t DEVSIZE : 5;
        uint32_t : 3;
	uint32_t MTYP : 3;
        uint32_t : 5;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_DCR1 tOCTOSPI_DCR1;

    // OCTOSPI DCR2 register.
    union tagOCTOSPI_DCR2 {
      __IO uint32_t DCR2;
      __IO struct {
	uint32_t PRESCALER : 8;
	uint32_t : 8;
	uint32_t WRAPSIZE : 3;
	uint32_t : 13;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_DCR2 tOCTOSPI_DCR2;

    // OCTOSPI DCR3 register.
    union tagOCTOSPI_DCR3 {
      __IO uint32_t DCR3;
      __IO struct {
	uint32_t MAXTRAN : 8;
	uint32_t : 8;
	uint32_t CSBOUND : 5;
	uint32_t : 11;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_DCR3 tOCTOSPI_DCR3;

    // OCTOSPI DCR4 register.
    union tagOCTOSPI_DCR4 {
      __IO uint32_t DCR4;
      __IO uint32_t REFRESH : 32;
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_DCR4 tOCTOSPI_DCR4;

    // OCTOSPI SR register.
    union tagOCTOSPI_SR {
      __IO uint32_t SR;
      __IO struct {
	uint32_t TEF : 1;
	uint32_t TCF : 1;
	uint32_t FTF : 1;
	uint32_t SMF : 1;
	uint32_t TOF : 1;
	uint32_t BUSY : 1;
        uint32_t : 2;
	uint32_t FLEVEL : 6;
        uint32_t : 18;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_SR tOCTOSPI_SR;

    // OCTOSPI FCR register.
    union tagOCTOSPI_FCR {
      __IO uint32_t FCR;
      __IO struct {
	uint32_t CTEF : 1;
	uint32_t CTCF : 1;
	uint32_t : 1;
	uint32_t CSMF : 1;
	uint32_t CTOF : 1;
        uint32_t : 27;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_FCR tOCTOSPI_FCR;

    // OCTOSPI DLR register.
    union tagOCTOSPI_DLR {
      __IO uint32_t DLR;
      __IO uint32_t DL;
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_DLR tOCTOSPI_DLR;

    // OCTOSPI AR register.
    union tagOCTOSPI_ASR {
      __IO uint32_t AR;
      __IO uint32_t ADDRESS;
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_AR tOCTOSPI_AR;

    // OCTOSPI DR registers.
    union tagOCTOSPI_DR {
      __IO uint32_t DR;
      __IO uint32_t DATA;
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_DR tOCTOSPI_DR;

    // OCTOSPI PSMKR register.
    union tagOCTOSPI_PSMKR {
      __IO uint32_t PSMKR;
      __IO uint32_t MASK;
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_PSMKR tOCTOSPI_PSMKR;

    // OCTOSPI PSMAR register.
    union tagOCTOSPI_PSMAR {
      __IO uint32_t PSMAR;
      __IO uint32_t MATCH;
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_PSMAR tOCTOSPI_PSMAR;

    // OCTOSPI PIR register.
    union tagOCTOSPI_PIR {
      __IO uint32_t PIR;
      __IO struct {
	uint32_t INTERVAL : 16;
	uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_PIR tOCTOSPI_PIR;

    // OCTOSPI CCR registers.
    union tagOCTOSPI_CCR {
      __IO uint32_t CCR;
      __IO struct {
	uint32_t IMODE : 3;
	uint32_t IDTR : 1;
	uint32_t ISIZE : 2;
	uint32_t : 2;
	uint32_t ADMODE : 3;
	uint32_t ADDTR : 1;
	uint32_t ADSIZE : 2;
        uint32_t : 2;
	uint32_t ABMODE : 3;
	uint32_t ABDTR : 1;
	uint32_t ABSIZE : 2;
        uint32_t : 2;
	uint32_t DMODE : 3;
	uint32_t DDTR : 1;
        uint32_t : 1;
	uint32_t DQSE : 1;
        uint32_t : 1;
	uint32_t SIOO : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_CCR tOCTOSPI_CCR;

    // OCTOSPI TCR register.
    union tagOCTOSPI_TCR {
      __IO uint32_t TCR;
      __IO struct {
	uint32_t DCYC : 5;
	uint32_t : 23;
	uint32_t DHQC : 1;
	uint32_t : 1;
	uint32_t SSHIFT : 1;
        uint32_t : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_TCR tOCTOSPI_TCR;

    // OCTOSPI IR register.
    union tagOCTOSPI_IR {
      __IO uint32_t IR;
      __IO uint32_t INSTRUCTION;
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_IR tOCTOSPI_IR;

    // OCTOSPI ABR register.
    union tagOCTOSPI_ABR {
      __IO uint32_t ABR;
      __IO uint32_t ALTERNATE;
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_ABR tOCTOSPI_ABR;

    // OCTOSPI LPTR  register.
    union tagOCTOSPI_LPTR {
      __IO uint32_t LPTR;
      __IO struct {
	uint32_t TIMEOUT : 16;
	uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_LPTR tOCTOSPI_LPTR;

    // OCTOSPI WPCCR register.
    union tagOCTOSPI_WPCCR {
      __IO uint32_t WPCCR;
      __IO struct {
	uint32_t IMODE : 3;
	uint32_t IDTR : 1;
	uint32_t ISIZE : 2;
        uint32_t : 2;
	uint32_t ADMODE : 3;
	uint32_t ADDTR : 1;
	uint32_t ADSIZE : 2;
        uint32_t : 2;
	uint32_t ABMODE : 3;
	uint32_t ABDTR : 1;
	uint32_t ABSIZE : 2;
        uint32_t : 2;
	uint32_t DMODE : 3;
	uint32_t DDTR : 1;
        uint32_t : 1;
	uint32_t DQSE : 1;
        uint32_t : 2;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_WPCCR tOCTOSPI_WPCCR;

    // OCTOSPI WPTCR register.
    union tagOCTOSPI_WPTCR {
      __IO uint32_t WPTCR;
      __IO struct {
	uint32_t DCYC : 5;
	uint32_t : 23;
	uint32_t DHQC : 1;
	uint32_t : 1;
	uint32_t SSHIFT : 1;
        uint32_t : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_WPTCR tOCTOSPI_WPTCR;

    // OCTOSPI WPIR register.
    union tagOCTOSPI_WPIR {
      __IO uint32_t WPIR;
      __IO uint32_t INSTRUCTION;
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_WPIR tOCTOSPI_WPIR;

    // OCTOSPI WPABR register.
    union tagOCTOSPI_WPABR {
      __IO uint32_t WPABR;
      __IO uint32_t ALTERNATE;
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_WPABR tOCTOSPI_WPABR;

    // OCTOSPI WCCR register.
    union tagOCTOSPI_WCCR {
      __IO uint32_t WCCR;
      struct {
	uint32_t IMODE : 3;
	uint32_t IDTR : 1;
	uint32_t ISIZE : 2;
	uint32_t : 2;
	uint32_t ADMODE : 3;
	uint32_t ADDTR : 1;
	uint32_t ADSIZE : 2;
        uint32_t : 2;
	uint32_t ABMODE : 3;
	uint32_t ABDTR : 1;
	uint32_t ABSIZE : 2;
        uint32_t : 2;
	uint32_t DMODE : 3;
	uint32_t DDTR : 1;
        uint32_t : 1;
	uint32_t DQSE : 1;
        uint32_t : 2;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_WCCR tOCTOSPI_WCCR;

    // OCTOSPI WTCR register.
    union tagOCTOSPI_WTCR {
      __IO uint32_t WTCR;
      __IO struct {
	uint32_t DCYC : 5;
	uint32_t : 27;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_WTCR tOCTOSPI_WTCR;

    // OCTOSPI WIR register.
    union tagOCTOSPI_WIR {
      __IO uint32_t WIR;
      __IO uint32_t INSTRUCTION;
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_WIR tOCTOSPI_WIR;

    // OCTOSPI WABR register.
    union tagOCTOSPI_WABR {
      __IO uint32_t WABR;
      __IO uint32_t ALTERNATE;
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_WABR tOCTOSPI_WABR;

    // OCTOSPI HLCR register.
    union tagOCTOSPI_HLCR {
      __IO uint32_t HLCR;
      __IO struct {
	uint32_t LM : 1;
	uint32_t WZL : 1;
        uint32_t : 6;
	uint32_t TACC : 8;
	uint32_t TRWR : 8;
        uint32_t : 8;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOCTOSPI_HLCR tOCTOSPI_HLCR;

    // OCTOSPI device class.
    class OCTOSPI : public DEVICE::device
    {
    public:
      OCTOSPI(const size_t & = 0, const uint32_t & = 0);
      OCTOSPI(const OCTOSPI &);
      ~OCTOSPI();

    public:
      OCTOSPI &operator=(const OCTOSPI &);

    public:
      tOCTOSPI_CR *getCR(void);
      tOCTOSPI_DCR1 *getDCR1(void);
      tOCTOSPI_DCR2 *getDCR2(void);
      tOCTOSPI_DCR3 *getDCR3(void);
      tOCTOSPI_DCR4 *getDCR4(void);
      tOCTOSPI_SR *getSR(void);
      tOCTOSPI_FCR *getFCR(void);
      tOCTOSPI_DLR *getDLR(void);
      tOCTOSPI_AR *getAR(void);
      tOCTOSPI_DR *getDR(void);
      tOCTOSPI_PSMKR *getPSMKR(void);
      tOCTOSPI_PSMAR *getPSMAR(void);
      tOCTOSPI_PIR *getPIR(void);
      tOCTOSPI_CCR *getCCR(void);
      tOCTOSPI_TCR *getTCR(void);
      tOCTOSPI_IR *getIR(void);
      tOCTOSPI_ABR *getABR(void);
      tOCTOSPI_LPTR *getLPTR(void);
      tOCTOSPI_WPCCR *getWPCR(void);
      tOCTOSPI_WPTCR *getLxWPTCR(const size_t &);
      tOCTOSPI_WPIR *getWPIR(void);
      tOCTOSPI_WPABR *getWPABR(void);
      tOCTOSPI_WCCR *getWCCR(void);
      tOCTOSPI_WTCR *getWTCR(void);
      tOCTOSPI_HLCR *getHLCR(void);

    public:
      bool init(const uint8_t &,			\
		const tFunctionalState &,		\
		const tMemoryTypes &,			\
		const uint8_t &,			\
		const uint8_t &,			\
		const tFunctionalState &,		\
		const tClockModes &,			\
		const tWrapSizes &,			\
		const uint8_t &,			\
		const tSampleShifts &,			\
		const tFunctionalState &,		\
		const tDelayHoldQuarterCycles &,	\
		const uint8_t &);
      bool deinit(void);
      bool enableInterrupt(const uint8_t & = 0U);

    private:
      tOCTOSPI_CR *m_pCR;
      tOCTOSPI_DCR1 *m_pDCR1;
      tOCTOSPI_DCR2 *m_pDCR2;
      tOCTOSPI_DCR3 *m_pDCR3;
      tOCTOSPI_DCR4 *m_pDCR4;
      tOCTOSPI_SR *m_pSR;
      tOCTOSPI_FCR *m_pFCR;
      tOCTOSPI_DLR *m_pDLR;
      tOCTOSPI_AR *m_pAR;
      tOCTOSPI_DR *m_pDR;
      tOCTOSPI_PSMKR *m_pPSMKR;
      tOCTOSPI_PSMAR *m_pPSMAR;
      tOCTOSPI_PIR *m_pPIR;
      tOCTOSPI_CCR *m_pCCR;
      tOCTOSPI_TCR *m_pTCR;
      tOCTOSPI_IR *m_pIR;
      tOCTOSPI_ABR *m_pABR;
      tOCTOSPI_LPTR *m_pLPTR;
      tOCTOSPI_WPCCR *m_pWPCCR;
      tOCTOSPI_WPTCR *m_pWPTCR;
      tOCTOSPI_WPIR *m_pWPIR;
      tOCTOSPI_WPABR *m_pWPABR;
      tOCTOSPI_WCCR *m_pWCCR;
      tOCTOSPI_WTCR *m_pWTCR;
      tOCTOSPI_WIR *m_pWIR;
      tOCTOSPI_WABR *m_pWABR;
      tOCTOSPI_HLCR *m_pHLCR;
    };

  }

#ifdef __cplusplus
}
#endif

#endif // __STM32H7XX_OCTOSPI_HPP

// end of stm32h7xx_octospi.hpp file.
