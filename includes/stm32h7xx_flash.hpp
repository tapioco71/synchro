//-*- mode: c++; indent-tabs-mode: nil; coding: utf-8; show-trailing-whitespace: t -*-
// stm32f7xx_flash.hpp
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

#ifndef __STM32H7XX_FLASH_HPP
#define __STM32H7XX_FLASH_HPP

#include <cstdint>
#include <cinttypes>

#include "utilities.hpp"
#include "queue.hpp"
#include "stm32h7xx_it.hpp"
#include "stm32h7xx.hpp"

#ifdef __cplusplus
extern "C" {
#endif

#define FLASH_BASE ((uint32_t) AHB3BUS_BASE + 0x01002000)

#define IS_FLASH_WAIT_STATE(s) ((s >= 0) &&     \
                                (s <= 15))
#define IS_FLASH_PROGRAMMING_DELAY(s) ((s >= 0) &&      \
                                       (s <= 3))

namespace FLASH {

  enum tagWaitStates {
    LATENCY_0_WS = 0b0000,
    LATENCY_1_WS = 0b0001,
    LATENCY_2_WS = 0b0010,
    LATENCY_3_WS = 0b0011,
    LATENCY_4_WS = 0b0100,
    LATENCY_5_WS = 0b0101,
    LATENCY_6_WS = 0b0110,
    LATENCY_7_WS = 0b0111,
    LATENCY_8_WS = 0b1000,
    LATENCY_9_WS = 0b1001,
    LATENCY_10_WS = 0b1010,
    LATENCY_11_WS = 0b1011,
    LATENCY_12_WS = 0b1100,
    LATENCY_13_WS = 0b1101,
    LATENCY_14_WS = 0b1110,
    LATENCY_15_WS = 0b1111
  };

  typedef enum tagWaitStates tWaitStates;

  enum tagProgrammingDelays {
    WRHIGHFREQ_DELAY_0 = 0b00,
    WRHIGHFREQ_DELAY_1 = 0b01,
    WRHIGHFREQ_DELAY_2 = 0b10,
    WRHIGHFREQ_DELAY_3 = 0b11
  };

  typedef enum tagProgrammingDelays tProgrammingDelays;

  enum tagFLASHOffsets {
    FLASH_ACR = 0x00,
    FLASH_KEYR = 0x04,
    FLASH_OPTKEYR = 0x08,
    FLASH_CR = 0x0c,
    FLASH_SR = 0x10,
    FLASH_CCR = 0x14,
    FLASH_OPTCR = 0x18,
    FLASH_OPTSR_CUR = 0x1c,
    FLASH_OPTSR_PRG = 0x20,
    FLASH_OPTCCR = 0x24,
    FLASH_PRAR_CUR = 0x28,
    FLASH_PRAR_PRG = 0x2c,
    FLASH_SCAR_CUR = 0x30,
    FLASH_SCAR_PRG = 0x34,
    FLASH_WPSN_CUR = 0x38,
    FLASH_WPSN_PRG = 0x3c,
    FLASH_BOOT_CUR = 0x40,
    FLASH_BOOT_PRG = 0x44,
    FLASH_CRCCR = 0x50,
    FLASH_CRCSADDR = 0x54,
    FLASH_CRCEADDR = 0x58,
    FLASH_CRCDATAR = 0x5c,
    FLASH_ECC_FAR = 0x60,
    FLASH_OPTSR2_CUR = 0x70,
    FLASH_OPTSR2_PRG = 0x74
  };

  // FLASH registers.
  // ACR register.
  union tagFLASH_ACR {
    __IO uint32_t ACR;
    __IO struct {
      uint32_t LATENCY : 4;
      uint32_t WRHIGHFREQ : 2;
      uint32_t : 26;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagFLASH_ACR tFLASH_ACR;

  // KEYR register.
  union tagFLASH_KEYR {
    __IO uint32_t KEYR;
    __IO uint32_t KEY : 32;
  } __attribute__ ((packed));

  typedef __IO union tagFLASH_KEYR tFLASH_KEYR;

  // OPTKEYR register.
  union tagFLASH_OPTKEYR {
    __IO uint32_t OPTKEYR;
    __IO uint32_t OPTKEY : 32;
  } __attribute__ ((packed));

  typedef __IO union tagFLASH_OPTKEYR tFLASH_OPTKEYR;

  // CR register.
  union tagFLASH_CR {
    __IO uint32_t CR;
    __IO struct {
      uint32_t LOCK : 1;
      uint32_t PG : 1;
      uint32_t SER : 1;
      uint32_t BER : 1;
      uint32_t PSIZE : 2;
      uint32_t FW : 1;
      uint32_t START : 1;
      uint32_t SNB : 3;
      uint32_t : 4;
      uint32_t CRC_EN : 1;
      uint32_t EOPIE : 1;
      uint32_t WRPERRIE : 1;
      uint32_t PGSERRIE : 1;
      uint32_t STRBERRIE : 1;
      uint32_t : 1;
      uint32_t INCERRIE : 1;
      uint32_t OPERRIE : 1;
      uint32_t RDPERRIE : 1;
      uint32_t RDSERRIE : 1;
      uint32_t SNECCERRIE : 1;
      uint32_t DBECCERRIE : 1;
      uint32_t CRCENDIE : 1;
      uint32_t CRCRDERRIE : 1;
      uint32_t : 3;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagFLASH_CR tFLASH_CR;

  // SR register.
  union tagFLASH_SR {
    __IO uint32_t SR;
    __IO struct {
      uint32_t BSY : 1;
      uint32_t WBNE : 1;
      uint32_t QW : 1;
      uint32_t CRC_BUSY : 1;
      uint32_t : 12;
      uint32_t EOP : 1;
      uint32_t WRPERR : 1;
      uint32_t RGSERR : 1;
      uint32_t STRBERR : 1;
      uint32_t : 1;
      uint32_t INCERR : 1;
      uint32_t OPERR : 1;
      uint32_t RDPERR : 1;
      uint32_t RDSERR : 1;
      uint32_t SNECCERR : 1;
      uint32_t DBECCERR : 1;
      uint32_t CRCEND : 1;
      uint32_t CRCRDERR : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagFLASH_SR tFLASH_SR;

  // CCR register.
  union tagFLASH_CCR {
    __IO uint32_t CCR;
    __IO struct {
      uint32_t : 16;
      uint32_t CLR_EOP : 1;
      uint32_t CLR_WRPERR : 1;
      uint32_t CLR_PGSERR : 1;
      uint32_t CLR_STRBERR : 1;
      uint32_t : 1;
      uint32_t CLR_INCERR : 1;
      uint32_t CLR_OPERR : 1;
      uint32_t CLR_RDPERR : 1;
      uint32_t CLR_RDSERR : 1;
      uint32_t CLR_SNECCERR : 1;
      uint32_t CLR_DBECCERR : 1;
      uint32_t CLR_CRCEND : 1;
      uint32_t CLR_CRCRDERR : 1;
      uint32_t : 3;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagFLASH_CCR tFLASH_CCR;

  // OPTCR register.
  union tagFLASH_OPTCR {
    __IO uint32_t OPTCR;
    __IO struct {
      uint32_t OPTLOCK : 1;
      uint32_t OPTSTART : 1;
      uint32_t : 28;
      uint32_t OPTCHANGEERRIE : 1;
      uint32_t : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagFLASH_OPTCR tFLASH_OPTCR;

  // OPTSR_CUR register.
  union tagFLASH_OPTSR_CUR {
    __IO uint32_t OPTSR_CUR;
    __IO struct {
      uint32_t OPT_BUSY : 1;
      uint32_t : 1;
      uint32_t BOR_LEV : 2;
      uint32_t IWDG1_SW : 1;
      uint32_t : 1;
      uint32_t NRST_STOP_D1 : 1;
      uint32_t NRST_STDY_D1 : 1;
      uint32_t RDP : 8;
      uint32_t : 1;
      uint32_t IWDG_FZ_STOP : 1;
      uint32_t IWDG_FZ_SDBY : 1;
      uint32_t ST_RAM_SIZE : 2;
      uint32_t SECURITY : 1;
      uint32_t : 7;
      uint32_t IO_HSLV : 1;
      uint32_t OPTCHANGEERR : 1;
      uint32_t : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagFLASH_OPTSR_CUR tFLASH_OPTSR_CUR;

  union tagFLASH_OPTSR_PRG {
    __IO uint32_t OPTSR_PRG;
    __IO struct {
      uint32_t : 2;
      uint32_t BOR_LEV : 2;
      uint32_t IWDG1_SW : 1;
      uint32_t : 1;
      uint32_t NRST_STOP_D1 : 1;
      uint32_t NRST_STDY_D1 : 1;
      uint32_t RDP : 8;
      uint32_t : 1;
      uint32_t IWDG_FZ_STOP : 1;
      uint32_t IWDG_FZ_SDBY : 1;
      uint32_t ST_RAM_SIZE : 2;
      uint32_t SECURITY : 1;
      uint32_t : 7;
      uint32_t IO_HSLV : 1;
      uint32_t : 2;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagFLASH_OPTSR_PRG tFLASH_OPTSR_PRG;

  union tagFLASH_OPTCCR {
    __IO uint32_t OPTCCR;
    __IO struct {
      uint32_t : 30;
      uint32_t CLR_OPTCHANGEERR : 1;
      uint32_t : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagFLASH_OPTCCR tFLASH_OPTCCR;

  union tagFLASH_PRAR_CUR {
    __IO uint32_t PRAR_CUR;
    __IO struct {
      uint32_t PROT_AREA_START : 12;
      uint32_t : 4;
      uint32_t PROT_AREA_END : 12;
      uint32_t : 3;
      uint32_t DMEP : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagFLASH_PRAR_CUR tFLASH_PRAR_CUR;

  union tagFLASH_PRAR_PRG {
    __IO uint32_t PRAR_PRG;
    __IO struct {
      uint32_t PROT_AREA_START : 12;
      uint32_t : 4;
      uint32_t PROT_AREA_END : 12;
      uint32_t : 3;
      uint32_t DMEP : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagFLASH_PRAR_PRG tFLASH_PRAR_PRG;

  union tagFLASH_SCAR_CUR {
    __IO uint32_t SCAR_CUR;
    __IO struct {
      uint32_t SEC_AREA_START : 12;
      uint32_t : 4;
      uint32_t SEC_AREA_END : 12;
      uint32_t : 3;
      uint32_t DMES : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagFLASH_SCAR_CUR tFLASH_SCAR_CUR;

  union tagFLASH_SCAR_PRG {
    __IO uint32_t SCAR_PRG;
    __IO struct {
      uint32_t SEC_AREA_START : 12;
      uint32_t : 4;
      uint32_t PROT_AREA_END : 12;
      uint32_t : 3;
      uint32_t DMES : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagFLASH_SCAR_PRG tFLASH_SCAR_PRG;

  union tagFLASH_WPSN_CUR {
    __IO uint32_t WPSN_CUR;
    __IO struct {
      uint32_t WRPS : 8;
      uint32_t : 24;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagFLASH_WPSN_CUR tFLASH_WPSN_CUR;

  union tagFLASH_WPSN_PRG {
    __IO uint32_t WPSN_PRG;
    __IO struct {
      uint32_t WRPS : 8;
      uint32_t : 24;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagFLASH_WPSN_PRG tFLASH_WPSN_PRG;

  union tagFLASH_BOOT_CUR {
    __IO uint32_t BOOT_CUR;
    __IO struct {
      uint32_t BOOT_CM_ADD0 : 16;
      uint32_t BOOT_CM_ADD1 : 16;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagFLASH_BOOT_CUR tFLASH_BOOT_CUR;

  union tagFLASH_BOOT_PRG {
    __IO uint32_t BOOT_PRG;
    __IO struct {
      uint32_t BOOT_CM_ADD0 : 16;
      uint32_t BOOT_CM_ADD1 : 16;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagFLASH_BOOT_PRG tFLASH_BOOT_PRG;

  union tagFLASH_CRCCR {
    __IO uint32_t CRCCR;
    __IO struct {
      uint32_t CRC_SECT : 3;
      uint32_t : 5;
      uint32_t CRC_BY_SECT : 1;
      uint32_t ADD_SECT : 1;
      uint32_t CLEAN_SECT : 1;
      uint32_t : 5;
      uint32_t START_CRC : 1;
      uint32_t CLEAN_CRC : 1;
      uint32_t : 2;
      uint32_t CRC_BURST : 2;
      uint32_t ALL_BANK : 1;
      uint32_t : 9;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagFLASH_CRCCR tFLASH_CRCCR;

  union tagFLASH_CRCSADDR {
    __IO uint32_t CRCSADDR;
    __IO struct {
      uint32_t : 2;
      uint32_t CRC_START_ADDR : 18;
      uint32_t : 12;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagFLASH_CRCSADDR tFLASH_CRCSADDR;

  union tagFLASH_CRCEADDR {
    __IO uint32_t CRCEADDR;
    __IO struct {
      uint32_t : 2;
      uint32_t CRC_END_ADDR : 18;
      uint32_t : 12;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagFLASH_CRCEADDR tFLASH_CRCEADDR;

  union tagFLASH_CRCDATAR {
    __IO uint32_t CRCDATAR;
    __IO uint32_t CRC_DATA : 32;
  } __attribute__ ((packed));

  typedef __IO union tagFLASH_CRCDATAR tFLASH_CRCDATAR;

  union tagFLASH_ECC_FAR {
    __IO uint32_t ECC_FAR;
    __IO uint32_t FAIL_ECC_ADDR : 32;
  } __attribute__ ((packed));

  typedef __IO union tagFLASH_ECC_FAR tFLASH_ECC_FAR;

  union tagFLASH_OPTSR2_CUR {
    __IO uint32_t OPTSR2_CUR;
    __IO struct {
      uint32_t TCM_AXI_SHARED : 2;
      uint32_t CPUFREQ_BOOST : 1;
      uint32_t : 29;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagFLASH_OPTSR2_CUR tFLASH_OPTSR2_CUR;

  union tagFLASH_OPTSR2_PRG {
    __IO uint32_t OPTSR2_PRG;
    __IO struct {
      uint32_t TCM_AXI_SHARED : 2;
      uint32_t CPUFREQ_BOOST : 1;
      uint32_t : 29;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagFLASH_OPTSR2_PRG tFLASH_OPTSR2_PRG;

  // FLASH device class.
  class FLASH : public DEVICE::device
  {
  public:
    FLASH(const uint32_t &nBase = 0);
    FLASH(const FLASH &);
    ~FLASH();

  public:
    FLASH &operator=(const FLASH &);

  public:
    tFLASH_ACR *getACR(void);
    tFLASH_KEYR *getKEYR(void);
    tFLASH_OPTKEYR *getOPTKEYR(void);
    tFLASH_CR *getCR(void);
    tFLASH_SR *getSR(void);
    tFLASH_CCR *getCCR(void);
    tFLASH_OPTCR *getOPTCR(void);
    tFLASH_OPTSR_CUR *getOPTSR_CUR(void);
    tFLASH_OPTSR_PRG *getOPTSR_PRG(void);
    tFLASH_OPTCCR *getOPTCCR(void);
    tFLASH_PRAR_CUR *getPRAR_CUR(void);
    tFLASH_PRAR_PRG *getPRAR_PRG(void);
    tFLASH_SCAR_CUR *getSCAR_CUR(void);
    tFLASH_SCAR_PRG *getSCAR_PRG(void);
    tFLASH_WPSN_CUR *getWPSN_CUR(void);
    tFLASH_WPSN_PRG *getWPSN_PRG(void);
    tFLASH_BOOT_CUR *getBOOT_CUR(void);
    tFLASH_BOOT_PRG *getBOOT_PRG(void);
    tFLASH_CRCCR *getCRCCR(void);
    tFLASH_CRCSADDR *getCRCSADDR(void);
    tFLASH_CRCEADDR *getCRCEADDR(void);
    tFLASH_CRCDATAR *getCRCDATAR(void);
    tFLASH_ECC_FAR *getECC_FAR(void);
    tFLASH_OPTSR2_CUR *getOPTSR2_CUR(void);
    tFLASH_OPTSR2_PRG *getOPTSR2_PRG(void);
    bool init(void);
    bool deInit(void);
    bool setConfig(const tWaitStates &, \
                   const tProgrammingDelays &);
    bool setWaitStates(const tWaitStates &);
    bool setProgrammingDelay(const tProgrammingDelays &);
    bool setCPUBoostMode(const tFunctionalState &);

  private:
    tFLASH_ACR *m_pACR;
    tFLASH_KEYR *m_pKEYR;
    tFLASH_OPTKEYR *m_pOPTKEYR;
    tFLASH_CR *m_pCR;
    tFLASH_SR *m_pSR;
    tFLASH_CCR *m_pCCR;
    tFLASH_OPTCR *m_pOPTCR;
    tFLASH_OPTSR_CUR *m_pOPTSR_CUR;
    tFLASH_OPTSR_PRG *m_pOPTSR_PRG;
    tFLASH_OPTCCR *m_pOPTCCR;
    tFLASH_PRAR_CUR *m_pPRAR_CUR;
    tFLASH_PRAR_PRG *m_pPRAR_PRG;
    tFLASH_SCAR_CUR *m_pSCAR_CUR;
    tFLASH_SCAR_PRG *m_pSCAR_PRG;
    tFLASH_WPSN_CUR *m_pWPSN_CUR;
    tFLASH_WPSN_PRG *m_pWPSN_PRG;
    tFLASH_BOOT_CUR *m_pBOOT_CUR;
    tFLASH_BOOT_PRG *m_pBOOT_PRG;
    tFLASH_CRCCR *m_pCRCCR;
    tFLASH_CRCSADDR *m_pCRCSADDR;
    tFLASH_CRCEADDR *m_pCRCEADDR;
    tFLASH_CRCDATAR *m_pCRCDATAR;
    tFLASH_ECC_FAR *m_pECC_FAR;
    tFLASH_OPTSR2_CUR *m_pOPTSR2_CUR;
    tFLASH_OPTSR2_PRG *m_pOPTSR2_PRG;
  };

}

#ifdef __cplusplus
}
#endif

#endif // __STM32H7XX_FLASH_HPP

// end of stm32h7xx_flash.hpp file.
