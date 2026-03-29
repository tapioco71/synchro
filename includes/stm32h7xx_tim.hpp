//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_tim.hpp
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

#ifndef __STM32H7XX_TIM_HPP
#define __STM32H7XX_TIM_HPP

#include <cstdint>
#include <cinttypes>
#include <ctime>
#include <list>

#include "utilities.hpp"
#include "queue.hpp"
#include "log.hpp"
#include "error.hpp"
#include "stm32h7xx.hpp"
#include "core_cm7.hpp"
#include "stm32h7xx_it.hpp"

// APB1 timers.
#define TIM2_BASE ((uint32_t) (APB1BUS_BASE + 0x00000000))
#define TIM3_BASE ((uint32_t) (APB1BUS_BASE + 0x00000400))
#define TIM4_BASE ((uint32_t) (APB1BUS_BASE + 0x00000800))
#define TIM5_BASE ((uint32_t) (APB1BUS_BASE + 0x00000c00))
#define TIM6_BASE ((uint32_t) (APB1BUS_BASE + 0x00001000))
#define TIM7_BASE ((uint32_t) (APB1BUS_BASE + 0x00001400))
#define TIM12_BASE ((uint32_t) (APB1BUS_BASE + 0x00001800))
#define TIM13_BASE ((uint32_t) (APB1BUS_BASE + 0x00001c00))
#define TIM14_BASE ((uint32_t) (APB1BUS_BASE + 0x00002000))
#define TIM23_BASE ((uint32_t) (APB1BUS_BASE + 0x0000e000))
#define TIM24_BASE ((uint32_t) (APB1BUS_BASE + 0x0000e400))

// APB2 timers.
#define TIM1_BASE ((uint32_t) (APB2BUS_BASE + 0x00000000))
#define TIM8_BASE ((uint32_t) (APB2BUS_BASE + 0x00000400))
#define TIM15_BASE ((uint32_t) (APB2BUS_BASE + 0x00004000))
#define TIM16_BASE ((uint32_t) (APB2BUS_BASE + 0x00004400))
#define TIM17_BASE ((uint32_t) (APB2BUS_BASE + 0x00004800))


#ifdef __cplusplus
extern "C" {
#endif

  namespace TIM {

    enum tagTimers {
      TIM1 = 0x00,
      TIM2,
      TIM3,
      TIM4,
      TIM5,
      TIM6,
      TIM7,
      TIM8,
      TIM9,
      TIM10,
      TIM11,
      TIM12,
      TIM13,
      TIM14,
      TIM15,
      TIM16,
      TIM17,
      TIM18,
      TIM19,
      TIM20,
      TIM21,
      TIM22,
      TIM23,
      TIM24
    };

    typedef enum tagTimers tTimers;

    enum tagTimerTypes {
      NOT_IMPLEMENTED_TIMER = 0x00,
      ADVANCED_CONTROL_TIMER,
      GENERAL_PURPOSE_TIMER_1,
      GENERAL_PURPOSE_TIMER_2,
      GENERAL_PURPOSE_TIMER_3,
      BASIC_TIMER,
      LOW_POWER_TIMER
    };

    typedef enum tagTimerTypes tTimerTypes;


    enum tagCaptureCompareModes {
      INPUT_CAPTURE_COMPARE_MODE = 0x00,
      OUTPUT_CAPTURE_COMPARE_MODE
    };

    typedef enum tagCaptureCompareModes tCaptureCompareModes;

    enum tagDirections {
      UPCOUNTER = 0x00,
      DOWNCOUNTER
    };

    typedef enum tagDirections tDirections;

    enum tagCenterAlignedModes {
      EDGE_ALIGNED_MODE = 0x00,
      CENTER_ALIGNED_MODE1,
      CENTER_ALIGNED_MODE2,
      CENTER_ALIGNED_MODE3,
    };

    typedef enum tagCenterAlignedModes tCenterAlignedModes;

    enum tagClockDivisions {
      TCK_INT = 0x00,
      TCK_INT_X2,
      TCK_INT_X4
    };

    typedef enum tagClockDivisions tClockDivisions;

    enum tagMasterModeSelections {
      MASTER_MODE_RESET = 0x00,
      MASTER_MODE_ENABLE,
      MASTER_MODE_UPDATE,
      MASTER_MODE_COMPARE_PULSE,
      MASTER_MODE_COMPARE_OC1REF,
      MASTER_MODE_COMPARE_OC2REF,
      MASTER_MODE_COMPARE_OC3REF,
      MASTER_MODE_COMPARE_OC4REF
    };

    typedef enum tagMasterModeSelections tMasterModeSelections;

    enum tagSlaveModeSelections {
      SLAVE_MODE_DISABLED = 0x00,
      ENCODER_MODE1,
      ENCODER_MODE2,
      ENCODER_MODE3,
      RESET_MODE,
      GATED_MODE,
      TRIGGER_MODE,
      EXTERNAL_CLOCK_MODE1,
      RESET_TRIGGER_MODE
    };

    typedef enum tagSlaveModeSelections tSlaveModeSelections;

    enum tagTriggerSelections {
      INTERNAL_TRIGGER0 = 0x00,
      INTERNAL_TRIGGER1,
      INTERNAL_TRIGGER2,
      INTERNAL_TRIGGER3,
      TI1_EDGE_DETECTOR,
      FILTERED_TIMER_INPUT1,
      FILTERED_TIMER_INPUT2,
      EXTERNAL_TRIGGER_INPUT
    };

    typedef enum tagTriggerSelections tTriggerSelections;

    enum tagExternalTriggerFilters {
      NO_FILTER,
      FCK_INT_N2,
      FCK_INT_N4,
      FCK_INT_N8,
      FDTS_2_N6,
      FDTS_2_N8,
      FDTS_4_N6,
      FDTS_4_N8,
      FDTS_8_N6,
      FDTS_8_N8,
      FDTS_16_N5,
      FDTS_16_N6,
      FDTS_16_N8,
      FDTS_32_N5,
      FDTS_32_N6,
      FDTS_32_N8
    };

    typedef enum tagExternalTriggerFilters tExternalTriggerFilters;

    enum tagExternalTriggerPrescalers {
      PRESCALER_OFF = 0x00,
      ETRP_F2,
      ETRP_F4,
      ETRP_F8
    };

    typedef enum tagExternalTriggerPrescalers tExternalTriggerPrescalers;

    enum tagCaptureCompareSelections {
      CC_CHANNEL_OUTPUT = 0x00,
      CC_CHANNEL_INPUT_TI1,
      CC_CHANNEL_INPUT_TI2,
      CC_CHANNEL_INPUT_TRC
    };

    typedef enum tagCaptureCompareSelections tCaptureCompareSelections;

    enum tagOutputCompareModes {
      FROZEN = 0x00,
      CHANNEL_1_ACTIVE_ON_MATCH,
      CHANNEL_1_INACTIVE_ON_MATCH,
      TOGGLE,
      FORCE_INACTIVE,
      FORCE_ACTIVE,
      PWM_MODE1,
      PWM_MODE2,
      RETRIGGERABLE_OPM_MODE1,
      RETRIGGERABLE_OPM_MODE2,
      RESERVED1,
      RESERVED2,
      COMBINED_PWM_MODE1,
      COMBINED_PWM_MODE2,
      ASYMMETRIC_PWM_MODE1,
      ASYMMETRIC_PWM_MODE2
    };

    typedef enum tagOutputCompareModes tOutputCompareModes;

    enum tagDeadTimeGeneratorSetups {
      TDTS1_X1 = 0b001,
      TDTS2_X1 = 0b010,
      TDTS3_X1 = 0b011,
      TDTS1_X2 = 0b100,
      TDTS2_X2 = 0b101,
      TDTS_X8 = 0b110,
      TDTS_X16 = 0b111
    };

    typedef enum tagDeadTimeGeneratorSetups tDeadTimeGeneratorSetups;

    enum tagLockConfigurations {
      LOCK_OFF = 0x00,
      LOCK_LEVEL1,
      LOCK_LEVEL2,
      LOCK_LEVEL3
    };

    typedef enum tagLockConfigurations tLockConfigurations;

    enum tagDMABaseAddresses {
      DMA_BASE_CR1 = 0x00,
      DMA_BASE_CR2,
      DMA_BASE_SMCR,
      DMA_BASE_DIER,
      DMA_BASE_SR,
      DMA_BASE_EGR,
      DMA_BASE_CCMR1,
      DMA_BASE_CCMR2,
      DMA_BASE_CCER,
      DMA_BASE_CNT,
      DMA_BASE_PSC,
      DMA_BASE_ARR,
      DMA_BASE_RCR,
      DMA_BASE_CCR1,
      DMA_BASE_CCR2,
      DMA_BASE_CCR3,
      DMA_BASE_CCR4,
      DMA_BASE_BDTR,
      DMA_BASE_DCR,
      DMA_BASE_DMAR,
      DMA_BASE_OR,
      DMA_BASE_CCMR3,
      DMA_BASE_CCR5,
      DMA_BASE_CCR6,
      DMA_BASE_AF1,
      DMA_BASE_AF2
    };

    typedef enum tagDMABaseAddresses tDMABaseAddresses;

    enum tagDMABurstLengths {
      TRANSFER_LENGTH_1,
      TRANSFER_LENGTH_2,
      TRANSFER_LENGTH_3,
      TRANSFER_LENGTH_4,
      TRANSFER_LENGTH_5,
      TRANSFER_LENGTH_6,
      TRANSFER_LENGTH_7,
      TRANSFER_LENGTH_8,
      TRANSFER_LENGTH_9,
      TRANSFER_LENGTH_10,
      TRANSFER_LENGTH_11,
      TRANSFER_LENGTH_12,
      TRANSFER_LENGTH_13,
      TRANSFER_LENGTH_14,
      TRANSFER_LENGTH_15,
      TRANSFER_LENGTH_16,
      TRANSFER_LENGTH_17,
      TRANSFER_LENGTH_18
    };

    typedef enum tagDMABurstLengths tDMABurstLengths;

    //
    // TIM Peripherals.
    //

    enum tagTIMRegistersOffsets {
      TIM_CR1 = 0x00,
      TIM_CR2 = 0x04,
      TIM_SMCR = 0x08,
      TIM_DIER = 0x0c,
      TIM_SR = 0x10,
      TIM_EGR = 0x14,
      TIM_CCMR1 = 0x18,
      TIM_CCMR2 = 0x1c,
      TIM_CCER = 0x20,
      TIM_CNT = 0x24,
      TIM_PSC = 0x28,
      TIM_ARR = 0x2c,
      TIM_RCR = 0x30,
      TIM_CCR1 = 0x34,
      TIM_CCR2 = 0x38,
      TIM_CCR3 = 0x3c,
      TIM_CCR4 = 0x40,
      TIM_BDTR = 0x44,
      TIM_DCR = 0x48,
      TIM_DMAR = 0x4c,
      TIM_OR = 0x50,
      TIM_CCMR3 = 0x54,
      TIM_CCR5 = 0x58,
      TIM_CCR6 = 0x5c,
      TIM_AF1 = 0x60,
      TIM_AF2 = 0x64,
      TIM_TISEL = 0x68
    };

    // TIM registers.
    // CR1 register.
    union tagTIM_CR1 {
      __IO uint16_t CR1;
      __IO struct {
        uint16_t CEN : 1;
        uint16_t UDIS : 1;
        uint16_t URS : 1;
        uint16_t OPM : 1;
        uint16_t DIR : 1;
        uint16_t CMS : 2;
        uint16_t ARPE : 1;
        uint16_t CKD : 2;
        uint16_t : 1;
        uint16_t UIFREMAP : 1;
        uint16_t : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagTIM_CR1 tTIM_CR1;

    // CR2 register.
    union tagTIM_CR2 {
      __IO uint32_t CR2;
      __IO struct {
        uint32_t CCPC : 1;
        uint32_t : 1;
        uint32_t CCUS : 1;
        uint32_t CCDS : 1;
        uint32_t MMS : 3;
        uint32_t TI1S : 1;
        uint32_t OIS1 : 1;
        uint32_t OIS1N : 1;
        uint32_t OIS2 : 1;
        uint32_t OIS2N : 1;
        uint32_t OIS3 : 1;
        uint32_t OIS3N : 1;
        uint32_t OIS4 : 1;
        uint32_t : 1;
        uint32_t OSI5 : 1;
        uint32_t : 1;
        uint32_t OIS6 : 1;
        uint32_t : 1;
        uint32_t MMS2 : 4;
        uint32_t : 8;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagTIM_CR2 tTIM_CR2;

    // SMCR register.
    union tagTIM_SMCR {
      __IO uint32_t SMCR;
      __IO struct {
        uint32_t SMS20 : 3;
        uint32_t : 1;
        uint32_t TS : 3;
        uint32_t MSM : 1;
        uint32_t ETF : 4;
        uint32_t ETPS : 2;
        uint32_t ECE : 1;
        uint32_t ETP : 1;
        uint32_t SMS3 : 1;
        uint32_t : 15;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagTIM_SMCR tTIM_SMCR;

    // DIER register.
    union tagTIM_DIER {
      __IO uint16_t DIER;
      __IO struct {
        uint16_t UIE : 1;
        uint16_t CC1IE : 1;
        uint16_t CC2IE : 1;
        uint16_t CC3IE : 1;
        uint16_t CC4IE : 1;
        uint16_t COMIE : 1;
        uint16_t TIE : 1;
        uint16_t BIE : 1;
        uint16_t UDE : 1;
        uint16_t CC1DE : 1;
        uint16_t CC2DE : 1;
        uint16_t CC3DE : 1;
        uint16_t CC4DE : 1;
        uint16_t COMDE : 1;
        uint16_t TDE : 1;
        uint16_t : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagTIM_DIER tTIM_DIER;

    // SR register.
    union tagTIM_SR {
      __IO uint32_t SR;
      __IO struct {
        uint32_t UIF : 1;
        uint32_t CC1IF : 1;
        uint32_t CC2IF : 1;
        uint32_t CC3IF : 1;
        uint32_t CC4IF : 1;
        uint32_t COMIF : 1;
        uint32_t TIF : 1;
        uint32_t BIF : 1;
        uint32_t B2IF : 1;
        uint32_t CC1OF : 1;
        uint32_t CC2OF : 1;
        uint32_t CC3OF : 1;
        uint32_t CC4OF : 1;
        uint32_t : 3;
        uint32_t CC5IF : 1;
        uint32_t CC6IF : 1;
        uint32_t : 14;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagTIM_SR tTIM_SR;

    // EGR register.
    union tagTIM_EGR {
      __IO uint16_t EGR;
      __IO struct {
        uint16_t UG : 1;
        uint16_t CC1G : 1;
        uint16_t CC2G : 1;
        uint16_t CC3G : 1;
        uint16_t CC4G : 1;
        uint16_t COMG : 1;
        uint16_t TG : 1;
        uint16_t BG : 1;
        uint16_t B2G : 1;
        uint16_t : 7;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagTIM_EGR tTIM_EGR;

    // CCMRx register.
    union tagTIM_CCMR {
      __IO uint32_t CCMR;
      struct tagOutputCompareMode {
        uint32_t CC1S : 2;
        uint32_t OC1FE : 1;
        uint32_t OC1PE : 1;
        uint32_t OC1M20 : 3;
        uint32_t OC1CE : 1;
        uint32_t CC2S : 2;
        uint32_t OC2FE : 1;
        uint32_t OC2PE : 1;
        uint32_t OC2M20 : 3;
        uint32_t OC2CE : 1;
        uint32_t OC1M3 : 1;
        uint32_t : 7;
        uint32_t OC2M3 : 1;
        uint32_t : 7;
      } __attribute__ ((packed));
      struct tagInputCompareMode {
        uint32_t CC1S : 2;
        uint32_t IC1PSC : 2;
        uint32_t IC1F : 4;
        uint32_t CC2S : 2;
        uint32_t IC2PSC : 2;
        uint32_t IC2F : 4;
        uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagTIM_CCMR tTIM_CCMR;

    // CCER register.
    union tagTIM_CCER {
      __IO uint32_t CCER;
      __IO struct {
        uint32_t CC1E : 1;
        uint32_t CC1P : 1;
        uint32_t CC1NE : 1;
        uint32_t CC1NP : 1;
        uint32_t CC2E : 1;
        uint32_t CC2P : 1;
        uint32_t CC2NE : 1;
        uint32_t CC2NP : 1;
        uint32_t CC3E : 1;
        uint32_t CC3P : 1;
        uint32_t CC3NE : 1;
        uint32_t CC3NP : 1;
        uint32_t CC4E : 1;
        uint32_t CC4P : 1;
        uint32_t : 1;
        uint32_t CC4NP : 1;
        uint32_t CC5E : 1;
        uint32_t CC5P : 1;
        uint32_t : 2;
        uint32_t CC6E : 1;
        uint32_t CC6P : 1;
        uint32_t : 10;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagTIM_CCER tTIM_CCER;

    // CNTR register.
    union tagTIM_CNT {
      __IO uint32_t CNTR;
      __IO struct {
        uint32_t CNT : 31;
        uint32_t UIFCPY : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagTIM_CNT tTIM_CNT;

    // PSC register.
    union tagTIM_PSC {
      __IO uint16_t PSC;
      __IO struct {
        uint16_t PSC0 : 1;
        uint16_t PSC1 : 1;
        uint16_t PSC2 : 1;
        uint16_t PSC3 : 1;
        uint16_t PSC4 : 1;
        uint16_t PSC5 : 1;
        uint16_t PSC6 : 1;
        uint16_t PSC7 : 1;
        uint16_t PSC8 : 1;
        uint16_t PSC9 : 1;
        uint16_t PSC10 : 1;
        uint16_t PSC11 : 1;
        uint16_t PSC12 : 1;
        uint16_t PSC13 : 1;
        uint16_t PSC14 : 1;
        uint16_t PSC15 : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagTIM_PSC tTIM_PSC;

    // ARR register.
    union tagTIM_ARR {
      __IO uint16_t ARR;
      __IO struct {
        uint16_t ARR0 : 1;
        uint16_t ARR1 : 1;
        uint16_t ARR2 : 1;
        uint16_t ARR3 : 1;
        uint16_t ARR4 : 1;
        uint16_t ARR5 : 1;
        uint16_t ARR6 : 1;
        uint16_t ARR7 : 1;
        uint16_t ARR8 : 1;
        uint16_t ARR9 : 1;
        uint16_t ARR10 : 1;
        uint16_t ARR11 : 1;
        uint16_t ARR12 : 1;
        uint16_t ARR13 : 1;
        uint16_t ARR14 : 1;
        uint16_t ARR15 : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagTIM_ARR tTIM_ARR;

    // RCR register.
    union tagTIM_RCR {
      __IO uint16_t RCR;
      __IO struct {
        uint16_t RCR0 : 1;
        uint16_t RCR1 : 1;
        uint16_t RCR2 : 1;
        uint16_t RCC3 : 1;
        uint16_t RCR4 : 1;
        uint16_t RCR5 : 1;
        uint16_t RCR6 : 1;
        uint16_t RCR7 : 1;
        uint16_t RCR8 : 1;
        uint16_t RCR9 : 1;
        uint16_t RCR10 : 1;
        uint16_t RCR11 : 1;
        uint16_t RCR12 : 1;
        uint16_t RCR13 : 1;
        uint16_t RCR14 : 1;
        uint16_t RCR15 : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagTIM_RCR tTIM_RCR;

    // CCR register.
    union tagTIM_CCR {
      __IO uint16_t CCR;
      __IO struct {
        uint16_t CCR0 : 1;
        uint16_t CCR1 : 1;
        uint16_t CCR2 : 1;
        uint16_t CCR3 : 1;
        uint16_t CCR4 : 1;
        uint16_t CCR5 : 1;
        uint16_t CCR6 : 1;
        uint16_t CCR7 : 1;
        uint16_t CCR8 : 1;
        uint16_t CCR9 : 1;
        uint16_t CCR10 : 1;
        uint16_t CCR11 : 1;
        uint16_t CCR12 : 1;
        uint16_t CCR13 : 1;
        uint16_t CCR14 : 1;
        uint16_t CCR15 : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagTIM_CCR tTIM_CCR;

    // BDTR register.
    union tagTIM_BDTR {
      __IO uint32_t BDTR;
      __IO struct {
        uint32_t DTG : 8;
        uint32_t LOCK : 2;
        uint32_t OSSI : 1;
        uint32_t OSSR : 1;
        uint32_t BKE : 1;
        uint32_t BKP : 1;
        uint32_t AOE : 1;
        uint32_t MOE : 1;
        uint32_t BKF : 4;
        uint32_t BKF2 : 4;
        uint32_t BK2E : 1;
        uint32_t BK2P : 1;
        uint32_t : 6;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagTIM_BDTR tTIM_BDTR;

    // DCR register.
    union tagTIM_DCR {
      __IO uint16_t DCR;
      __IO struct {
        uint16_t DBA : 5;
        uint16_t : 3;
        uint16_t DBL : 5;
        uint16_t : 3;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagTIM_DCR tTIM_DCR;

    // DMAR register.
    union tagTIM_DMAR {
      __IO uint32_t DMAR;
      __IO struct {
        uint32_t DMAR0 : 1;
        uint32_t DMAR1 : 1;
        uint32_t DMAR2 : 1;
        uint32_t DMAR3 : 1;
        uint32_t DMAR4 : 1;
        uint32_t DMAR5 : 1;
        uint32_t DMAR6 : 1;
        uint32_t DMAR7 : 1;
        uint32_t DMAR8 : 1;
        uint32_t DMAR9 : 1;
        uint32_t DMAR10 : 1;
        uint32_t DMAR11 : 1;
        uint32_t DMAR12 : 1;
        uint32_t DMAR13 : 1;
        uint32_t DMAR14 : 1;
        uint32_t DMAR15 : 1;
        uint32_t DMAR16 : 1;
        uint32_t DMAR17 : 1;
        uint32_t DMAR18 : 1;
        uint32_t DMAR19 : 1;
        uint32_t DMAR20 : 1;
        uint32_t DMAR21 : 1;
        uint32_t DMAR22 : 1;
        uint32_t DMAR23 : 1;
        uint32_t DMAR24 : 1;
        uint32_t DMAR25 : 1;
        uint32_t DMAR26 : 1;
        uint32_t DMAR27 : 1;
        uint32_t DMAR28 : 1;
        uint32_t DMAR29 : 1;
        uint32_t DMAR30 : 1;
        uint32_t DMAR31 : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagTIM_DMAR tTIM_DMAR;

    // CCMR3 register.
    union tagTIM_CCMR3 {
      __IO uint32_t CCMR3;
      __IO struct {
        uint32_t : 2;
        uint32_t OC5FE : 1;
        uint32_t OC5PE : 1;
        uint32_t OC5M20 : 3;
        uint32_t OC5CE : 1;
        uint32_t : 2;
        uint32_t OC6FE : 1;
        uint32_t OC6PE : 1;
        uint32_t OC6M : 3;
        uint32_t OC6CE : 1;
        uint32_t OC5M3 : 1;
        uint32_t : 7;
        uint32_t OC6M3 : 1;
        uint32_t : 7;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagTIM_CCMR3 tTIM_CCMR3;

    // CCR5 register.
    union tagTIM_CCR5 {
      __IO uint32_t CCR;
      __IO struct {
        uint32_t CCR5 : 16;
        uint32_t : 13;
        uint32_t GC5C1 : 1;
        uint32_t GC5C2 : 1;
        uint32_t GC5C3 : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagTIM_CCR5 tTIM_CCR5;

    // AF1 register.
    union tagTIM_AF1 {
      __IO uint32_t AF1;
      __IO struct {
        uint32_t BKINE : 1;
        uint32_t : 7;
        uint32_t BKDFBKE : 1;
        uint32_t BKINP : 1;
        uint32_t : 22;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagTIM_AF1 tTIM_AF1;

    // AF2 register.
    union tagTIM_AF2 {
      __IO uint32_t AF2;
      __IO struct {
        uint32_t BK2INE : 1;
        uint32_t : 7;
        uint32_t BK2DFBKE : 1;
        uint32_t BK2INP : 1;
        uint32_t : 22;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagTIM_AF2 tTIM_AF2;

    // TISEL register.
    union tagTIM_TISEL {
      __IO uint32_t TISEL;
      __IO struct {
        uint32_t TI1SEL : 4;
        uint32_t : 4;
        uint32_t TI2SEL : 4;
        uint32_t : 4;
        uint32_t TI3SEL : 4;
        uint32_t : 4;
        uint32_t TI4SEL : 4;
        uint32_t : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagTIM_TISEL tTIM_TISEL;

    struct tagTimersTableEntry {
      tTimers m_sTimer;
      tTimerTypes m_sType;
    };

    typedef struct tagTimersTableEntry tTimersTableEntry;

    typedef std::list<tTimersTableEntry> tTimersTable;

    // TIM device class.

    class TIM : public DEVICE::device
    {
    public:
      TIM();
      TIM(const TIM &);
      ~TIM();

    public:
      tTimers getName(void);
      tTimerTypes getTimerType(const tTimers &sTimer);

    private:
      tTimers m_sName;
    };

    // Advanced control timer class.
    class ACTIM : public TIM {
    public:
      tTIM_CR1 *getCR1(void);
      tTIM_CR2 *getCR2(void);
      tTIM_SMCR *getSMCR(void);
      tTIM_DIER *getDIER(void);
      tTIM_SR *getSR(void);
      tTIM_EGR *getEGR(void);
      tTIM_CCMR *getCCMR(const size_t &, const tCaptureCompareModes &);
      tTIM_CCER *getCCER(void);
      tTIM_CNT *getCNT(void);
      tTIM_PSC *getPSC(void);
      tTIM_ARR *getARR(void);
      tTIM_RCR *getRCR(void);
      tTIM_CCR *getCCR(const size_t &);
      tTIM_BDTR *getBDTR(void);
      tTIM_DCR *getDTR(void);
      tTIM_DMAR *getDMAR(void);
      tTIM_AF1 *getAF1(void);
      tTIM_AF2 *getAF2(void);
      tTIM_TISEL *getTISEL(void);
      bool init(// to be done.
              );
      bool deInit(const tTimers &sTimer);
      bool start(void);
      bool stop(void);

    private:
      tTIM_CR1 *m_pCR1;
      tTIM_CR2 *m_pCR2;
      tTIM_SMCR *m_pSMCR;
      tTIM_DIER *m_pDIER;
      tTIM_SR *m_pSR;
      tTIM_EGR *m_pEGR;
      tTIM_CCMR *m_pCCMR[ 2 ];
      tTIM_CCER *m_pCCER;
      tTIM_CNT *m_pCNT;
      tTIM_PSC *m_pPSC;
      tTIM_ARR *m_pARR;
      tTIM_RCR *m_pRCR;
      tTIM_CCR *m_pCCR[ 5 ];
      tTIM_BDTR *m_pBDTR;
      tTIM_DCR *m_pDCR;
      tTIM_DMAR *m_pDMAR;
      tTIM_CCMR3 *m_pCCMR3;
      tTIM_CCR5 *m_pCCR5;
      tTIM_AF1 *m_pAF1;
      tTIM_AF2 *m_pAF2;
      tTIM_TISEL *m_pTISEL;
    };

    class BTIM : public TIM {
    public:
      BTIM(const uint32_t &nBase = TIM6_BASE);

    public:
      BTIM &operator=(const BTIM &);

    public:
      __IO tTIM_CR1 *getCR1(void);
      __IO tTIM_CR2 *getCR2(void);
      __IO tTIM_DIER *getDIER(void);
      __IO tTIM_SR *getSR(void);
      __IO tTIM_EGR *getEGR(void);
      __IO tTIM_CNT *getCNT(void);
      __IO tTIM_PSC *getPSC(void);
      __IO tTIM_ARR *getARR(void);
      bool init(const tFunctionalState &,                  \
                const tFunctionalState &,                  \
                const tFunctionalState &,                  \
                const tFunctionalState &,                  \
                const tFunctionalState &,                  \
                const tMasterModeSelections &,             \
                const tFunctionalState &,                  \
                const tFunctionalState &,                  \
                const tFunctionalState &,                  \
                const uint16_t &,                          \
                const uint16_t &,                          \
                const uint16_t &);
      bool deInit(void);
      bool setState(const tFunctionalState &);

    private:
      tTIM_CR1 *m_pCR1;
      tTIM_CR2 *m_pCR2;
      tTIM_DIER *m_pDIER;
      tTIM_SR *m_pSR;
      tTIM_EGR *m_pEGR;
      tTIM_CNT *m_pCNT;
      tTIM_PSC *m_pPSC;
      tTIM_ARR *m_pARR;
    };

  }

#ifdef __cplusplus
}
#endif

#endif // __STM32H7XX_TIM_HPP

// end of stm32h7xx_tim.hpp file.
