//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_i2c.hpp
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

#ifndef __STM32H7XX_I2C_HPP
#define __STM32H7XX_I2C_HPP

#include <cstdarg>
#include <cstdint>
#include <cinttypes>
#include <array>
#include <iterator>

#include "utilities.hpp"
#include "queue.hpp"
#include "stm32h7xx_it.hpp"
#include "stm32h7xx.hpp"

#define I2C1_BASE ((uint32_t) APB1BUS_BASE + 0x5400)
#define I2C2_BASE ((uint32_t) APB1BUS_BASE + 0x5800)
#define I2C3_BASE ((uint32_t) APB1BUS_BASE + 0x5c00)
#define I2C4_BASE ((uint32_t) APB4BUS_BASE + 0x1c00)
#define I2C5_BASE ((uint32_t) APB1BUS_BASE + 0x6400)

#ifdef __cplusplus
extern "C" {
#endif

  namespace I2C {

    enum tagI2CDevices {
      NONE = 0x00,
      I2C1,
      I2C2,
      I2C3,
      I2C4,
      I2C5
    };

    typedef enum tagI2CDevices tI2CDevices;

    enum tagI2CModes {
      I2C_SLAVE_TRANSMITTER,
      I2C_SLAVE_RECEIVER,
      I2C_MASTER_TRANSMITTER,
      I2C_MASTER_RECEIVER
    };

    typedef enum tagI2CModes tI2CModes;

    enum tagDigitalNoiseFilterCapabilities {
      I2C_DIGITAL_FILTER_DISABLED = 0,
      I2C_DIGITAL_FILTER_ENABLED_1_TI2CCLK,
      I2C_DIGITAL_FILTER_ENABLED_2_TI2CCLK,
      I2C_DIGITAL_FILTER_ENABLED_3_TI2CCLK,
      I2C_DIGITAL_FILTER_ENABLED_4_TI2CCLK,
      I2C_DIGITAL_FILTER_ENABLED_5_TI2CCLK,
      I2C_DIGITAL_FILTER_ENABLED_6_TI2CCLK,
      I2C_DIGITAL_FILTER_ENABLED_7_TI2CCLK,
      I2C_DIGITAL_FILTER_ENABLED_8_TI2CCLK,
      I2C_DIGITAL_FILTER_ENABLED_9_TI2CCLK,
      I2C_DIGITAL_FILTER_ENABLED_10_TI2CCLK,
      I2C_DIGITAL_FILTER_ENABLED_11_TI2CCLK,
      I2C_DIGITAL_FILTER_ENABLED_12_TI2CCLK,
      I2C_DIGITAL_FILTER_ENABLED_13_TI2CCLK,
      I2C_DIGITAL_FILTER_ENABLED_14_TI2CCLK,
      I2C_DIGITAL_FILTER_ENABLED_15_TI2CCLK
    };

    typedef enum tagDigitalNoiseFilterCapabilities tDigitalNoiseFilterCapabilities;

    enum tagOwnAddressModes {
      I2C_OWN_ADDRESS_1_7_BIT = 0,
      I2C_OWN_ADDRESS_1_10_BIT
    };

    typedef enum tagOwnAddressModes tOwnAddressModes;

    //
    // I2C Peripheral.
    //

    // Registers offsets.
    enum tagRegistersOffsets {
      I2C_CR1 = 0x00,
      I2C_CR2 = 0x04,
      I2C_OAR1 = 0x08,
      I2C_OAR2 = 0x0c,
      I2C_TIMINGR = 0x10,
      I2C_TIMEOUTR = 0x14,
      I2C_ISR = 0x18,
      I2C_ICR = 0x1c,
      I2C_PECR = 0x20,
      I2C_RXDR = 0x24,
      I2C_TXDR = 0x28
    };

    typedef enum tagRegistersOffsets tRegistersOffsets;

    union tagI2C_CR1 {
      __IO uint32_t CR1;
      __IO struct {
        uint32_t PE : 1;
        uint32_t TXIE : 1;
        uint32_t RXIE : 1;
        uint32_t ADDRIE : 1;
        uint32_t NACKIE : 1;
        uint32_t STOPIE : 1;
        uint32_t TCIE : 1;
        uint32_t ERRIE : 1;
        uint32_t DNF : 4;
        uint32_t ANFOFF : 1;
        uint32_t : 1;
        uint32_t TXDMAEN : 1;
        uint32_t RXDMAEN : 1;
        uint32_t SBC : 1;
        uint32_t NOSTRETCH : 1;
        uint32_t WUPEN : 1;
        uint32_t GCEN : 1;
        uint32_t SMBHEN : 1;
        uint32_t SMBDEN : 1;
        uint32_t ALERTEN : 1;
        uint32_t PECEN : 1;
        uint32_t : 8;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagI2C_CR1 tI2C_CR1;

    union tagI2C_CR2 {
      __IO uint32_t CR2;
      __IO struct {
        uint32_t SADD : 10;
        uint32_t RD_WRN : 1;
        uint32_t ADD10 : 1;
        uint32_t HEAD10R : 1;
        uint32_t START : 1;
        uint32_t STOP : 1;
        uint32_t NACK : 1;
        uint32_t NBYTES : 8;
        uint32_t RELOAD : 1;
        uint32_t AUTOEND : 1;
        uint32_t PECBYTE : 1;
        uint32_t : 5;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagI2C_CR2 tI2C_CR2;

    union tagI2C_OAR1 {
      __IO uint32_t OAR1;
      __IO struct {
        uint32_t OA1 : 10;
        uint32_t OA1MODE : 1;
        uint32_t  : 4;
        uint32_t OA1EN : 1;
        uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagI2C_OAR1 tI2C_OAR1;

    union tagI2C_OAR2 {
      __IO uint32_t OAR2;
      __IO struct {
        uint32_t : 1;
        uint32_t OA2 : 7;
        uint32_t OA2MSK : 3;
        uint32_t : 4;
        uint32_t OA2EN : 1;
        uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagI2C_OAR2 tI2C_OAR2;

    union tagI2C_TIMINGR {
      __IO uint32_t TIMINGR;
      __IO struct {
        uint32_t SCLL : 8;
        uint32_t SCLH : 8;
        uint32_t SDADEL : 4;
        uint32_t SCLDEL : 4;
        uint32_t : 4;
        uint32_t PRESC : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagI2C_TIMINGR tI2C_TIMINGR;

    union tagI2C_TIMEOUTR {
      __IO uint32_t TIMEOUTR;
      __IO struct {
        uint32_t TIMEOUTA : 12;
        uint32_t TIDLE : 1;
        uint32_t : 2;
        uint32_t TIMEOUTEN : 1;
        uint32_t TIMEOUTB : 12;
        uint32_t : 3;
        uint32_t TEXTEN : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagI2C_TIMEOUTR tI2C_TIMEOUTR;

    union tagI2C_ISR {
      __IO uint32_t ISR;
      __IO struct {
        uint32_t TXE : 1;
        uint32_t TXIS : 1;
        uint32_t RXNE : 1;
        uint32_t ADDR : 1;
        uint32_t NACKF : 1;
        uint32_t STOPF : 1;
        uint32_t TC : 1;
        uint32_t TCR : 1;
        uint32_t BERR : 1;
        uint32_t ARLO : 1;
        uint32_t OVR : 1;
        uint32_t PECERR : 1;
        uint32_t TIMEOUT : 1;
        uint32_t ALERT : 1;
        uint32_t : 1;
        uint32_t BUSY : 1;
        uint32_t DIR : 1;
        uint32_t ADDCODE : 7;
        uint32_t : 8;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagI2C_ISR tI2C_ISR;

    union tagI2C_ICR {
      __IO uint32_t ICR;
      __IO struct {
        uint32_t : 3;
        uint32_t ADDRCF : 1;
        uint32_t NACKCF : 1;
        uint32_t STOPCF : 1;
        uint32_t : 2;
        uint32_t BERRCF : 1;
        uint32_t ARLOCF : 1;
        uint32_t OVRCF : 1;
        uint32_t PECCF : 1;
        uint32_t TIMOUTCF : 1;
        uint32_t ALERTCF : 1;
        uint32_t : 18;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagI2C_ICR tI2C_ICR;

    union tagI2C_PECR {
      __IO uint32_t PECR;
      __IO struct {
        uint32_t PEC : 8;
        uint32_t : 24;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagI2C_PECR tI2C_PECR;

    union tagI2C_RXDR {
      __IO uint32_t RXDR;
      __IO struct {
        uint32_t RXDATA : 8;
        uint32_t : 24;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagI2C_RXDR tI2C_RXDR;

    union tagI2C_TXDR {
      __IO uint32_t TXDR;
      __IO struct {
        uint32_t TXDATA : 8;
        uint32_t : 24;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagI2C_TXDR tI2C_TXDR;

    // I2C class.
    class I2C : public DEVICE::device {
    public:
      I2C(const tI2CDevices &);
      I2C(const I2C &);
      ~I2C(void);

    public:
      I2C &operator=(const I2C &);

    public:
      tI2C_CR1 *getCR1(void);
      tI2C_CR2 *getCR2(void);
      tI2C_OAR1 *getOAR1(void);
      tI2C_OAR2 *getOAR2(void);
      tI2C_TIMINGR *getTIMINGR(void);
      tI2C_TIMEOUTR *getTIMEOUTR(void);
      tI2C_ISR *getISR(void);
      tI2C_ICR *getICR(void);
      tI2C_PECR *getPECR(void);
      tI2C_RXDR *getRXDR(void);
      tI2C_TXDR *getTXDR(void);

    public:
      bool init(const tI2CModes &,              \
                ...);
      bool reset(void);
      bool start(void);
      bool stop(void);
      bool nack(void);

    private:
      tI2C_CR1 *m_pCR1;
      tI2C_CR2 *m_pCR2;
      tI2C_OAR1 *m_pOAR1;
      tI2C_OAR2 *m_pOAR2;
      tI2C_TIMINGR *m_pTIMINGR;
      tI2C_TIMEOUTR *m_pTIMEOUTR;
      tI2C_ISR *m_pISR;
      tI2C_ICR *m_pICR;
      tI2C_PECR *m_pPECR;
      tI2C_RXDR *m_pRXDR;
      tI2C_TXDR *m_pTXDR;
    };

  }

#ifdef __cplusplus
}
#endif

#endif // __STM32H7XX_I2C_HPP

// end of stm32h7xx_i2c.hpp file.
