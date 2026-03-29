//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_dac.hpp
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

#ifndef __STM32H7XX_DAC_HPP
#define __STM32H7XX_DAC_HPP

#include <cstdint>
#include <cinttypes>
#include <ctime>
#include <algorithm>
#include <array>
#include <iterator>

#include "utilities.hpp"
#include "queue.hpp"
#include "error.hpp"
#include "stm32h7xx.hpp"
#include "core_cm7.hpp"
#include "stm32h7xx_it.hpp"

#define DAC_BASE ((uint32_t) (APB1BUS_BASE + 0x00007400))

#ifdef __cplusplus
extern "C" {
#endif

namespace DAC {

    enum tagDACs {
    DAC_NONE = 0x00,
    DAC1 = 0x01,
    DAC2 = 0x02,
  };

  typedef enum tagDACs tDACs;

  enum tagWaveforms {
    DAC_NO_WAVEFORM_GENERATION = 0x00,
    DAC_NOISE_WAVEFORM_GENERATION,
    DAC_TRIANGLE_WAVEFORM_GENERATION
  };

  typedef enum tagWaveforms tWaveforms;

  enum tagLFSRTriangleAmplitudes {
    DAC_LFSR_TRIANGLE_AMPLITUDE_1 = 0b0000,
    DAC_LFSR_TRIANGLE_AMPLITUDE_3 = 0b0001,
    DAC_LFSR_TRIANGLE_AMPLITUDE_7 = 0b0010,
    DAC_LFSR_TRIANGLE_AMPLITUDE_15 = 0b0011,
    DAC_LFSR_TRIANGLE_AMPLITUDE_31 = 0b0100,
    DAC_LFSR_TRIANGLE_AMPLITUDE_63 = 0b0101,
    DAC_LFSR_TRIANGLE_AMPLITUDE_127 = 0b0110,
    DAC_LFSR_TRIANGLE_AMPLITUDE_255 = 0b0111,
    DAC_LFSR_TRIANGLE_AMPLITUDE_511 = 0b1000,
    DAC_LFSR_TRIANGLE_AMPLITUDE_1023 = 0b1001,
    DAC_LFSR_TRIANGLE_AMPLITUDE_2047 = 0b1010,
    DAC_LFSR_TRIANGLE_AMPLITUDE_4095 = 0b1011
  };

  typedef enum tagLFSRTriangleAmplitudes tLFSRTriangleAmplitudes;

  enum tagTriggerSelections {
    TSEL_SWTRIG = 0b0000,
    TSEL_DAC_TRG1 = 0b0001,
    TSEL_DAC_TRG2 = 0b0010,
    TSEL_DAC_TRG3 = 0b0011,
    TSEL_DAC_TRG4 = 0b0100,
    TSEL_DAC_TRG5 = 0b0101,
    TSEL_DAC_TRG6 = 0b0110,
    TSEL_DAC_TRG7 = 0b0111,
    TSEL_DAC_TRG8 = 0b1000,
    TSEL_DAC_TRG9 = 0b1001,
    TSEL_DAC_TRG10 = 0b1010,
    TSEL_DAC_TRG11 = 0b1011,
    TSEL_DAC_TRG12 = 0b1100,
    TSEL_DAC_TRG13 = 0b1101,
    TSEL_DAC_TRG14 = 0b1110,
    TSEL_DAC_TRG15 = 0b1111
  };

  typedef enum tagTriggerSelections tTriggerSelections;

  enum tagChannelModes {
    MODE_NORMAL_EXT_BUFFER_ENABLED = 0b000,
    MODE_NORMAL_INT_EXT_BUFFER_ENABLED = 0b001,
    MODE_NORMAL_EXT_BUFFER_DISABLED = 0b010,
    MODE_NORMAL_INT_EXT_BUFFER_DISABLED = 0b011,
    MODE_SH_EXT_BUFFER_ENABLED = 0b100,
    MODE_SH_INT_EXT_BUFFER_ENABLED = 0b101,
    MODE_SH_EXT_BUFFER_DISABLED = 0b110,
    MODE_SH_INT_EXT_BUFFER_DISABLED = 0b111
  };

  typedef enum tagChannelModes tChannelModes;

  //
  // DAC Peripheral.
  //

  enum tagDACRegistersOffsets {
    DAC_CR = 0x00,
    DAC_SWTRGR = 0x04,
    DAC_DHR12R1 = 0x08,
    DAC_DHR12L1 = 0x0c,
    DAC_DHR8R1 = 0x10,
    DAC_DHR12R2 = 0x14,
    DAC_DHR12L2 = 0x18,
    DAC_DHR8R2 = 0x1c,
    DAC_DHR12RD = 0x20,
    DAC_DHR12LD = 0x24,
    DAC_DHR8RD = 0x28,
    DAC_DOR1 = 0x2c,
    DAC_DOR2 = 0x30,
    DAC_SR = 0x34,
    DAC_CCR = 0x38,
    DAC_MCR = 0x3c,
    DAC_SHSR1 = 0x40,
    DAC_SHSR2 = 0x44,
    DAC_SHHR = 0x48,
    DAC_SHRR = 0x4c
  };

  // CR register.
  union tagDAC_CR {
    __IO uint32_t CR;
    __IO struct {
      uint32_t EN1 : 1;
      uint32_t TEN1 : 1;
      uint32_t TSEL1 : 4;
      uint32_t WAVE1 : 2;
      uint32_t MAMP1 : 4;
      uint32_t DMAEN1 : 1;
      uint32_t DMAUDRIE1 : 1;
      uint32_t CEN1 : 1;
      uint32_t : 1;
      uint32_t EN2 : 1;
      uint32_t TEN2 : 1;
      uint32_t TSEL2 : 4;
      uint32_t WAVE2 : 2;
      uint32_t MAMP2 : 4;
      uint32_t DMAEN2 : 1;
      uint32_t DMAUDRIE2 : 1;
      uint32_t CEN2 : 1;
      uint32_t : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagDAC_CR tDAC_CR;

  union tagDAC_SWTRGR {
    __IO uint32_t SWTRGR;
    __IO struct {
      uint32_t SWTRIG1 : 1;
      uint32_t SWTRIG2 : 1;
      uint32_t : 30;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagDAC_SWTRGR tDAC_SWTRGR;

  union tagDAC_DHR12R1 {
    __IO uint32_t DHR12R1;
    __IO struct {
      uint32_t DACC1DHR : 12;
      uint32_t : 20;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagDAC_DHR12R1 tDAC_DHR12R1;

  union tagDAC_DHR12L1 {
    __IO uint32_t DHR12L1;
    __IO struct {
      uint32_t : 4;
      uint32_t DACC1DHR : 12;
      uint32_t : 16;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagDAC_DHR12L1 tDAC_DHR12L1;

    union tagDAC_DHR8R1 {
    __IO uint32_t DHR8R1;
    __IO struct {
      uint32_t DACC1DHR : 8;
      uint32_t : 24;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagDAC_DHR8R1 tDAC_DHR8R1;

  union tagDAC_DHR12R2 {
    __IO uint32_t DHR12R2;
    __IO struct {
      uint32_t : 4;
      uint32_t DACC2DHR : 12;
      uint32_t : 16;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagDAC_DHR12R2 tDAC_DHR12R2;

  union tagDAC_DHR12L2 {
    __IO uint32_t DHR12L2;
    __IO struct {
      uint32_t : 4;
      uint32_t DACC2DHR : 12;
      uint32_t : 16;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagDAC_DHR12L2 tDAC_DHR12L2;

  union tagDAC_DHR8R2 {
    __IO uint32_t DHR8R2;
    __IO struct {
      uint32_t DACC2DHR : 8;
      uint32_t : 24;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagDAC_DHR8R2 tDAC_DHR8R2;

  union tagDAC_DHR12RD {
    __IO uint32_t DHR12RD;
    __IO struct {
      uint32_t DACC1DHR : 12;
      uint32_t : 4;
      uint32_t DACC2DHR : 12;
      uint32_t : 4;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagDAC_DHR12RD tDAC_DHR12RD;

  union tagDAC_DHR12LD {
    __IO uint32_t DHR12LD;
    __IO struct {
      uint32_t : 4;
      uint32_t DACC1DHR : 12;
      uint32_t : 4;
      uint32_t DACC2DHR : 12;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagDAC_DHR12LD tDAC_DHR12LD;

  union tagDAC_DHR8RD {
    __IO uint32_t DHR8RD;
    __IO struct {
      uint32_t DACC1DHR : 8;
      uint32_t DACC2DHR : 8;
      uint32_t : 16;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagDAC_DHR8RD tDAC_DHR8RD;

  union tagDAC_DOR {
    __IO uint32_t DOR;
    __IO struct {
      uint32_t DACCDOR : 12;
      uint32_t : 20;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagDAC_DOR tDAC_DOR;

  union tagDAC_SR {
    __IO uint32_t SR;
    __IO struct {
      uint32_t : 13;
      uint32_t DMAUDR1 : 1;
      uint32_t CAL_FLAG1 : 1;
      uint32_t BWST1 : 1;
      uint32_t : 13;
      uint32_t DMAUDR2 : 1;
      uint32_t CAL_FLAG2 : 1;
      uint32_t BWST2 : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagDAC_SR tDAC_SR;

  union tagDAC_CCR {
    __IO uint32_t CCR;
    __IO struct {
      uint32_t OTRIM1 : 5;
      uint32_t : 11;
      uint32_t OTRIM2 : 5;
      uint32_t : 11;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagDAC_CCR tDAC_CCR;

  union tagDAC_MCR {
    __IO uint32_t MCR;
    __IO struct {
      uint32_t MODE1 : 3;
      uint32_t : 13;
      uint32_t MODE2 : 3;
      uint32_t : 13;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagDAC_MCR tDAC_MCR;

  union tagDAC_SHSR {
    __IO uint32_t SHSR;
    __IO struct {
      uint32_t TSAMPLE : 10;
      uint32_t : 22;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagDAC_SHSR tDAC_SHSR;

  union tagDAC_SHHR {
    __IO uint32_t SHHR;
    __IO struct {
      uint32_t THOLD1 : 10;
      uint32_t : 6;
      uint32_t THOLD2 : 10;
      uint32_t : 6;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagDAC_SHHR tDAC_SHHR;

  union tagDAC_SHRR {
    __IO uint32_t SHRR;
    __IO struct {
      uint32_t TREFRESH1 : 8;
      uint32_t : 8;
      uint32_t TREFRESH2 : 8;
      uint32_t : 8;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagDAC_SHRR tDAC_SHRR;

  // DAC device class.

  class DAC : public DEVICE::device
  {
  public:
    DAC(const uint32_t &nBase = 0);
    DAC(const DAC &);
    ~DAC();

  public:
    DAC &operator=(const DAC &);

  public:
    tDAC_CR *getCR(void);
    tDAC_SWTRGR *getSWTRGR(void);
    tDAC_DHR12R1 *getDHR12R1(void);
    tDAC_DHR12L1 *getDHR12L1(void);
    tDAC_DHR8R1 *getDHR8R1(void);
    tDAC_DHR12R2 *getDHR12R2(void);
    tDAC_DHR12L2 *getDHR12L2(void);
    tDAC_DHR8R2 *getDHR8R2(void);
    tDAC_DHR12RD *getDHR12RD(void);
    tDAC_DHR12LD *getDHR12LD(void);
    tDAC_DHR8RD *getDHR8RD(void);
    tDAC_DOR *getDOR(const size_t &);
    std::array< tDAC_DOR *, 2> getDORArray(void);
    tDAC_SR *getSR(void);
    tDAC_CCR *getCCR(void);
    tDAC_MCR *getMCR(void);
    tDAC_SHSR *getSHSR(const size_t &);
    std::array< tDAC_SHSR *, 2> getSHSRArray(void);
    tDAC_SHHR *getSHHR(void);
    tDAC_SHRR *getSHRR(void);
    bool init(const tDACs &,                                            \
              const tFunctionalState &,                                 \
              const tTriggerSelections &,                               \
              const tWaveforms &,                                       \
              const tLFSRTriangleAmplitudes &,                          \
              const tFunctionalState &,                                 \
              const tFunctionalState &,                                 \
              const tFunctionalState &,                                 \
              const tChannelModes &);
    bool deInit(const tDACs &);
    bool setState(const tDACs &, const tFunctionalState &);
    bool writeDataRight(const tDACs &, const uint16_t &);
    bool writeDataLeft(const tDACs &, const uint16_t &);

  private:
    tDAC_CR *m_pCR;
    tDAC_SWTRGR *m_pSWTRGR;
    tDAC_DHR12R1 *m_pDHR12R1;
    tDAC_DHR12L1 *m_pDHR12L1;
    tDAC_DHR8R1 *m_pDHR8R1;
    tDAC_DHR12R2 *m_pDHR12R2;
    tDAC_DHR12L2 *m_pDHR12L2;
    tDAC_DHR8R2 *m_pDHR8R2;
    tDAC_DHR12RD *m_pDHR12RD;
    tDAC_DHR12LD *m_pDHR12LD;
    tDAC_DHR8RD *m_pDHR8RD;
    std::array< tDAC_DOR *, 2 > m_sDOR;
    tDAC_SR *m_pSR;
    tDAC_CCR *m_pCCR;
    tDAC_MCR *m_pMCR;
    std::array< tDAC_SHSR *, 2 > m_sSHSR;
    tDAC_SHHR *m_pSHHR;
    tDAC_SHRR *m_pSHRR;
  };

}

#ifdef __cplusplus
}
#endif

#endif // __STM32H7XX_DAC_HPP

// end of stm32h7xx_dac.hpp file.
