//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_pwr.hpp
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

#ifndef __STM32H7XX_PWR_HPP
#define __STM32H7XX_PWR_HPP

#include <cstdarg>
#include <cstdint>
#include <cinttypes>

#include "utilities.hpp"
#include "queue.hpp"
#include "error.hpp"
#include "stm32h7xx.hpp"
#include "core_cm7.hpp"
#include "stm32h7xx_it.hpp"
#include "stm32h7xx_rcc.hpp"

#define PWR_BASE ((uint32_t) (AHB4BUS_BASE + 0x00004800))

#define IS_PWR_STOP_MODE_VOLTAGE_SCALING_SELECTION(s) ((s == SVOS_RESERVED) || \
                                                       (s == SVOS_SCALE_5) || \
                                                       (s == SVOS_SCALE_4) || \
                                                       (s == SVOS_SCALE_3))
#define IS_PWR_PERFORMANCE_MODE_VOLTAGE_SCALING_SELECTION(s) ((s == VOS_SCALE_0) || \
                                                              (s == VOS_SCALE_3) || \
                                                              (s == VOS_SCALE_2) || \
                                                              (s == VOS_SCALE_1))

#ifdef __cplusplus
extern "C" {
#endif

  namespace PWR {

    enum tagVoltageDetectorLevels {
      PLS_1_95_V = 0b000,
      PLS_2_10_V = 0b001,
      PLS_2_25_V = 0b010,
      PLS_2_40_V = 0b011,
      PLS_2_55_V = 0b100,
      PLS_2_70_V = 0b101,
      PLS_2_85_V = 0b110,
      PLS_VREFINT = 0b111
    };

    typedef enum tagVoltageDetectorLevels tVoltageDetectorLevels;

    enum tagSystemStopModeVoltageScalingSelections {
      SVOS_RESERVED = 0b00,
      SVOS_SCALE_5 = 0b01,
      SVOS_SCALE_4 = 0b10,
      SVOS_SCALE_3 = 0b11
    };

    typedef enum tagSystemStopModeVoltageScalingSelections tSystemStopModeVoltageScalingSelections;

    enum tagAnalogVoltagDetectorLevels {
      ALS_1_7_V = 0b00,
      ALS_2_1_V,
      ALS_2_5_V,
      ALS_2_8_V
    };

    typedef enum tagAnalogVoltagDetectorLevels tAnalogVoltagDetectorLevels;

    enum tagPerformanceModeVoltageScalingSelections {
      PWR_VOS_SCALE_0 = 0b00,
      PWR_VOS_SCALE_3 = 0b01,
      PWR_VOS_SCALE_2 = 0b10,
      PWR_VOS_SCALE_1 = 0b11
    };

    typedef enum tagPerformanceModeVoltageScalingSelections tPerformanceModeVoltageScalingSelections;

    enum tagStepDownVoltageLevels {
      PWR_SDLEVEL_RESET = 0b00,
      PWR_SDLEVEL_1_8_V = 0b01,
      PWR_SDLEVEL_2_5_V_1 = 0b10,
      PWR_SDLEVEL_2_5_V_2 = 0b11
    };

    typedef enum tagStepDownVoltageLevels tStepDownVoltageLevels;

    enum tagSupplyConfigurations {
      PWR_DEFAULT_CONFIGURATION_SUPPLY = 0,
      PWR_LDO_SUPPLY,
      PWR_DIRECT_SMPS_SUPPLY,
      PWR_SMPS_LDO_SUPPLY,
      PWR_SMPS_EXTERNAL_LDO_SUPPLY,
      PWR_EXTERNAL_SMPS_EXTERNAL_LDO_SUPPLY,
      PWR_LDO_BYPASS
    };

    typedef enum tagSupplyConfigurations tSupplyConfigurations;

    // PWR registers offsets.
    enum tagPWRRegistersOffsets {
      PWR_CR1  = 0x00,
      PWR_CSR1 = 0x04,
      PWR_CR2  = 0x08,
      PWR_CR3 = 0x0c,
      PWR_CPUCR = 0x10,
      PWR_D3CR = 0x18,
      PWR_WKUPCR = 0x20,
      PWR_WKUPFR = 0x24,
      PWR_WKUPEPR = 0x28
    };

    // CR1 register.
    union tagPWR_CR1 {
      __IO uint32_t CR1;
      struct {
        __IO uint32_t LPDS : 1;
        __IO uint32_t : 3;
        __IO uint32_t PVDE : 1;
        __IO uint32_t PLS : 3;
        __IO uint32_t DBP : 1;
        __IO uint32_t FLPS : 1;
        __IO uint32_t : 4;
        __IO uint32_t SVOS : 2;
        __IO uint32_t AVDEN : 1;
        __IO uint32_t ALS : 2;
        __IO uint32_t : 13;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagPWR_CR1 tPWR_CR1;

    // CSR1 register.
    union tagPWR_CSR1 {
      __IO uint32_t CSR1;
      struct {
        __IO uint32_t : 4;
        __IO uint32_t PVDO : 1;
        __IO uint32_t : 8;
        __IO uint32_t ACTVOSRDY : 1;
        __IO uint32_t ACTVOS : 2;
        __IO uint32_t AVDO : 1;
        __IO uint32_t : 15;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagPWR_CSR1 tPWR_CSR1;

    // CR2 register.
    union tagPWR_CR2 {
      __IO uint32_t CR2;
      struct {
        __IO uint32_t BREN : 1;
        __IO uint32_t : 3;
        __IO uint32_t MONEN : 1;
        __IO uint32_t : 11;
        __IO uint32_t BRRDY : 1;
        __IO uint32_t : 3;
        __IO uint32_t VBATL : 1;
        __IO uint32_t VBATH : 1;
        __IO uint32_t TEMPL : 1;
        __IO uint32_t TEMPH : 1;
        __IO uint32_t : 8;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagPWR_CR2 tPWR_CR2;

    // CR3 register.
    union tagPWR_CR3 {
      __IO uint32_t CR3;
      __IO struct {
        uint32_t BYPASS : 1;
        uint32_t LDOEN : 1;
        uint32_t SDEN : 1;
        uint32_t SDEXTHP : 1;
        uint32_t SDLEVEL : 2;
        uint32_t : 2;
        uint32_t VBE : 1;
        uint32_t VBRS : 1;
        uint32_t : 6;
        uint32_t SDEXTRDY : 1;
        uint32_t : 7;
        uint32_t USB33DEN : 1;
        uint32_t USBREGEN : 1;
        uint32_t USB33RDY : 1;
        uint32_t : 5;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagPWR_CR3 tPWR_CR3;

    // CPUCR register.
    union tagPWR_CPUCR {
      __IO uint32_t CPUCR;
      __IO struct {
        uint32_t PDDS_D1 : 1;
        uint32_t PDDS_D2 : 1;
        uint32_t PDDS_D3 : 1;
        uint32_t : 2;
        uint32_t STOPF : 1;
        uint32_t SBF : 1;
        uint32_t SBF_D1 : 1;
        uint32_t SBF_D2 : 1;
        uint32_t CSSF : 1;
        uint32_t : 1;
        uint32_t RUN_D3 : 1;
        uint32_t : 20;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagPWR_CPUCR tPWR_CPUCR;

    // D3CR register.
    union tagPWR_D3CR {
      __IO uint32_t D3CR;
      __IO struct {
        uint32_t : 13;
        uint32_t VOSRDY : 1;
        uint32_t VOS : 2;
        uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagPWR_D3CR tPWR_D3CR;

    // WKUPCR register.
    union tagPWR_WKUPCR {
      __IO uint32_t WKUPCR;
      __IO struct {
        uint32_t WKUPC1 : 1;
        uint32_t WKUPC2 : 1;
        uint32_t : 1;
        uint32_t WKUPC4 : 1;
        uint32_t : 1;
        uint32_t WKUPC6 : 1;
        uint32_t : 26;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagPWR_WKUPCR tPWR_WKUPCR;

    // WKUPFR register.
    union tagPWR_WKUPFR {
      __IO uint32_t WKUPFR;
      __IO struct {
        uint32_t WKUPF1 : 1;
        uint32_t WKUPF2 : 1;
        uint32_t : 1;
        uint32_t WKUPF4 : 1;
        uint32_t : 1;
        uint32_t WKUPF6 : 1;
        uint32_t : 26;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagPWR_WKUPFR tPWR_WKUPFR;

    // WKUPEPR register.
    union tagPWR_WKUPEPR {
      __IO uint32_t WKUPEPR;
      __IO struct {
        uint32_t WKUPEN1 : 1;
        uint32_t WKUPEN2 : 1;
        uint32_t : 1;
        uint32_t WKUPEN4 : 1;
        uint32_t : 1;
        uint32_t WKUPEN6 : 1;
        uint32_t : 2;
        uint32_t WKUPP1 : 1;
        uint32_t WKUPP2 : 1;
        uint32_t : 1;
        uint32_t WKUPP4 : 1;
        uint32_t : 1;
        uint32_t WKUPP6 : 1;
        uint32_t : 2;
        uint32_t WKUPPUPD1 : 2;
        uint32_t WKUPPUPD2 : 2;
        uint32_t : 2;
        uint32_t WKUPPUPD4 : 2;
        uint32_t : 2;
        uint32_t WKUPPUPD6 : 2;
        uint32_t : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagPWR_WKUPEPR tPWR_WKUPEPR;

    //
    // PWR class.
    //
    class PWR : public DEVICE::device
    {
    public:
      PWR(const uint32_t & = 0);
      PWR(const PWR &);
      ~PWR();

    public:
      PWR &operator=(const PWR &);

    public:
      tPWR_CR1 *getCR1(void);
      tPWR_CSR1 *getCSR1(void);
      tPWR_CR2 *getCR2(void);
      tPWR_CR3 *getCR3(void);
      tPWR_CPUCR *getCPUCR(void);
      tPWR_D3CR *getD3CR(void);
      tPWR_WKUPCR *getWKUPCR(void);
      tPWR_WKUPFR *getWKUPFR(void);
      tPWR_WKUPEPR *getWKUPEPR(void);

      // Function used to set the PWR configuration to the enable state
      bool init(void);

      // Function used to set the PWR configuration to the default reset state
      bool deInit(void);
      bool setLowDropOutRegulatorState(const tFunctionalState &);
      bool setStepDownConverterState(const tFunctionalState &);
      bool setStepDownConverterVoltage(const tStepDownVoltageLevels &);
      bool setStopModeVoltageScaling(const tSystemStopModeVoltageScalingSelections &);
      bool setPerformanceModeVoltageScaling(const tPerformanceModeVoltageScalingSelections &);
      bool setSupplyConfiguration(const tSupplyConfigurations &, ...);
      bool areVoltagesReady(void);
      bool isVcoreVoltageReady(void);
      bool isVOSApplied(void);
      bool isUSB33SupplyReady(void);
      bool setBackupDomainAccessState(const tFunctionalState &);
      bool setUSBRegulatorState(const tFunctionalState &);
      bool setUSBVoltageDetectorState(const tFunctionalState &s);

    private:
      tPWR_CR1 *m_pCR1;
      tPWR_CSR1 *m_pCSR1;
      tPWR_CR2 *m_pCR2;
      tPWR_CR3 *m_pCR3;
      tPWR_CPUCR *m_pCPUCR;
      tPWR_D3CR *m_pD3CR;
      tPWR_WKUPCR *m_pWKUPCR;
      tPWR_WKUPFR *m_pWKUPFR;
      tPWR_WKUPEPR *m_pWKUPEPR;
    };

  }

#ifdef __cplusplus
}
#endif

#endif // __STM32H7XX_PWR_HPP

// end of stm32h7xx_pwr.hpp file.
