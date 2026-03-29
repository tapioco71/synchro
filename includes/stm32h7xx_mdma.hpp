//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_mdma.hpp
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

#ifndef __STM32H7XX_MDMA_HPP
#define __STM32H7XX_MDMA_HPP

#include <cstdint>
#include <cinttypes>
#include <ctime>

#include "utilities.hpp"
#include "queue.hpp"
#include "error.hpp"
#include "stm32h7xx.hpp"
#include "core_cm7.hpp"
#include "stm32h7xx_it.hpp"

#define IS_MDMA_CHANNEL(n) ((n >= MDMA::MDMA_CHANNEL1) && (n <= MDMA::MDMA_CHANNEL16))

#define MDMA_BASE ((uint32_t) (AHB3BUS_BASE + 0x01000000))

#ifdef __cplusplus
extern "C" {
#endif

namespace MDMA {

  enum tagPriorityLevels {
    PL_LOW_PRIORITY = 0b00,
    PL_MEDIUM_PRIORITY = 0b01,
    PL_HIGH_PRIORITY = 0b10,
    PL_VERY_HIGH_PRIORITY = 0b11
  };

  typedef enum tagPriorityLevels tPriorityLevels;

  enum tagIncrementModes {
    FIXED_ADDRESS_POINTER_MODE = 0b00,
    ADDRESS_POINTER_INCREMENT_MODE = 0b10,
    ADDRESS_POINTER_DECREMENT_MODE = 0b11
  };

  typedef enum tagIncrementModes tIncrementModes;

  enum tagDataSizes {
    BYTE_DATA_SIZE = 0b00,
    HALF_WORD_DATA_SIZE = 0b01,
    WORD_DATA_SIZE = 0b10,
    DOUBLE_WORD_DATA_SIZE = 0b11
  };

  typedef enum tagDataSizes tDataSizes;

  enum tagIncrementOffsetSizes {
    BYTE_INCREMENT_SIZE = 0b00,
    HALF_WORD_INCREMENT_SIZE = 0b01,
    WORD_INCREMENT_SIZE = 0b10,
    DOUBLE_WORD_INCREMENT_SIZE = 0b11
  };

  typedef enum tagIncrementOffsetSizes tIncrementOffsetSizes;

  enum tagBurstConfigurations {
    SINGLE_TRANSFER = 0b000,
    BURST_2_BEATS = 0b001,
    BURST_4_BEATS = 0b010,
    BURST_8_BEATS = 0b011,
    BURST_16_BEATS = 0b100,
    BURST_32_BEATS = 0b101,
    BURST_64_BEATS = 0b110,
    BURST_128_BEATS = 0b111
  };

  typedef enum tagBurstConfigurations tBurstConfigurations;

  enum tagPaddingModes {
    RIGHT_ALIGNED_MODE = 0b00,
    RIGHT_ALIGNED_SIGN_EXTENDED_MODE = 0b01,
    LEFT_ALIGNED_MODE = 0b10,
  };

  typedef enum tagPaddingModes tPaddingModes;

  enum tagTriggerModes {
    BUFFER_TRANSFER_MODE = 0b00,
    BLOCK_TRANSFER_MODE = 0b01,
    REPEATED_BLOCK_TRANSFER_MODE = 0b10,
    WHOLE_DATA_TRANSFER_MODE = 0b11
  };

  typedef enum tagTriggerModes tTriggerModes;

  enum tagBusSelections {
    SYSTEM_AXI_BUS = 0b0,
    AHB_TCM_BUS = 0b1
  };

  typedef enum tagBusSelections tBusSelections;

  enum tagMDMAChannels {
    MDMA_CHANNEL1 = 0x00,
    MDMA_CHANNEL2,
    MDMA_CHANNEL3,
    MDMA_CHANNEL4,
    MDMA_CHANNEL5,
    MDMA_CHANNEL6,
    MDMA_CHANNEL7,
    MDMA_CHANNEL8,
    MDMA_CHANNEL9,
    MDMA_CHANNEL10,
    MDMA_CHANNEL11,
    MDMA_CHANNEL12,
    MDMA_CHANNEL13,
    MDMA_CHANNEL14,
    MDMA_CHANNEL15,
    MDMA_CHANNEL16
  };

  typedef enum tagMDMAChannels tMDMAChannels;

  //
  // MDMA Peripheral.
  //

  enum tagMDMARegistersOffsets {
    MDMA_GISR0 = 0x000,
    MDMA_C0ISR = 0x040,
    MDMA_C1ISR = 0x080,
    MDMA_C2ISR = 0x0c0,
    MDMA_C3ISR = 0x100,
    MDMA_C4ISR = 0x140,
    MDMA_C5ISR = 0x180,
    MDMA_C6ISR = 0x1c0,
    MDMA_C7ISR = 0x200,
    MDMA_C8ISR = 0x240,
    MDMA_C9ISR = 0x280,
    MDMA_C10ISR = 0x2c0,
    MDMA_C11ISR = 0x300,
    MDMA_C12ISR = 0x340,
    MDMA_C13ISR = 0x380,
    MDMA_C14ISR = 0x3c0,
    MDMA_C15ISR = 0x400,
    MDMA_C0IFCR = 0x044,
    MDMA_C1IFCR = 0x084,
    MDMA_C2IFCR = 0x0c4,
    MDMA_C3IFCR = 0x104,
    MDMA_C4IFCR = 0x144,
    MDMA_C5IFCR = 0x184,
    MDMA_C6IFCR = 0x1c4,
    MDMA_C7IFCR = 0x204,
    MDMA_C8IFCR = 0x244,
    MDMA_C9IFCR = 0x284,
    MDMA_C10IFCR = 0x2c4,
    MDMA_C11IFCR = 0x304,
    MDMA_C12IFCR = 0x344,
    MDMA_C13IFCR = 0x384,
    MDMA_C14IFCR = 0x3c4,
    MDMA_C15IFCR = 0x404,
    MDMA_C0ESR = 0x048,
    MDMA_C1ESR = 0x088,
    MDMA_C2ESR = 0x0c8,
    MDMA_C3ESR = 0x108,
    MDMA_C4ESR = 0x148,
    MDMA_C5ESR = 0x188,
    MDMA_C6ESR = 0x1c8,
    MDMA_C7ESR = 0x208,
    MDMA_C8ESR = 0x248,
    MDMA_C9ESR = 0x288,
    MDMA_C10ESR = 0x2c8,
    MDMA_C11ESR = 0x308,
    MDMA_C12ESR = 0x348,
    MDMA_C13ESR = 0x388,
    MDMA_C14ESR = 0x3c8,
    MDMA_C15ESR = 0x408,
    MDMA_C0CR = 0x04c,
    MDMA_C1CR = 0x08c,
    MDMA_C2CR = 0x0cc,
    MDMA_C3CR = 0x10c,
    MDMA_C4CR = 0x14c,
    MDMA_C5CR = 0x18c,
    MDMA_C6CR = 0x1cc,
    MDMA_C7CR = 0x20c,
    MDMA_C8CR = 0x24c,
    MDMA_C9CR = 0x28c,
    MDMA_C10CR = 0x2cc,
    MDMA_C11CR = 0x30c,
    MDMA_C12CR = 0x34c,
    MDMA_C13CR = 0x38c,
    MDMA_C14CR = 0x3cc,
    MDMA_C15CR = 0x40c,
    MDMA_C0TCR = 0x050,
    MDMA_C1TCR = 0x090,
    MDMA_C2TCR = 0x0d0,
    MDMA_C3TCR = 0x110,
    MDMA_C4TCR = 0x150,
    MDMA_C5TCR = 0x190,
    MDMA_C6TCR = 0x1d0,
    MDMA_C7TCR = 0x210,
    MDMA_C8TCR = 0x250,
    MDMA_C9TCR = 0x290,
    MDMA_C10TCR = 0x2d0,
    MDMA_C11TCR = 0x310,
    MDMA_C12TCR = 0x350,
    MDMA_C13TCR = 0x390,
    MDMA_C14TCR = 0x3d0,
    MDMA_C15TCR = 0x410,
    MDMA_C0BNDTR = 0x054,
    MDMA_C1BNDTR = 0x094,
    MDMA_C2BNDTR = 0x0d4,
    MDMA_C3BNDTR = 0x114,
    MDMA_C4BNDTR = 0x154,
    MDMA_C5BNDTR = 0x194,
    MDMA_C6BNDTR = 0x1d4,
    MDMA_C7BNDTR = 0x214,
    MDMA_C8BNDTR = 0x254,
    MDMA_C9BNDTR = 0x294,
    MDMA_C10BNDTR = 0x2d4,
    MDMA_C11BNDTR = 0x314,
    MDMA_C12BNDTR = 0x354,
    MDMA_C13BNDTR = 0x394,
    MDMA_C14BNDTR = 0x3d4,
    MDMA_C15BNDTR = 0x414,
    MDMA_C0SAR = 0x058,
    MDMA_C1SAR = 0x098,
    MDMA_C2SAR = 0x0d8,
    MDMA_C3SAR = 0x118,
    MDMA_C4SAR = 0x158,
    MDMA_C5SAR = 0x198,
    MDMA_C6SAR = 0x1d8,
    MDMA_C7SAR = 0x218,
    MDMA_C8SAR = 0x258,
    MDMA_C9SAR = 0x298,
    MDMA_C10SAR = 0x2d8,
    MDMA_C11SAR = 0x318,
    MDMA_C12SAR = 0x358,
    MDMA_C13SAR = 0x398,
    MDMA_C14SAR = 0x3d8,
    MDMA_C15SAR = 0x418,
    MDMA_C0DAR = 0x05c,
    MDMA_C1DAR = 0x09c,
    MDMA_C2DAR = 0x0dc,
    MDMA_C3DAR = 0x11c,
    MDMA_C4DAR = 0x15c,
    MDMA_C5DAR = 0x19c,
    MDMA_C6DAR = 0x1dc,
    MDMA_C7DAR = 0x21c,
    MDMA_C8DAR = 0x25c,
    MDMA_C9DAR = 0x29c,
    MDMA_C10DAR = 0x2dc,
    MDMA_C11DAR = 0x31c,
    MDMA_C12DAR = 0x35c,
    MDMA_C13DAR = 0x39c,
    MDMA_C14DAR = 0x3dc,
    MDMA_C15DAR = 0x41c,
    MDMA_C0BRUR = 0x060,
    MDMA_C1BRUR = 0x0a0,
    MDMA_C2BRUR = 0x0e0,
    MDMA_C3BRUR = 0x120,
    MDMA_C4BRUR = 0x160,
    MDMA_C5BRUR = 0x1a0,
    MDMA_C6BRUR = 0x1e0,
    MDMA_C7BRUR = 0x220,
    MDMA_C8BRUR = 0x260,
    MDMA_C9BRUR = 0x2a0,
    MDMA_C10BRUR = 0x2e0,
    MDMA_C11BRUR = 0x320,
    MDMA_C12BRUR = 0x360,
    MDMA_C13BRUR = 0x3a0,
    MDMA_C14BRUR = 0x3e0,
    MDMA_C15BRUR = 0x420,
    MDMA_C0LAR = 0x064,
    MDMA_C1LAR = 0x0a4,
    MDMA_C2LAR = 0x0e4,
    MDMA_C3LAR = 0x124,
    MDMA_C4LAR = 0x164,
    MDMA_C5LAR = 0x1a4,
    MDMA_C6LAR = 0x1e4,
    MDMA_C7LAR = 0x224,
    MDMA_C8LAR = 0x264,
    MDMA_C9LAR = 0x2a4,
    MDMA_C10LAR = 0x2e4,
    MDMA_C11LAR = 0x324,
    MDMA_C12LAR = 0x364,
    MDMA_C13LAR = 0x3a4,
    MDMA_C14LAR = 0x3e4,
    MDMA_C15LAR = 0x424,
    MDMA_C0TBR = 0x068,
    MDMA_C1TBR = 0x0a8,
    MDMA_C2TBR = 0x0e8,
    MDMA_C3TBR = 0x128,
    MDMA_C4TBR = 0x168,
    MDMA_C5TBR = 0x1a8,
    MDMA_C6TBR = 0x1e8,
    MDMA_C7TBR = 0x228,
    MDMA_C8TBR = 0x268,
    MDMA_C9TBR = 0x2a8,
    MDMA_C10TBR = 0x2e8,
    MDMA_C11TBR = 0x328,
    MDMA_C12TBR = 0x368,
    MDMA_C13TBR = 0x3a8,
    MDMA_C14TBR = 0x3e8,
    MDMA_C15TBR = 0x428,
    MDMA_C0MAR = 0x070,
    MDMA_C1MAR = 0x0b0,
    MDMA_C2MAR = 0x0f0,
    MDMA_C3MAR = 0x130,
    MDMA_C4MAR = 0x170,
    MDMA_C5MAR = 0x1b0,
    MDMA_C6MAR = 0x1f0,
    MDMA_C7MAR = 0x230,
    MDMA_C8MAR = 0x270,
    MDMA_C9MAR = 0x2b0,
    MDMA_C10MAR = 0x2f0,
    MDMA_C11MAR = 0x330,
    MDMA_C12MAR = 0x370,
    MDMA_C13MAR = 0x3b0,
    MDMA_C14MAR = 0x3f0,
    MDMA_C15MAR = 0x430,
    MDMA_C0MDR = 0x074,
    MDMA_C1MDR = 0x0b4,
    MDMA_C2MDR = 0x0f4,
    MDMA_C3MDR = 0x134,
    MDMA_C4MDR = 0x174,
    MDMA_C5MDR = 0x1b4,
    MDMA_C6MDR = 0x1f4,
    MDMA_C7MDR = 0x234,
    MDMA_C8MDR = 0x274,
    MDMA_C9MDR = 0x2b4,
    MDMA_C10MDR = 0x2f4,
    MDMA_C11MDR = 0x334,
    MDMA_C12MDR = 0x374,
    MDMA_C13MDR = 0x3b4,
    MDMA_C14MDR = 0x3f4,
    MDMA_C15MDR = 0x434
  };

  // CR register.
  union tagMDMA_GISR0 {
    __IO uint32_t GISR0;
    __IO struct {
      uint32_t GIF : 16;
      uint32_t : 16;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagMDMA_GISR0 tMDMA_GISR0;

  union tagMDMA_CISR {
    __IO uint32_t CISR;
    __IO struct {
      uint32_t TEIF : 1;
      uint32_t CTCIF : 1;
      uint32_t BRTIF : 1;
      uint32_t BTIF : 1;
      uint32_t TCIF : 1;
      uint32_t : 11;
      uint32_t CRQA : 1;
      uint32_t : 15;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagMDMA_CISR tMDMA_CISR;

  union tagMDMA_CIFCR {
    __IO uint32_t CIFCR;
    __IO struct {
      uint32_t CTEIF : 1;
      uint32_t CCTCIF : 1;
      uint32_t CBRTIF : 1;
      uint32_t CBTIF : 1;
      uint32_t CLTCIF : 1;
      uint32_t : 27;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagMDMA_CIFCR tMDMA_CIFCR;

  union tagMDMA_CESR {
    __IO uint32_t CESR;
    __IO struct {
      uint32_t TEA : 7;
      uint32_t TED : 1;
      uint32_t TELD : 1;
      uint32_t TEMD : 1;
      uint32_t ASE : 1;
      uint32_t BSE : 1;
      uint32_t : 20;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagMDMA_CESR tMDMA_CESR;

  union tagMDMA_CCR {
    __IO uint32_t CCR;
    __IO struct {
      uint32_t EN : 1;
      uint32_t TEIE : 1;
      uint32_t CTCIE : 1;
      uint32_t BRTIE : 1;
      uint32_t BTIE : 1;
      uint32_t TCIE : 1;
      uint32_t PL : 2;
      uint32_t : 4;
      uint32_t BEX : 1;
      uint32_t HEX : 1;
      uint32_t WEX : 1;
      uint32_t : 1;
      uint32_t SWRQ : 1;
      uint32_t : 15;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagMDMA_CCR tMDMA_CCR;

    union tagMDMA_CTCR {
    __IO uint32_t CTCR;
    __IO struct {
      uint32_t SINC : 2;
      uint32_t DINC : 2;
      uint32_t SSIZE : 2;
      uint32_t DSIZE : 2;
      uint32_t SINCOS : 2;
      uint32_t DINCOS : 2;
      uint32_t SBURST : 3;
      uint32_t DBURST : 3;
      uint32_t TLEN : 7;
      uint32_t PKE : 1;
      uint32_t PAM : 2;
      uint32_t TRGM : 2;
      uint32_t SWRM : 1;
      uint32_t BWM : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagMDMA_CTCR tMDMA_CTCR;

  union tagMDMA_CBNDTR {
    __IO uint32_t CBNDTR;
    __IO struct {
      uint32_t BNDT : 17;
      uint32_t : 1;
      uint32_t BRSUM : 1;
      uint32_t BRDUM : 1;
      uint32_t BRC : 12;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagMDMA_CBNDTR tMDMA_CBNDTR;

  union tagMDMA_CSAR {
    __IO uint32_t CSAR;
    __IO uint32_t SAR : 32;
  } __attribute__ ((packed));

  typedef __IO union tagMDMA_CSAR tMDMA_CSAR;

  union tagMDMA_CDAR {
    __IO uint32_t CDAR;
    __IO uint32_t DAR : 32;
  } __attribute__ ((packed));

  typedef __IO union tagMDMA_CDAR tMDMA_CDAR;

  union tagMDMA_CBRUR {
    __IO uint32_t CBRUR;
    __IO struct {
      uint32_t SUV : 16;
      uint32_t DUV : 16;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagMDMA_CBRUR tMDMA_CBRUR;

  union tagMDMA_CLAR {
    __IO uint32_t CLAR;
    __IO uint32_t LAR : 32;
  } __attribute__ ((packed));

  typedef __IO union tagMDMA_CLAR tMDMA_CLAR;

  union tagMDMA_CTBR {
    __IO uint32_t CTBR;
    __IO struct {
      uint32_t TSEL : 6;
      uint32_t : 10;
      uint32_t SBUS : 1;
      uint32_t DBUS : 1;
      uint32_t : 14;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagMDMA_CTBR tMDMA_CTBR;

  union tagMDMA_CMAR {
    __IO uint32_t CMAR;
    __IO uint32_t MAR : 32;
  } __attribute__ ((packed));

  typedef __IO union tagMDMA_CMAR tMDMA_CMAR;

  union tagMDMA_CMDR {
    __IO uint32_t CMDR;
    __IO uint32_t MDR : 32;
  } __attribute__ ((packed));

  typedef __IO union tagMDMA_CMDR tMDMA_CMDR;

  // MDMA device class.

  class MDMA : public device {
  public:
    MDMA(const uint32_t &nBase = 0);
    MDMA(const MDMA &);
    ~MDMA();

  public:
    MDMA &operator=(const MDMA &);

  public:
    tMDMA_GISR0 *getGISR0(void);
    tMDMA_CISR *getCISR(const size_t &);
    tMDMA_CIFCR *getCIFCR(const size_t &);
    tMDMA_CESR *getCESR(const size_t &);
    tMDMA_CCR *getCCR(const size_t &);
    tMDMA_CTCR *getCTCR(const size_t &);
    tMDMA_CBNDTR *getCBNDTR(const size_t &);
    tMDMA_CSAR *getCSAR(const size_t &);
    tMDMA_CDAR *getCDAR(const size_t &);
    tMDMA_CBRUR *getCBRUR(const size_t &);
    tMDMA_CLAR *getCLAR(const size_t &);
    tMDMA_CTBR *getCTBR(const size_t &);
    tMDMA_CMAR *getCMAR(const size_t &);
    tMDMA_CMDR *getCMDR(const size_t &);
    bool init(const tMDMAChannels &,                                    \
              const tFunctionalState &,                                 \
              const tFunctionalState &,                                 \
              const tFunctionalState &,                                 \
              const tFunctionalState &,                                 \
              const tFunctionalState &,                                 \
              const tPriorityLevels &,                                  \
              const tFunctionalState &,                                 \
              const tFunctionalState &,                                 \
              const tFunctionalState &,                                 \
              const tIncrementModes &,                                  \
              const tDataSizes &,                                       \
              const tIncrementOffsetSizes &,                            \
              const tBurstConfigurations &,                             \
              const tFunctionalState &,                                 \
              const uint16_t &,                                         \
              const tBusSelections &,                                   \
              const tIncrementModes &,                                  \
              const tDataSizes &,                                       \
              const tIncrementOffsetSizes &,                            \
              const tBurstConfigurations &,                             \
              const tFunctionalState &,                                 \
              const uint16_t &,                                         \
              const tBusSelections &,                                   \
              const uint8_t &,                                          \
              const tFunctionalState &,                                 \
              const tPaddingModes &,                                    \
              const tTriggerModes &,                                    \
              const tFunctionalState &,                                 \
              const tFunctionalState &,                                 \
              const uint16_t &,                                         \
              const uint16_t &,                                         \
              const uint8_t &,                                          \
              void *,                                                   \
              void *,                                                   \
              void *,                                                   \
              void *,                                                   \
              void *);
    bool deInit(const tMDMAChannels &);
    bool setState(const tMDMAChannels &, const tFunctionalState &);

  private:
    tMDMA_GISR0 *m_pGISR0;
    tMDMA_CISR *m_pCISR[ 16 ];
    tMDMA_CIFCR *m_pCIFCR[ 16 ];
    tMDMA_CESR *m_pCESR[ 16 ];
    tMDMA_CCR *m_pCCR[ 16 ];
    tMDMA_CTCR *m_pCTCR[ 16 ];
    tMDMA_CBNDTR *m_pCBNDTR[ 16 ];
    tMDMA_CSAR *m_pCSAR[ 16 ];
    tMDMA_CDAR *m_pCDAR[ 16 ];
    tMDMA_CBRUR *m_pCBRUR[ 16 ];
    tMDMA_CLAR *m_pCLAR[ 16 ];
    tMDMA_CTBR *m_pCTBR[ 16 ];
    tMDMA_CMAR *m_pCMAR[ 16 ];
    tMDMA_CMDR *m_pCMDR[ 16 ];
  };

}

#ifdef __cplusplus
}
#endif

#endif // __STM32H7XX_MDMA_HPP

// end of stm32h7xx_mdma.hpp file.
