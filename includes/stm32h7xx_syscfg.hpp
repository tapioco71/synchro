//-*- mode: c++; indent-tabs-mode: nil; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_syscfg.hpp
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

#ifndef __STM32H7XX_SYSCFG_HPP
#define __STM32H7XX_SYSCFG_HPP

#include <cstdint>
#include <cinttypes>
#include <ctime>

#include "utilities.hpp"
#include "queue.hpp"
#include "error.hpp"
#include "stm32h7xx.hpp"
#include "core_cm7.hpp"
#include "stm32h7xx_it.hpp"

#define SYSCFG_BASE ((uint32_t) (APB4BUS_BASE + 0x00000400))

#ifdef __cplusplus
extern "C" {
#endif

  namespace SYSCFG {

    //
    // SYSCFG Peripheral.
    //

    enum tagSYSCFGRegistersOffsets {
      SYSCFG_PMCR = 0x004,
      SYSCFG_EXTICR1 = 0x008,
      SYSCFG_EXTICR2 = 0x00c,
      SYSCFG_EXTICR3 = 0x010,
      SYSCFG_EXTICR4 = 0x014,
      SYSCFG_CFGR = 0x018,
      SYSCFG_CCCSR = 0x020,
      SYSCFG_CCVR = 0x024,
      SYSCFG_CCCR = 0x028,
      SYSCFG_ADC2ALT = 0x030,
      SYSCFG_PKGR = 0x124,
      SYSCFG_UR0 = 0x300,
      SYSCFG_UR2 = 0x308,
      SYSCFG_UR3 = 0x30c,
      SYSCFG_UR4 = 0x310,
      SYSCFG_UR5 = 0x314,
      SYSCFG_UR6 = 0x318,
      SYSCFG_UR7 = 0x31c,
      SYSCFG_UR11 = 0x32c,
      SYSCFG_UR12 = 0x330,
      SYSCFG_UR13 = 0x334,
      SYSCFG_UR14 = 0x338,
      SYSCFG_UR15 = 0x33c,
      SYSCFG_UR16 = 0x340,
      SYSCFG_UR17 = 0x344,
      SYSCFG_UR18 = 0x348
    };

    // PMCR register.
    union tagSYSCFG_PMCR {
      __IO uint32_t PMCR;
      __IO struct {
	uint32_t I2C1FMP : 1;
	uint32_t I2C2FMP : 1;
	uint32_t I2C3FMP : 1;
	uint32_t I2C4FMP : 1;
	uint32_t PB6FMP : 1;
	uint32_t PB7FMP : 1;
	uint32_t PB8FMP : 1;
	uint32_t PB9FMP : 1;
	uint32_t BOOSTE : 1;
	uint32_t BOOSTVDDSEL : 1;
	uint32_t I2C5FMP : 1;
	uint32_t : 10;
	uint32_t EPIS : 3;
	uint32_t PA0SO : 1;
	uint32_t PA1SO : 1;
	uint32_t PC2SO : 1;
	uint32_t PC3SO : 1;
	uint32_t : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSYSFCG_PMCR tSYSCFG_PMCR;

    // EXTICR registers
    union tagSYSCFG_EXTICR {
      __IO uint32_t EXTICR;
      __IO struct {
	uint32_t EXTI0 : 4;
	uint32_t EXTI1 : 4;
	uint32_t EXTI2 : 4;
	uint32_t EXTI3 : 4;
	uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSYSCFG_EXTICR tSYSCFG_EXTICR;

    // CFGR register.
    union tagSYSCFG_CFGR {
      __IO uint32_t CFGR;
      __IO struct {
	uint32_t : 2;
	uint32_t PVDL : 1;
	uint32_t FLASHL : 1;
	uint32_t : 2;
	uint32_t CM7L : 1;
	uint32_t BKPRAML : 1;
	uint32_t : 1;
	uint32_t SRAM4L : 1;
	uint32_t : 1;
	uint32_t SRAM2L : 1;
	uint32_t SRAM1L : 1;
	uint32_t DTCML : 1;
	uint32_t ITCML : 1;
	uint32_t AXIRAML : 1;
	uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSYSCFG_CFGR tSYSCFG_CFGR;

    // CCCSR register.
    union tagSYSCFG_CCCSR {
      __IO uint32_t CCCSR;
      __IO struct {
	uint32_t EN : 1;
	uint32_t CS : 1;
	uint32_t : 6;
	uint32_t READY : 1;
	uint32_t : 7;
	uint32_t HSLV : 1;
	uint32_t : 15;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSYSCFG_CCCSR tSYSCFG_CCCSR;

    // CCVR register.
    union tagSYSCFG_CCVR {
      __IO uint32_t CCVR;
      __IO struct {
	uint32_t NCV : 4;
	uint32_t PCV : 4;
	uint32_t : 24;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSYSCFG_CCVR tSYSCFG_CCVR;

    // CCCR register.
    union tagSYSCFG_CCCR {
      __IO uint32_t CCCR;
      __IO struct {
	uint32_t NCC : 4;
	uint32_t PCC : 4;
	uint32_t : 24;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSYSCFG_CCCR tSYSCFG_CCCR;

    // ADC2ALT register.
    union tagSYSCFG_ADC2ALT {
      __IO uint32_t ADC2ALT;
      __IO struct {
	uint32_t ADC2_ROUT0 : 1;
	uint32_t ADC2_ROUT1 : 1;
	uint32_t : 30;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSYSCFG_ADC2ALT tSYSCFG_ADC2ALT;

    // PKGR register.
    union tagSYSCFG_PKGR {
      __IO uint32_t PKGR;
      __IO struct {
	uint32_t PKG : 4;
	uint32_t : 28;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSYSCFG_PKGR tSYSCFG_PKGR;

    // UR0 register.
    union tagSYSCFG_UR0 {
      __IO uint32_t UR0;
      __IO struct {
	uint32_t : 16;
	uint32_t RDP : 8;
	uint32_t : 8;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSYSCFG_UR0 tSYSCFG_UR0;

    // UR2 register.
    union tagSYSCFG_UR2 {
      __IO uint32_t UR2;
      __IO struct {
	uint32_t BORH : 2;
	uint32_t : 14;
	uint32_t BOOT_ADD0 : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSYSCFG_UR2 tSYSCFG_UR2;

    // UR3 register.
    union tagSYSCFG_UR3 {
      __IO uint32_t UR3;
      __IO struct {
	uint32_t BOOT_ADD1 : 16;
	uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSYSCFG_UR3 tSYSCFG_UR3;

    // UR4 register.
    union tagSYSCFG_UR4 {
      __IO uint32_t UR4;
      __IO struct {
	uint32_t : 16;
	uint32_t MEPAD_1 : 1;
	uint32_t : 15;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSYSCFG_UR4 tSYSCFG_UR4;

    // UR5 register.
    union tagSYSCFG_UR5 {
      __IO uint32_t UR5;
      __IO struct {
	uint32_t MESAD_1 : 1;
	uint32_t : 15;
	uint32_t WRPN_1 : 8;
	uint32_t : 8;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSYSCFG_UR5 tSYSCFG_UR5;

    // UR6 register.
    union tagSYSCFG_UR6 {
      __IO uint32_t UR6;
      __IO struct {
	uint32_t PA_BEG : 12;
	uint32_t : 4;
	uint32_t PA_END : 12;
	uint32_t : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSYSCFG_UR6 tSYSCFG_UR6;

    // UR7 register.
    union tagSYSCFG_UR7 {
      __IO uint32_t UR7;
      __IO struct {
	uint32_t SA_BEG : 12;
	uint32_t : 4;
	uint32_t SA_END : 12;
	uint32_t : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSYSCFG_UR7 tSYSCFG_UR7;

    // UR11 register.
    union tagSYSCFG_UR11 {
      __IO uint32_t UR11;
      __IO struct {
	uint32_t : 16;
	uint32_t IWDG1M : 1;
	uint32_t : 15;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSYSCFG_UR11 tSYSCFG_UR11;

    // UR12 register.
    union tagSYSCFG_UR12 {
      __IO uint32_t UR12;
      __IO struct {
	uint32_t : 16;
	uint32_t SECURE : 1;
	uint32_t : 15;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSYSCFG_UR12 tSYSCFG_UR12;

    // UR13 register.
    union tagSYSCFG_UR13 {
      __IO uint32_t UR13;
      __IO struct {
	uint32_t SDRS : 2 ;
	uint32_t : 14;
	uint32_t D1SBRST : 1;
	uint32_t : 15;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSYSCFG_UR13 tSYSCFG_UR13;

    // UR14 register.
    union tagSYSCFG_UR14 {
      __IO uint32_t UR14;
      __IO struct {
	uint32_t D1STPRST : 1;
	uint32_t : 31;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSYSCFG_UR14 tSYSCFG_UR14;

    // UR15 register.
    union tagSYSCFG_UR15 {
      __IO uint32_t UR15;
      __IO struct {
	uint32_t : 16;
	uint32_t FZIWDGSTB : 1;
	uint32_t : 15;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSYSCFG_UR15 tSYSCFG_UR15;

    // UR16 register.
    union tagSYSCFG_UR16 {
      __IO uint32_t UR16;
      __IO struct {
	uint32_t FZIWDGSTP : 1;
	uint32_t : 15;
	uint32_t PKP : 1;
	uint32_t : 15;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSYSCFG_UR16 tSYSCFG_UR16;

    // UR17 register.
    union tagSYSCFG_UR17 {
      __IO uint32_t UR17;
      __IO struct {
	uint32_t IO_HSLV : 1;
	uint32_t : 15;
	uint32_t TCM_AXI_SHARED_CFG : 2;
	uint32_t : 14;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSYSCFG_UR17 tSYSCFG_UR17;

    // UR18 register.
    union tagSYSCFG_UR18 {
      __IO uint32_t UR18;
      __IO struct {
	uint32_t CPU_FREQ_BOOST : 1;
	uint32_t : 31;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagSYSCFG_UR18 tSYSCFG_UR18;

    // SYSCFG class
    class SYSCFG : public DEVICE::device
    {
    public:
      SYSCFG(const uint32_t &nBase = 0);
      SYSCFG(const SYSCFG &);
      ~SYSCFG();

    public:
      SYSCFG &operator=(const SYSCFG &);

    public:
      tSYSCFG_PMCR *getPMCR(void);
      tSYSCFG_EXTICR *getEXTICR(const size_t &);
      tSYSCFG_CFGR *getCFGR(void);
      tSYSCFG_CCCSR *getCCCSR(void);
      tSYSCFG_CCVR *getCCVR(void);
      tSYSCFG_CCCR *getCCCR(void);
      tSYSCFG_ADC2ALT *getADC2ALT(void);
      tSYSCFG_PKGR *getPKGR(void);
      tSYSCFG_UR0 *getUR0(void);
      tSYSCFG_UR2 *getUR2(void);
      tSYSCFG_UR3 *getUR3(void);
      tSYSCFG_UR4 *getUR4(void);
      tSYSCFG_UR5 *getUR5(void);
      tSYSCFG_UR6 *getUR6(void);
      tSYSCFG_UR7 *getUR7(void);
      tSYSCFG_UR11 *getUR11(void);
      tSYSCFG_UR12 *getUR12(void);
      tSYSCFG_UR13 *getUR13(void);
      tSYSCFG_UR14 *getUR14(void);
      tSYSCFG_UR15 *getUR15(void);
      tSYSCFG_UR16 *getUR16(void);
      tSYSCFG_UR17 *getUR17(void);
      tSYSCFG_UR18 *getUR18(void);

      // Function used to set the PWR configuration to the enable state
      bool init(void);

      // Function used to set the PWR configuration to the default reset state
      bool deInit(void);
      bool isCPUFrequencyBoostEnabled(void);

    private:
      tSYSCFG_PMCR *m_pPMCR;
      tSYSCFG_EXTICR *m_pEXTICR[ 4 ];
      tSYSCFG_CFGR *m_pCFGR;
      tSYSCFG_CCCSR *m_pCCCSR;
      tSYSCFG_CCVR *m_pCCVR;
      tSYSCFG_CCCR *m_pCCCR;
      tSYSCFG_ADC2ALT *m_pADC2ALT;
      tSYSCFG_PKGR *m_pPKGR;
      tSYSCFG_UR0 *m_pUR0;
      tSYSCFG_UR2 *m_pUR2;
      tSYSCFG_UR3 *m_pUR3;
      tSYSCFG_UR4 *m_pUR4;
      tSYSCFG_UR5 *m_pUR5;
      tSYSCFG_UR6 *m_pUR6;
      tSYSCFG_UR7 *m_pUR7;
      tSYSCFG_UR11 *m_pUR11;
      tSYSCFG_UR12 *m_pUR12;
      tSYSCFG_UR13 *m_pUR13;
      tSYSCFG_UR14 *m_pUR14;
      tSYSCFG_UR15 *m_pUR15;
      tSYSCFG_UR16 *m_pUR16;
      tSYSCFG_UR17 *m_pUR17;
      tSYSCFG_UR18 *m_pUR18;
    };

  }

#ifdef __cplusplus
}
#endif

#endif // __STM32H7XX_SYSCFG_HPP

// end of stm32h7xx_syscfg.hpp file.
