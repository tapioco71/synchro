//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_dma.hpp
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

#ifndef __STM32H7XX_DMA_HPP
#define __STM32H7XX_DMA_HPP

#include <cstdint>
#include <cinttypes>
#include <ctime>
#include <algorithm>
#include <iterator>
#include <list>

#include "utilities.hpp"
#include "queue.hpp"
#include "error.hpp"
#include "stm32h7xx.hpp"
#include "core_cm7.hpp"
#include "stm32h7xx_it.hpp"

#define IS_DMA_CHANNEL(n) ((n >= DMA::DMA_CHANNEL0) && (n <= DMA::DMA_CHANNEL7))

#define DMA1_BASE ((uint32_t) (AHB1BUS_BASE + 0x00000000))
#define DMA2_BASE ((uint32_t) (AHB1BUS_BASE + 0x0x000400))

#ifdef __cplusplus
extern "C" {
#endif

namespace DMA {

  enum tagDataTransferDirections {
    DIR_PERIPHERAL_TO_MEMORY = 0b00,
    DIR_MEMORY_TO_PERIPHERAL = 0b01,
    DIR_MEMORY_TO_MEMORY = 0b10,
    DIR_RESERVED = 0b11
  };

  typedef enum tagDataTransferDirections tDataTransferDirections;

  enum tagIncrementModes {
    INC_FIXED_ADDRESS_POINTER = 0b0,
    INC_INCREMENTED_ADDRESS_POINTER = 0b1
  };

  typedef enum tagIncrementModes tIncrementModes;

  enum tagDataSizes {
    SIZE_BYTE = 0b00,
    SIZE_HALF_WORD = 0b01,
    SIZE_WORD = 0b10,
    SIZE_RESERVED = 0b11
  };

  typedef enum tagDataSizes tDataSizes;

  enum tagIncrementOffsetSizes {
    INCOS_BASED_ON_PSIZE = 0b0,
    INCOS_4_BYTES = 0b1
  };

  typedef enum tagIncrementOffsetSizes tIncrementOffsetSizes;

  enum tagPriorityLevels {
    PL_LOW = 0b00,
    PL_MEDIUM = 0b01,
    PL_HIGH = 0b10,
    PL_VERY_HIGH = 0b11
  };

  typedef enum tagPriorityLevels tPriorityLevels;

  enum tagCurrentTargets {
    CT_SM0AR = 0b0,
    CT_SM1AR = 0b1
  };

  typedef enum tagCurrentTargets tCurrentTargets;

  enum tagBurstTransferConfigurations {
    BURST_SINGLE_TRANSFER = 0b00,
    BURST_INCR4 = 0b01,
    BURST_INCR8 = 0b10,
    BURST_INCR16 = 0b11
  };

  typedef enum tagBurstTransferConfigurations tBurstTransferConfigurations;

  enum tagFIFOThresholdSelections {
    FTH_ONE_QUARTER_FULL_FIFO = 0b00,
    FTH_HALF_FULL_FIFO = 0b01,
    FTH_THREE_QUARTERS_FULL_FIFO = 0b10,
    FTH_FULL_FIFO = 0b11
  };

  typedef enum tagFIFOThresholdSelections tFIFOThresholdSelections;

  enum tagFIFOStatuses {
    FS_FROM_0_TO_ONE_QUARTER = 0b000,
    FS_FROM_ONE_QUARTER_TO_HALF = 0b001,
    FS_FROM_HALF_TO_THREE_QUARTERS = 0b010,
    FS_FROM_THREE_QUARTERS_TO_FULL = 0b011,
    FS_EMPTY = 0b100,
    FS_FULL = 0b101
  };

  typedef enum tagFIFOStatuses tFIFOStatuses;

  enum tagDMAChannels {
    DMA_CHANNEL0 = 0x00,
    DMA_CHANNEL1,
    DMA_CHANNEL2,
    DMA_CHANNEL3,
    DMA_CHANNEL4,
    DMA_CHANNEL5,
    DMA_CHANNEL6,
    DMA_CHANNEL7
  };

  typedef enum tagDMAChannels tDMAChannels;

  //
  // DMA Peripheral.
  //

  enum tagDMARegistersOffsets {
    DMA_LISR = 0x00,
    DMA_HISR = 0x04,
    DMA_LIFCR = 0x08,
    DMA_HIFCR = 0x0c,
    // Channel 0
    DMA_S0CR = 0x10,
    DMA_S0NDTR = 0x14,
    DMA_S0PAR = 0x18,
    DMA_S0M0AR = 0x1c,
    DMA_S0M1AR = 0x20,
    DMA_S0FCR = 0x24,
    // Channel 1
    DMA_S1CR = 0x28,
    DMA_S1NDTR = 0x2c,
    DMA_S1PAR = 0x30,
    DMA_S1M0AR = 0x34,
    DMA_S1M1AR = 0x38,
    DMA_S1FCR = 0x3c,
    // Channel 2
    DMA_S2CR = 0x40,
    DMA_S2NDTR = 0x44,
    DMA_S2PAR = 0x48,
    DMA_S2M0AR = 0x4c,
    DMA_S2M1AR = 0x50,
    DMA_S2FCR = 0x54,
    // Channel 3
    DMA_S3CR = 0x58,
    DMA_S3NDTR = 0x5c,
    DMA_S3PAR = 0x60,
    DMA_S3M0AR = 0x64,
    DMA_S3M1AR = 0x68,
    DMA_S3FCR = 0x6c,
    // Channel 4
    DMA_S4CR = 0x70,
    DMA_S4NDTR = 0x74,
    DMA_S4PAR = 0x78,
    DMA_S4M0AR = 0x7c,
    DMA_S4M1AR = 0x80,
    DMA_S4FCR = 0x84,
    // Channel 5
    DMA_S5CR = 0x88,
    DMA_S5NDTR = 0x8c,
    DMA_S5PAR = 0x90,
    DMA_S5M0AR = 0x94,
    DMA_S5M1AR = 0x98,
    DMA_S5FCR = 0x9c,
    // Channel 6
    DMA_S6CR = 0xa0,
    DMA_S6NDTR = 0xa4,
    DMA_S6PAR = 0xa8,
    DMA_S6M0AR = 0xac,
    DMA_S6M1AR = 0xb0,
    DMA_S6FCR = 0xb4,
    // Channel 7
    DMA_S7CR = 0xb8,
    DMA_S7NDTR = 0xbc,
    DMA_S7PAR = 0xc0,
    DMA_S7M0AR = 0xc4,
    DMA_S7M1AR = 0xc8,
    DMA_S7FCR = 0xcc
  };

  typedef enum tagDMARegistersOffsets tDMARegistersOffsets;

  struct tagChannel {
    size_t m_nChannelNumber;
    tFunctionalState m_sDirectModeErrorInterruptState;
    tFunctionalState m_sTransferErrorInterruptState;
    tFunctionalState m_sHalfTransferInterruptState;
    tFunctionalState m_sTransferCompleteInterruptState;
    tFunctionalState m_sFIFOErrorInterruptState;
    tFunctionalState m_sPeripheralFlowControllerState;
    tDataTransferDirections m_sDataTransferDirection;
    tFunctionalState m_sCircularModeState;
    tIncrementModes m_sPeripheralIncrementMode;
    tIncrementModes m_sMemoryIncrementMode;
    tDataSizes m_sPeripheralDataSize;
    tDataSizes m_sMemoryDataSize;
    tIncrementOffsetSizes m_sPeripheralIncrementOffsetSize;
    tPriorityLevels m_sPriorityLevel;
    tFunctionalState m_sDoubleBufferModeState;
    tCurrentTargets m_sCurrentTarget;
    tFunctionalState m_sBufferableTransferState;
    tBurstTransferConfigurations m_sPeripheralBurstTransferConfiguration;
    tBurstTransferConfigurations m_sMemoryBurstTransferConfiguration;
    tFIFOThresholdSelections m_sFIFOThresholdSelections;
    tFunctionalState m_sDirectModeState;
    uint16_t m_nNumberOfDataItemsToTransfer;
    void *m_pPeripheralAddress;
    void *m_pMemoryAddress0;
    void *m_pMemoryAddress1;
  };

  typedef struct tagChannel tChannel;

  // LISR register.
  union tagDMA_LISR {
    __IO uint32_t LISR;
    __IO struct {
      // Channel 0
      uint32_t FEIF0 : 1;
      uint32_t : 1;
      uint32_t DMEIF0 : 1;
      uint32_t TEIF0 : 1;
      uint32_t HTIF0 : 1;
      uint32_t TCIF0 : 1;
      // Channel 1
      uint32_t FEIF1 : 1;
      uint32_t : 1;
      uint32_t DMEIF1 : 1;
      uint32_t TEIF1 : 1;
      uint32_t HTIF1 : 1;
      uint32_t TCIF1 : 1;
      uint32_t : 4;
      // Channel 2
      uint32_t FEIF2 : 1;
      uint32_t : 1;
      uint32_t DMEIF2 : 1;
      uint32_t TEIF2 : 1;
      uint32_t HTIF2 : 1;
      uint32_t TCIF2 : 1;
      // Channel 3
      uint32_t FEIF3 : 1;
      uint32_t : 1;
      uint32_t DMEIF3 : 1;
      uint32_t TEIF3 : 1;
      uint32_t HTIF3 : 1;
      uint32_t TCIF3 : 1;
      uint32_t : 4;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagDMA_LISR tDMA_LISR;

  // HISR register.
  union tagDMA_HISR {
    __IO uint32_t HISR;
    __IO struct {
      // Channel 4
      uint32_t FEIF4 : 1;
      uint32_t : 1;
      uint32_t DMEIF4 : 1;
      uint32_t TEIF4 : 1;
      uint32_t HTIF4 : 1;
      uint32_t TCIF4 : 1;
      // Channel 5
      uint32_t FEIF5 : 1;
      uint32_t : 1;
      uint32_t DMEIF5 : 1;
      uint32_t TEIF5 : 1;
      uint32_t HTIF5 : 1;
      uint32_t TCIF5 : 1;
      uint32_t : 4;
      // Channel 6
      uint32_t FEIF6 : 1;
      uint32_t : 1;
      uint32_t DMEIF6 : 1;
      uint32_t TEIF6 : 1;
      uint32_t HTIF6 : 1;
      uint32_t TCIF6 : 1;
      // Channel 7
      uint32_t FEIF7 : 1;
      uint32_t : 1;
      uint32_t DMEIF7 : 1;
      uint32_t TEIF7 : 1;
      uint32_t HTIF7 : 1;
      uint32_t TCIF7 : 1;
      uint32_t : 4;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagDMA_HISR tDMA_HISR;

  // LIFCR register.
  union tagDMA_LIFCR {
    __IO uint32_t LIFCR;
    __IO struct {
      // Channel 0
      uint32_t CFEIF0 : 1;
      uint32_t : 1;
      uint32_t CDMEIF0 : 1;
      uint32_t CTEIF0 : 1;
      uint32_t CHTIF0 : 1;
      uint32_t CTCIF0 : 1;
      // Channel 1
      uint32_t CFEIF1 : 1;
      uint32_t : 1;
      uint32_t CDMEIF1 : 1;
      uint32_t CTEIF1 : 1;
      uint32_t CHTIF1 : 1;
      uint32_t CTCIF1 : 1;
      uint32_t : 4;
      // Channel 2
      uint32_t CFEIF2 : 1;
      uint32_t : 1;
      uint32_t CDMEIF2 : 1;
      uint32_t CTEIF2 : 1;
      uint32_t CHTIF2 : 1;
      uint32_t CTCIF2 : 1;
      // Channel 3
      uint32_t CFEIF3 : 1;
      uint32_t : 1;
      uint32_t CDMEIF3 : 1;
      uint32_t CTEIF3 : 1;
      uint32_t CHTIF3 : 1;
      uint32_t CTCIF3 : 1;
      uint32_t : 4;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagDMA_LIFCR tDMA_LIFCR;

  // HISR register.
  union tagDMA_HIFCR {
    __IO uint32_t HIFCR;
    __IO struct {
      // Channel 4
      uint32_t CFEIF4 : 1;
      uint32_t : 1;
      uint32_t CDMEIF4 : 1;
      uint32_t CTEIF4 : 1;
      uint32_t CHTIF4 : 1;
      uint32_t CTCIF4 : 1;
      // Channel 5
      uint32_t CFEIF5 : 1;
      uint32_t : 1;
      uint32_t CDMEIF5 : 1;
      uint32_t CTEIF5 : 1;
      uint32_t CHTIF5 : 1;
      uint32_t CTCIF5 : 1;
      uint32_t : 4;
      // Channel 6
      uint32_t CFEIF6 : 1;
      uint32_t : 1;
      uint32_t CDMEIF6 : 1;
      uint32_t CTEIF6 : 1;
      uint32_t CHTIF6 : 1;
      uint32_t CTCIF6 : 1;
      // Channel 7
      uint32_t CFEIF7 : 1;
      uint32_t : 1;
      uint32_t CDMEIF7 : 1;
      uint32_t CTEIF7 : 1;
      uint32_t CHTIF7 : 1;
      uint32_t CTCIF7 : 1;
      uint32_t : 4;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagDMA_HIFCR tDMA_HIFCR;

  union tagDMA_SCR {
    __IO uint32_t SCR;
    __IO struct {
      uint32_t EN : 1;
      uint32_t DMEIE : 1;
      uint32_t TEIE : 1;
      uint32_t HTIE : 1;
      uint32_t TCIE : 1;
      uint32_t PFCTRL : 1;
      uint32_t DIR : 2;
      uint32_t CIRC : 1;
      uint32_t PINC : 1;
      uint32_t MINC : 1;
      uint32_t PSIZE : 2;
      uint32_t MSIZE : 2;
      uint32_t PINCOS : 1;
      uint32_t PL : 2;
      uint32_t DBM : 1;
      uint32_t CT : 1;
      uint32_t TRBUFF : 1;
      uint32_t PBURST : 2;
      uint32_t MBURST : 2;
      uint32_t : 7;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagDMA_SCR tDMA_SCR;

  union tagDMA_SNDTR {
    __IO uint32_t SNDTR;
    __IO struct {
      uint32_t NDT : 16;
      uint32_t : 16;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagDMA_SNDTR tDMA_SNDTR;

  union tagDMA_SPAR {
    __IO uint32_t SPAR;
    __IO uint32_t PAR : 32;
  } __attribute__ ((packed));

  typedef __IO union tagDMA_SPAR tDMA_SPAR;

  union tagDMA_SM0AR {
    __IO uint32_t SM0AR;
    __IO uint32_t M0A : 32;
  } __attribute__ ((packed));

  typedef __IO union tagDMA_SM0AR tDMA_SM0AR;

  union tagDMA_SM1AR {
    __IO uint32_t SM1AR;
    __IO uint32_t M1A : 32;
  } __attribute__ ((packed));

  typedef __IO union tagDMA_SM1AR tDMA_SM1AR;

  union tagDMA_SFCR {
    __IO uint32_t SFCR;
    __IO struct {
      uint32_t FTH : 2;
      uint32_t DMDIS : 1;
      uint32_t FS : 3;
      uint32_t : 1;
      uint32_t FEIE : 1;
      uint32_t : 24;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagDMA_SFCR tDMA_SFCR;

  // DMA device class.

  class DMA : public DEVICE::device
  {
  public:
    DMA(const uint32_t &nBase = 0);
    DMA(const DMA &);
    ~DMA();

  public:
    DMA &operator=(const DMA &);

  public:
    tDMA_LISR *getLISR(void);
    tDMA_HISR *getHISR(void);
    tDMA_LIFCR *getLIFCR(void);
    tDMA_HIFCR *getHIFCR(void);
    // Channels registers.
    tDMA_SCR *getSCR(const size_t &);
    std::array< tDMA_SCR *, 8 > getSCRArray(void);
    tDMA_SNDTR *getSNDTR(const size_t &);
    std::array< tDMA_SNDTR *, 8 > getSNDTRArray(void);
    tDMA_SPAR *getSPAR(const size_t &);
    std::array< tDMA_SPAR *, 8 > getSPARArray(void);
    tDMA_SM0AR *getSM0AR(const size_t &);
    std::array< tDMA_SM0AR *, 8 > getSM0ARArray(void);
    tDMA_SM1AR *getSM1AR(const size_t &);
    std::array< tDMA_SM1AR *, 8 > getSM1ARArray(void);
    tDMA_SFCR *getSFCR(const size_t &);
    std::array< tDMA_SFCR *, 8 > getSFCRArray(void);
    bool init(std::list<tChannel>);
    bool deInit(const tDMAChannels &);
    bool setState(const tDMAChannels &, const tFunctionalState &);

  private:
    tDMA_LISR *m_pLISR;
    tDMA_HISR *m_pHISR;
    tDMA_LIFCR *m_pLIFCR;
    tDMA_HIFCR *m_pHIFCR;
    std::array< tDMA_SCR *, 8 > m_sSCR;
    std::array< tDMA_SNDTR *, 8 > m_sSNDTR;
    std::array< tDMA_SPAR *, 8 > m_sSPAR;
    std::array< tDMA_SM0AR *, 8 > m_sSM0AR;
    std::array< tDMA_SM1AR *, 8 > m_sSM1AR;
    std::array< tDMA_SFCR *, 8 > m_sSFCR;
  };

}

#ifdef __cplusplus
}
#endif

#endif // __STM32H7XX_DMA_HPP

// end of stm32h7xx_dma.hpp file.
