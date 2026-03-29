//-*- mode: c++; indent-tabs-mode: nil; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_spi.hpp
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

#ifndef __STM32H7XX_SPI_HPP
#define __STM32H7XX_SPI_HPP

#include <cstdarg>
#include <cstdint>
#include <cinttypes>

#include "atomic.hpp"
#include "utilities.hpp"
#include "queue.hpp"
#include "error.hpp"
#include "device.hpp"
#include "stm32h7xx.hpp"
#include "core_cm7.hpp"
#include "stm32h7xx_it.hpp"
#include "stm32h7xx_rcc.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  // SPI devices base addresses.
#define SPI1_BASE ((uint32_t) (APB2BUS_BASE + 0x3000))
#define SPI2_BASE ((uint32_t) (APB1BUS_BASE + 0x3800))
#define SPI3_BASE ((uint32_t) (APB1BUS_BASE + 0x3c00))
#define SPI4_BASE ((uint32_t) (APB2BUS_BASE + 0x3400))
#define SPI5_BASE ((uint32_t) (APB2BUS_BASE + 0x5000))
#define SPI6_BASE ((uint32_t) (APB4BUS_BASE + 0x1400))

  // I2S devices base addresses.
#define I2S1_BASE ((uint32_t) (APB2BUS_BASE + 0x3000))
#define I2S2_BASE ((uint32_t) (APB1BUS_BASE + 0x3800))
#define I2S3_BASE ((uint32_t) (APB1BUS_BASE + 0x3c00))

  /* Exported constants --------------------------------------------------------*/

  namespace SPI {

    //
    // SPI Peripheral.
    //

    enum tagSPI_DeviceNames {
      SPI1 = 1,
      SPI2,
      SPI3,
      SPI4,
      SPI5,
      SPI6,
      I2S1 = 2,
      I2S2,
      I2S3
    };

    typedef enum tagSPI_DeviceNames tSPI_DeviceNames;

    enum tagDataFrameSizes {
      DSIZE_4_BITS = 0b00011,
      DSIZE_5_BITS = 0b00100,
      DSIZE_6_BITS = 0b00101,
      DSIZE_7_BITS = 0b00110,
      DSIZE_8_BITS = 0b00111,
      DSIZE_9_BITS = 0b01000,
      DSIZE_10_BITS = 0b01001,
      DSIZE_11_BITS = 0b01010,
      DSIZE_12_BITS = 0b01011,
      DSIZE_13_BITS = 0b01100,
      DSIZE_14_BITS = 0b01101,
      DSIZE_15_BITS = 0b01110,
      DSIZE_16_BITS = 0b01111,
      DSIZE_17_BITS = 0b10000,
      DSIZE_18_BITS = 0b10001,
      DSIZE_19_BITS = 0b10010,
      DSIZE_20_BITS = 0b10011,
      DSIZE_21_BITS = 0b10100,
      DSIZE_22_BITS = 0b10101,
      DSIZE_23_BITS = 0b10110,
      DSIZE_24_BITS = 0b10111,
      DSIZE_25_BITS = 0b11000,
      DSIZE_26_BITS = 0b11001,
      DSIZE_27_BITS = 0b11010,
      DSIZE_28_BITS = 0b11011,
      DSIZE_29_BITS = 0b11100,
      DSIZE_30_BITS = 0b11101,
      DSIZE_31_BITS = 0b11110,
      DSIZE_32_BITS = 0b11111
    };

    typedef enum tagDataFrameSizes tDataFrameSizes;

    enum tagUnderrunVhaviorConfigurations {
      UDRCFG_CONSTANT_PATTERN = 0b00,
      UDRCFG_REPEATS_RECEIVED_DATA = 0b01,
      UDRCFG_REPEATS_LAST_TRANSMITTED_DATA = 0b10,
      UDFRCG_RESERVED = 0b11
    };

    typedef enum tagUnderrunVhaviorConfigurations tUnderrunVhaviorConfigurations;

    enum tagUnderrunDetectionConditions {
      UDRDET_DETECT_AT_BEGIN = 0b00,
      UDRDET_DETECT_AT_LAST = 0b01,
      UDRDET_DETECT_ON_ACTIVE_SS = 0b10,
      UDRDET_RESERVED = 0b11
    };

    typedef enum tagUnderrunDetectionConditions tUnderrunDetectionConditions;

    enum tagMasterIdlenesses {
      MASTER_NO_EXTRA_DELAY = 0b0000,
      MASTER_1_CLOCK_CYCLE = 0b0001,
      MASTER_2_CLOCK_CYCLE = 0b0010,
      MASTER_3_CLOCK_CYCLE = 0b0011,
      MASTER_4_CLOCK_CYCLE = 0b0100,
      MASTER_5_CLOCK_CYCLE = 0b0101,
      MASTER_6_CLOCK_CYCLE = 0b0110,
      MASTER_7_CLOCK_CYCLE = 0b0111,
      MASTER_8_CLOCK_CYCLE = 0b1000,
      MASTER_9_CLOCK_CYCLE = 0b1001,
      MASTER_10_CLOCK_CYCLE = 0b1010,
      MASTER_11_CLOCK_CYCLE = 0b1011,
      MASTER_12_CLOCK_CYCLE = 0b1100,
      MASTER_13_CLOCK_CYCLE = 0b1101,
      MASTER_14_CLOCK_CYCLE = 0b1110,
      MASTER_15_CLOCK_CYCLE = 0b1111
    };

    typedef enum tagMasterIdlenesses tMasterIdlenesses;

    enum tagCRCFrameSizes {
      CRCSIZE_RESERVED_1 = 0b00000,
      CRCSIZE_RESERVED_2 = 0b00001,
      CRCSIZE_RESERVED_3 = 0b00010,
      CRCSIZE_4_BITS = 0b00011,
      CRCSIZE_5_BITS = 0b00100,
      CRCSIZE_6_BITS = 0b00101,
      CRCSIZE_7_BITS = 0b00110,
      CRCSIZE_8_BITS = 0b00111,
      CRCSIZE_9_BITS = 0b01000,
      CRCSIZE_10_BITS = 0b01001,
      CRCSIZE_11_BITS = 0b01010,
      CRCSIZE_12_BITS = 0b01011,
      CRCSIZE_13_BITS = 0b01100,
      CRCSIZE_14_BITS = 0b01101,
      CRCSIZE_15_BITS = 0b01110,
      CRCSIZE_16_BITS = 0b01111,
      CRCSIZE_17_BITS = 0b10000,
      CRCSIZE_18_BITS = 0b10001,
      CRCSIZE_19_BITS = 0b10010,
      CRCSIZE_20_BITS = 0b10011,
      CRCSIZE_21_BITS = 0b10100,
      CRCSIZE_22_BITS = 0b10101,
      CRCSIZE_23_BITS = 0b10110,
      CRCSIZE_24_BITS = 0b10111,
      CRCSIZE_25_BITS = 0b11000,
      CRCSIZE_26_BITS = 0b11001,
      CRCSIZE_27_BITS = 0b11010,
      CRCSIZE_28_BITS = 0b11011,
      CRCSIZE_29_BITS = 0b11100,
      CRCSIZE_30_BITS = 0b11101,
      CRCSIZE_31_BITS = 0b11110,
      CRCSIZE_32_BITS = 0b11111
    };

    typedef enum tagCRCFrameSizes tCRCFrameSizes;

    enum tagMasterBaudRates {
      MBR_MASTER_CLOCK_DIV2 = 0b000,
      MBR_MASTER_CLOCK_DIV4 = 0b001,
      MBR_MASTER_CLOCK_DIV8 = 0b010,
      MBR_MASTER_CLOCK_DIV16 = 0b011,
      MBR_MASTER_CLOCK_DIV32 = 0b100,
      MBR_MASTER_CLOCK_DIV64 = 0b101,
      MBR_MASTER_CLOCK_DIV128 = 0b110,
      MBR_MASTER_CLOCK_DIV256 = 0b111,
    };

    typedef enum tagMasterBaudRates tMasterBaudRates;

    enum tagCommunicationModes {
      COMM_FULL_DUPLEX = 0b00,
      COMM_SIMPLEX_TRANSMITTER = 0b01,
      COMM_SIMPLEX_RECEIVER = 0b10,
      COMM_RESERVED = 0b11
    };

    typedef enum tagCommunicationModes tCommunicationModes;

    enum tagSerialProtocols {
      SP_SPI_MOTOROLA = 0xb000,
      SP_SPI_TI = 0b001,
      SP_SPI_RESERVED_1 = 0b010,
      SP_SPI_RESERVED_2 = 0b011,
      SP_SPI_RESERVED_3 = 0b100,
      SP_SPI_RESERVED_4 = 0b101,
      SP_SPI_RESERVED_5 = 0b110,
      SP_SPI_RESERVED_6 = 0b111
    };

    typedef enum tagSerialProtocols tSerialProtocols;

    enum tagSPI_BaudRates {
      SPI_FPCLK_DIV2 = 0b000,
      SPI_FPCLK_DIV4 = 0b001,
      SPI_FPCLK_DIV8 = 0b010,
      SPI_FPCLK_DIV16 = 0b011,
      SPI_FPCLK_DIV32 = 0b100,
      SPI_FPCLK_DIV64 = 0b101,
      SPI_FPCLK_DIV128 = 0b110,
      SPI_FPCLK_DIV256 = 0b111
    };

    typedef enum tagSPI_BaudRates tSPI_BaudRates;

    enum tagSPI_BidirectionalModes {
      SPI_2_LINE_UNIDIRECTIONAL_DATA_MODE = 0b0,
      SPI_1_LINE_BIDIRECTIONAL_DATA_MODE = 0b1
    };

    typedef enum tagSPI_BidirectionalModes tSPI_BidirectionalModes;

    enum tagSPI_DataFrameFormats {
      SPI_8_BIT_DATA_FRAME_FORMAT = 0b0,
      SPI_16_BIT_DATA_FRAME_FORMAT = 0b1
    };

    typedef enum tagSPI_DataFrameFormats tSPI_DataFrameFormats;

    enum tagSPI_FrameFormats {
      SPI_MOTOROLA_MODE = 0b0,
      SPI_TI_MODE = 0b1
    };

    typedef enum tagSPI_FrameFormats tSPI_FrameFormats;

    enum tagSPI_StatusFlags {
      SPI_RXP_FLAG =   0b0000000000000001,
      SPI_TXP_FLAG =   0b0000000000000010,
      SPI_DXP_FLAG =   0b0000000000000100,
      SPI_EOT_FLAG =   0b0000000000001000,
      SPI_TXTF_FLAG =  0b0000000000010000,
      SPI_UDR_FLAG =   0b0000000000100000,
      SPI_OVR_FLAG =   0b0000000001000000,
      SPI_CRCE_FLAG =  0b0000000010000000,
      SPI_TIFRE_FLAG = 0b0000000100000000,
      SPI_MODF_FLAG =  0b0000001000000000,
      SPI_TSERF_FLAG = 0b0000010000000000,
      SPI_SUSP_FLAG =  0b0000100000000000,
      SPI_TXC_FLAG =   0b0001000000000000,
      SPI_RXWNE_FLAG = 0b1000000000000000
    };

    typedef tagSPI_StatusFlags tSPI_StatusFlags;

    // Registers offset.
    enum tagRegistersOffsets {
      SPI_CR1 = 0x00,
      SPI_CR2 = 0x04,
      SPI_CFG1 = 0x08,
      SPI_CFG2 = 0x0c,
      SPI_IER = 0x10,
      SPI_SR = 0x14,
      SPI_IFCR = 0x18,
      SPI_TXDR = 0x20,
      SPI_RXDR = 0x30,
      SPI_CRCPOLY = 0x40,
      SPI_TXCRC = 0x44,
      SPI_RXCRC = 0x48,
      SPI_UDRDR = 0x4c,
      SPI_I2SCFGR = 0x50
    };

    typedef enum tagRegistersOffsets tRegistersOffsets;

    // SPI_CR1 register.
    union tagSPI_CR1 {
      __IO uint32_t CR1;
      __IO struct {
        uint32_t SPE : 1;
        uint32_t : 7;
	uint32_t MASRX : 1;
	uint32_t CSTART : 1;
	uint32_t CSUSP : 1;
	uint32_t HDDIR : 1;
	uint32_t SSI : 1;
	uint32_t CRC33_17 : 1;
	uint32_t RCRCINI : 1;
	uint32_t TCRCINI : 1;
	uint32_t IOLOCK : 1;
	uint32_t : 15;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSPI_CR1 tSPI_CR1;

    // SPI_CR2 register.
    union tagSPI_CR2 {
      __IO uint32_t CR2;
      __IO struct {
	uint32_t TSIZE : 16;
	uint32_t TSER : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSPI_CR2 tSPI_CR2;

    // SPI_CFG1 register.
    union tagSPI_CFG1 {
      __IO uint32_t CFG1;
      __IO struct {
        uint32_t DSIZE : 5;
        uint32_t FTHLV : 4;
        uint32_t UDRCFG : 2;
        uint32_t UDRDET : 2;
        uint32_t : 1;
        uint32_t RXDMAEN : 1;
        uint32_t TXDMAEN : 1;
        uint32_t CRCSIZE : 5;
        uint32_t : 1;
        uint32_t CRCEN : 1;
        uint32_t : 5;
        uint32_t MBR : 3;
        uint32_t : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSPI_CFG1 tSPI_CFG1;

    // SPI_CFG2 register.
    union tagSPI_CFG2 {
      __IO uint32_t CFG2;
      __IO struct {
        uint32_t MSSI : 4;
        uint32_t MIDI : 4;
        uint32_t : 7;
        uint32_t IOSWP : 1;
        uint32_t : 1;
        uint32_t COMM : 2;
        uint32_t SP : 3;
        uint32_t MASTER : 1;
        uint32_t LSBFIRST : 1;
        uint32_t CPHA : 1;
        uint32_t CPOL : 1;
        uint32_t SSM : 1;
        uint32_t : 1;
        uint32_t SSIOP : 1;
        uint32_t SSOE : 1;
        uint32_t SSOM : 1;
        uint32_t AFCNTR : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSPI_CFG2 tSPI_CFG2;

    // SPI_IER register.
    union tagSPI_IER {
      __IO uint32_t IER;
      __IO struct {
        uint32_t RXPIE : 1;
        uint32_t TXPIE : 1;
        uint32_t DXPIE : 1;
        uint32_t EOTIE : 1;
        uint32_t TXTFIE : 1;
        uint32_t UDRIE : 1;
        uint32_t OVRIE : 1;
        uint32_t CRCEIE : 1;
        uint32_t TIFREIE : 1;
        uint32_t MODFIE : 1;
        uint32_t TSERFIE : 1;
        uint32_t : 21;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSPI_IER tSPI_IER;

    // SPI_SR register.
    union tagSPI_SR {
      __IO uint32_t SR;
      __IO struct {
        uint32_t RXP : 1;
        uint32_t TXP : 1;
        uint32_t DXP : 1;
        uint32_t EOT : 1;
        uint32_t TXTF : 1;
	uint32_t UDR : 1;
	uint32_t OVR : 1;
        uint32_t CRCE : 1;
        uint32_t TIFRE : 1;
        uint32_t MODF : 1;
        uint32_t TSERF : 1;
        uint32_t SUSP : 1;
        uint32_t TXC : 1;
        uint32_t RXPLVL : 2;
	uint32_t RXWNE : 1;
	uint32_t CTSIZE : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSPI_SR tSPI_SR;

    // SPI_IFCR register.
    union tagSPI_IFCR {
      __IO uint32_t IFCR;
      __IO struct {
        uint32_t : 3;
        uint32_t EOTC : 1;
        uint32_t TXTFC : 1;
        uint32_t UDRC : 1;
        uint32_t OVRC : 1;
        uint32_t CRCEC : 1;
        uint32_t TIFREC : 1;
        uint32_t MODFC : 1;
        uint32_t TSERFC : 1;
        uint32_t SUSPC : 1;
        uint32_t : 20;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSPI_IFCR tSPI_IFCR;

    // SPI_TXDR register.
    union tagSPI_TXDR {
      __IO uint32_t TXDR;
      __IO struct {
        uint32_t : 32;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSPI_TXDR tSPI_TXDR;

    // SPI_RXDR register.
    union tagSPI_RXDR {
      __IO uint32_t RXDR;
      __IO struct {
        uint32_t : 32;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSPI_RXDR tSPI_RXDR;

    // SPI_CRCPOLY register.
    union tagSPI_CRCPOLY {
      __IO uint32_t CRCPOLY;
      __IO struct {
        uint32_t : 32;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSPI_CRCPOLY tSPI_CRCPOLY;

    // SPI_TXCRC register.
    union tagSPI_TXCRC {
      __IO uint32_t TXCRC;
      __IO struct {
        uint32_t : 32;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSPI_TXCRC tSPI_TXCRC;

    // SPI_RXCRCR register.
    union tagSPI_RXCRC {
      __IO uint32_t RXCRC;
      __IO struct {
        uint32_t : 32;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSPI_RXCRC tSPI_RXCRC;

    // SPI_UDRDR register.
    union tagSPI_UDRDR {
      __IO uint32_t UDRDR;
      __IO struct {
        uint32_t : 32;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSPI_UDRDR tSPI_UDRDR;

    // SPI_I2SCFGR register.
    union tagSPI_I2SCFGR {
      __IO uint32_t I2SCFGR;
      __IO struct {
        uint32_t I2SMOD : 1;
        uint32_t I2SCFG : 3;
        uint32_t I2SSTD : 2;
        uint32_t : 1;
        uint32_t PCMSYNC : 1;
        uint32_t DATLEN : 2;
        uint32_t CHLEN : 1;
        uint32_t CKPOL : 1;
        uint32_t FIXCH : 1;
        uint32_t WSINV : 1;
        uint32_t DATFMT : 1;
        uint32_t : 1;
        uint32_t I2SDIV : 8;
        uint32_t ODD : 1;
        uint32_t MCKOE : 1;
        uint32_t : 6;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSPI_I2SCFGR tSPI_I2SCFGR;

    // SPI class.
    class SPI : public DEVICE::device {
    public:
      SPI(const tSPI_DeviceNames &sDeviceName = SPI1);
      SPI(const SPI &);
      ~SPI(void);

    public:
      SPI &operator=(const SPI &);

    public:
      tSPI_CR1 *getCR1(void);
      tSPI_CR2 *getCR2(void);
      tSPI_CFG1 *getCFG1(void);
      tSPI_CFG2 *getCFG2(void);
      tSPI_IER *getIER(void);
      tSPI_SR *getSR(void);
      tSPI_IFCR *getIFCR(void);
      tSPI_TXDR *getTXDR(void);
      tSPI_RXDR *getRXDR(void);
      tSPI_CRCPOLY *getCRCPOLY(void);
      tSPI_TXCRC *getTXCRC(void);
      tSPI_RXCRC *getRXCRC(void);
      tSPI_UDRDR *getUDRDR(void);
      tSPI_I2SCFGR *getI2SCFGR(void);
      uint16_t getTimeOut(void);
      void setTimeOut(const uint16_t &nTimeOut = 100);

    public:

      // Function used to set the PWR configuration to the enable state
      bool initMaster(const tFlagStatus &,             // CR1 - MASRX master automatic SUSP in Receive mode.
                      const tCommunicationDirection &, // CR1 - HDDIR Rx/Tx direction at Half-duplex mode.
                      const tLogicLevel &,             // CR1 - SSI internal SS signal input level.
                      const tFunctionalState &,        // CR1 - CRC33_17 32-bit CRC polynomial configuration.
                      const tFlagStatus &,             // CR1 - RCRCINI crc calculation initialization pattern control for receiver.
                      const tFlagStatus &,             // CR1 - TCRCINI crc calculation initialization pattern control for transmitter.
                      const tFlagStatus &,             // CR1 - IOLOCK loching the AF configuration of associated IOs.
                      //
                      const uint16_t &,                // CR2 - TSIZE number of data at current transfer.
                      const uint16_t &,                // CR2 - TSER number of data transfer extension to be reload into tsize.
                      //
                      const tDataFrameSizes &,         // CFG1 - DSIZE number of bits in at single SPI data frame.
                      const uint8_t &,
                      const tFunctionalState &,
                      const tFunctionalState &,
                      const tCRCFrameSizes &,
                      const tFunctionalState &,
                      const tMasterBaudRates &,
                      //
                      const tMasterIdlenesses &,       // CFG2 - MSSI master SS idleness.
                      const tMasterIdlenesses &,       // CFG2 - MIDI master Inetr-Data idleness.
                      const tFlagStatus &,             // CFG2 - IOSWP swap functionality of MISO and MOSI pins.
                      const tCommunicationModes &,     // CFG2 - COMM SPI communication mode.
                      const tSerialProtocols &,        // CFG2 - SP Serial protocol.
                      const tBoolean &,                // CFG2 - MASTER SPI master.
                      const tFlagStatus &,             // CFG2 - LSBFIRST data frame format.
                      const tFlagStatus &,             // CFG2 - CPHA clock phase.
                      const tFlagStatus &,             // CFG2 - CPOL clock polarity.
                      const tFlagStatus &,             // CFG2 - SSM software management of SS.
                      const tLogicLevel &,             // CFG2 - SSIOP SS input/output polarity.
                      const tFunctionalState &,        // CFG2 - SSOE SS output enable.
                      const tFunctionalState &,        // CFG2 - SSOM SS output management in master mode.
                      const tFlagStatus &,             // CFG2 - AFCNTR alternate function GPIOs control.
                      const uint16_t &nTimeOut = 256);

      // Function used to set the PWR configuration to the default reset state
      bool deInit(void);
      bool enable(void);
      bool disable(void);

    public:
      //bool receive(uint32_t *pData = nullptr);
      //bool transmit(const uint32_t &nData = 0, uint32_t *pData = nullptr);
      bool receive(uint32_t *pData = nullptr);
      bool transmit(const uint32_t &);
      bool getStatus(const tSPI_StatusFlags &, tFlagStatus &);

    private:
      uint16_t m_nTimeOut;

    private:
      tSPI_CR1 *m_pCR1;
      tSPI_CR2 *m_pCR2;
      tSPI_CFG1 *m_pCFG1;
      tSPI_CFG2 *m_pCFG2;
      tSPI_IER *m_pIER;
      tSPI_SR *m_pSR;
      tSPI_IFCR *m_pIFCR;
      tSPI_TXDR *m_pTXDR;
      tSPI_RXDR *m_pRXDR;
      tSPI_CRCPOLY *m_pCRCPOLY;
      tSPI_TXCRC *m_pTXCRC;
      tSPI_RXCRC *m_pRXCRC;
      tSPI_UDRDR *m_pUDRDR;
      tSPI_I2SCFGR *m_pI2SCFGR;
    };

  }

#ifdef __cplusplus
}
#endif

#endif // __STM32H7XX_SPI_HPP

// end of stm32h7xx_spi.hpp file.
