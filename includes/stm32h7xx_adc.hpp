//-*- mode: c++-mode; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_adc.hpp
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

#ifndef __STM32H7XX_ADC_HPP
#define __STM32H7XX_ADC_HPP

#include <cstdint>
#include <cinttypes>
#include <ctime>
#include <algorithm>
#include <array>
#include <list>
#include <iterator>

#include "utilities.hpp"
#include "queue.hpp"
#include "error.hpp"
#include "stm32h7xx.hpp"
#include "core_cm7.hpp"
#include "stm32h7xx_it.hpp"

#define IS_ADC_DATA_RESOLUTION(s) ((s >=0) && (s <= 3))
#define IS_ADC_EXTERNAL_TRIGGER_SELECTION(n) ((n >=0) && (n <= 31))
#define IS_ADC_EXTERNAL_TRIGGER_POLARITY_SELECTION(n) ((n >= 0) && (n <= 3))
#define IS_ADC_CONVERSION_MODE(n) ((n >= 0) && (n <= 1))
#define IS_ADC_DATA_ALIGNMENT(n) ((n >=0) && (n <= 1))
#define IS_ADC_DISCONTINUOUS_MODE_CHANNEL(n) ((n >=0) && (n <= 7))
#define IS_ADC_JSQR_MODE(n) ((n >=0) && (n <= 1))
#define IS_ADC_ANALOG_WATCHDOG1_CHANNEL_SPAN_MODE(n) ((n >= 0) && (n <= 1))
#define IS_ADC_ANALOG_WATCHDOG1_CHANNEL_SELECTION(n) ((n >= 0) && (n <= 18))
#define IS_ADC_OVERSAMPLING_RATIO(n) ((n >= 0) && (n <= 7))
#define IS_ADC_OVERSAMPLING_SHIFT(n) ((n >= 0) && (n <= 7))
#define IS_ADC_REGULAR_OVERSAMPLING_MODE(n) ((n >= 0) && (n <= 1))
#define IS_ADC_ANALOG_WATCHDOG_LOWER_THRESHOLD_VALUE(n) ((n >= 0) && (n <= 4095))
#define IS_ADC_ANALOG_WATCHDOG_HIGHER_THRESHOLD_VALUE(n) ((n >= 0) && (n <= 4095))
#define IS_ADC_ANALOG_WATCHDOG_FILTERING_PARAMETER(n) ((n >= 0) && (n <= 7))
#define IS_ADC_REGULAR_CHANNEL_SEQUENCE_LENGTH_VALUE(n) ((n >= 0) && (n <= 15))
#define IS_ADC_INJECTED_CHANNEL_SEQUENCE_LENGTH_VALUE(n) ((n >= 0) && (n <= 3))
#define IS_ADC_CHANNEL_NUMBER(n) ((n >= 0) && (n <= 19))
#define IS_ADC_OFFSET_NUMBER(n) ((n >= 1) && (n <= 4))
#define IS_ADC_REGULAR_SEQUENCE_NUMBER(n) ((n >= 0) && (n <= 16))
#define IS_ADC_INJECTED_SEQUENCE_NUMBER(n) ((n >= 0) && (n <= 4))
#define IS_ADC_CLOCK_MODE(n) ((n >= 0) && (n <= 3))
#define IS_ADC_PRESCALER_VALUE(n) ((n >= 0) && (n <= 11))

#define ADC12_BASE ((uint32_t) (AHB1BUS_BASE + 0x00002000))
#define ADC3_BASE ((uint32_t) (AHB4BUS_BASE + 0x00006000))

#ifdef __cplusplus
extern "C" {
#endif

  namespace ADC {

    enum tagChannels {
      CHANNEL0 = 0,
      CHANNEL1,
      CHANNEL2,
      CHANNEL3,
      CHANNEL4,
      CHANNEL5,
      CHANNEL6,
      CHANNEL7,
      CHANNEL8,
      CHANNEL9,
      CHANNEL10,
      CHANNEL11,
      CHANNEL12,
      CHANNEL13,
      CHANNEL14,
      CHANNEL15,
      CHANNEL16,
      CHANNEL17,
      CHANNEL18
    };

    typedef enum tagChannels tChannels;

    enum tagADCRoles {
      ROLE_MASTER = 0,
      ROLE_SLAVE
    };

    typedef enum tagADCRoles tADCRoles;

    enum tagDataResolutions {
      RES_12BIT = 0b00,
      RES_10BIT = 0b01,
      RES_8BIT = 0b10,
      RES_6BIT = 0b11
    };

    typedef enum tagDataResolutions tDataResolutions;

    enum tagExternalTriggerPolaritySelections {
      EXTEN_HARDWARE_TRIGGER_DISABLED = 0b00,
      EXTEN_HARDWARE_TRIGGER_ON_RISING_EDGE = 0b01,
      EXTEN_HARDWARE_TRIGGER_ON_FALLING_EDGE = 0b10,
      EXTEN_HARDWARE_TRIGGER_ON_RISING_FALLING_EDGE = 0b11
    };

    typedef tagExternalTriggerPolaritySelections tExternalTriggerPolaritySelections;

    enum tagConversionModes {
      CONT_SINGLE_CONVERSION_MODE = 0b0,
      CONT_CONTINUOUS_CONVERSION_MODE = 0b1
    };

    typedef enum tagConversionModes tConversionModes;

    enum tagDataAlignments {
      ALIGN_RIGHT_ALIGNMENT = 0b0,
      ALIGN_LEFT_ALIGNMENT = 0b1
    };

    typedef enum tagDataAlignments tDataAlignments;

    enum tagJSQRQueueModes {
      JQM_JSQR_MODE_0 = 0b0,
      JQM_JSQR_MODE_1 = 0b1
    };

    typedef enum tagJSQRQueueModes tJSQRQueueModes;

    enum tagAnalogWatchdog1ChannelsSpanModes {
      AWD1SGL_ENABLED_ON_ALL_CHANNELS = 0b0,
      AWD1SGL_ENABLED_ON_SINGLE_CHANNEL = 0b1
    };

    typedef enum tagAnalogWatchdog1ChannelsSpanModes tAnalogWatchdog1ChannelsSpanModes;

    enum tagOversamplingRatios {
      OVSR_2X = 0b000,
      OVSR_4X = 0b001,
      OVSR_8X = 0b010,
      OVSR_16X = 0b011,
      OVSR_32X = 0b100,
      OVSR_64X = 0b101,
      OVSR_128X = 0b110,
      OVSR_256X = 0b111
    };

    typedef enum tagOversamplingRatios tOversamplingRatios;

    enum tagOversamplingShifts {
      OVSS_NO_SHIFT = 0b0000,
      OVSS_SHIFT_1BIT = 0b0001,
      OVSS_SHIFT_2BIT = 0b0010,
      OVSS_SHIFT_3BIT = 0b0011,
      OVSS_SHIFT_4BIT = 0b0100,
      OVSS_SHIFT_5BIT = 0b0101,
      OVSS_SHIFT_6BIT = 0b0110,
      OVSS_SHIFT_7BIT = 0b0111,
      OVSS_SHIFT_8BIT = 0b1000,
      OVSS_SHIFT_RESERVED1 = 0b1001,
      OVSS_SHIFT_RESERVED2 = 0b1010,
      OVSS_SHIFT_RESERVED3 = 0b1011,
      OVSS_SHIFT_RESERVED4 = 0b1100,
      OVSS_SHIFT_RESERVED5 = 0b1101,
      OVSS_SHIFT_RESERVED6 = 0b1110,
      OVSS_SHIFT_RESERVED7 = 0b1111
    };

    typedef enum tagOversamplingShifts tOversamplingShifts;

    enum tagRegularOversamplingModes {
      ROVSM_CONTINUED_MODE = 0b0,
      ROVSM_RESUMED_MODE = 0b1
    };

    typedef enum tagRegularOversamplingModes tRegularOversamplingModes;

    enum tagChannelSamplingTimeSelections {
      SMP_2_5_ADC_CLOCK_CYCLES = 0b000,
      SMP_6_5_ADC_CLOCK_CYCLES = 0b001,
      SMP_12_5_ADC_CLOCK_CYCLES = 0b010,
      SMP_24_5_ADC_CLOCK_CYCLES = 0b011,
      SMP_47_5_ADC_CLOCK_CYCLES = 0b100,
      SMP_92_5_ADC_CLOCK_CYCLES = 0b101,
      SMP_247_5_ADC_CLOCK_CYCLES = 0b110,
      SMP_640_5_ADC_CLOCK_CYCLES = 0b111
    };

    typedef enum tagChannelSamplingTimeSelections tChannelSamplingTimeSelections;

    enum tagADCOffsets {
      ADC_MASTER = 0x000,
      ADC_SLAVE = 0x100,
      ADC_COMMON = 0x300
    };

    typedef enum tagADCOffsets tADCOffsets;

    enum tagADCRegistersOffsets {
      // ADC master and slave registers.
      ADC_ISR = 0x00,
      ADC_IER = 0x04,
      ADC_CR = 0x08,
      ADC_CFGR = 0x0c,
      ADC_CFGR2 = 0x10,
      ADC_SMPR1 = 0x14,
      ADC_SMPR2 = 0x18,
      ADC_PCSEL = 0x1c,
      ADC_LTR1 = 0x20,
      ADC_TR1 = 0x20,
      ADC_HTR1 = 0x24,
      ADC_TR2 = 0x24,
      ADC_TR3 = 0x28,
      ADC_SQR1 = 0x30,
      ADC_SQR2 = 0x34,
      ADC_SQR3 = 0x38,
      ADC_SQR4 = 0x3c,
      ADC_DR = 0x40,
      ADC_JSQR = 0x4c,
      ADC_OFR1 = 0x60,
      ADC_OFR2 = 0x64,
      ADC_OFR3 = 0x68,
      ADC_OFR4 = 0x6c,
      ADC_JDR1 = 0x80,
      ADC_JDR2 = 0x84,
      ADC_JDR3 = 0x88,
      ADC_JDR4 = 0x8c,
      ADC_AWD2CR = 0xa0,
      ADC_AWD3CR = 0xa4,
      ADC_LTR2 = 0xb0,
      ADC_HTR2 = 0xb4,
      ADC_LTR3 = 0xb8,
      ADC_HTR3 = 0xbc,
      ADC_DIFSEL = 0xc0,
      ADC_CALFACT = 0xc4,
      ADC_CALFACT2 = 0xc8,
      // ADC1 and 2 Common registers.
      ADC_CSR = 0x00,
      ADC_CCR = 0x08,
      ADC_CDR = 0x0c,
      ADC_CDR2 = 0x10,
    };

    typedef enum tagADCRegistersOffsets tADCRegistersOffsets;

    enum tagAnalogWatchdogFilteringParameters {
      AWDFILT_NO_FILTERING = 0b000,
      AWDFILT_2_DETECTIONS = 0b001,
      AWDFILT_3_DETECTIONS = 0b010,
      AWDFILT_4_DETECTIONS = 0b011,
      AWDFILT_5_DETECTIONS = 0b100,
      AWDFILT_6_DETECTIONS = 0b101,
      AWDFILT_7_DETECTIONS = 0b110,
      AWDFILT_8_DETECTIONS = 0b111
    };

    typedef enum tagAnalogWatchdogFilteringParameters tAnalogWatchdogFilteringParameters;

    enum tagClockModes {
      CKMODE_ADC_KER_CK = 0b00,
      CKMODE_ADC_HCLK_DIV1 = 0b01,
      CKMODE_ADC_HCLK_DIV2 = 0b10,
      CKMODE_ADC_HCLK_DIV4 = 0b11
    };

    typedef enum tagClockModes tClockModes;

    enum tagPrescalerValues {
      PRESC_NO_DIV = 0b0000,
      PRESC_DIV2 = 0b0001,
      PRESC_DIV4 = 0b0010,
      PRESC_DIV6 = 0b0011,
      PRESC_DIV8 = 0b0100,
      PRESC_DIV10 = 0b0101,
      PRESC_DIV12 = 0b0110,
      PRESC_DIV16 = 0b0111,
      PRESC_DIV32 = 0b1000,
      PRESC_DIV64 = 0b1001,
      PRESC_DIV128 = 0b1010,
      PRESC_DIV256 = 0b1011,
      PRESC_RESERVED1 = 0b1100,
      PRESC_RESERVED2 = 0b1101,
      PRESC_RESERVED3 = 0b1110,
      PRESC_RESERVED4 = 0b1111
    };

    typedef enum tagPrescalerValues tPrescalerValues;

    // Channel configuration structure.
    struct tagChannelConfiguration {
      tChannels m_sChannelNumber;
      uint8_t m_nRegularSequenceNumber;
      uint8_t m_nInjectedSequenceNumber;
      tChannelSamplingTimeSelections m_sSamplingTimeSelections;
      tFunctionalState m_sDifferentialModeState;
    };

    typedef struct tagChannelConfiguration tChannelConfiguration;

    // Channel offset configuration structure.
    struct tagChannelOffsetConfiguration {
      uint8_t m_nOffsetNumber;
      uint16_t m_nValue;
      tFunctionalState m_sPositive;
      tFunctionalState m_sSaturation;
      uint8_t m_nChannelNumber;
      tFunctionalState m_sEnable;
    };

    typedef struct tagChannelOffsetConfiguration tChannelOffsetConfiguration;

    // ADC device registers.
    // ADC1 and 2 ISR register.
    union tagADC12_ISR {
      __IO uint32_t ISR;
      __IO struct {
	uint32_t ADRDY : 1;
	uint32_t EOSMP : 1;
	uint32_t EOC : 1;
	uint32_t EOS : 1;
	uint32_t OVR : 1;
	uint32_t JEOC : 1;
	uint32_t JEOS : 1;
	uint32_t AWD : 3;
	uint32_t JQOVF : 1;
	uint32_t : 1;
	uint32_t LDORDY : 1;
	uint32_t : 19;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC12_ISR tADC12_ISR;

    // ADC3 ISR register.
    union tagADC3_ISR {
      __IO uint32_t ISR;
      __IO struct {
	uint32_t ADRDY : 1;
	uint32_t EOSMP : 1;
	uint32_t EOC : 1;
	uint32_t EOS : 1;
	uint32_t OVR : 1;
	uint32_t JEOC : 1;
	uint32_t JEOS : 1;
	uint32_t AWD : 3;
	uint32_t JQOVF : 1;
	uint32_t : 21;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC3_ISR tADC3_ISR;

    // IER register.
    union tagADC_IER {
      __IO uint32_t IER;
      __IO struct {
	uint32_t ADRDYIE : 1;
	uint32_t EOSMPIE : 1;
	uint32_t EOCIE : 1;
	uint32_t EOSIE : 1;
	uint32_t OVRIE : 1;
	uint32_t JEOCIE : 1;
	uint32_t JEOSIE : 1;
	uint32_t AWD1IE : 1;
	uint32_t AWD2IE : 1;
	uint32_t AWD3IE : 1;
	uint32_t JQOVFIE : 1;
	uint32_t : 21;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC_IER tADC_IER;

    // CR register.
    union tagADC12_CR {
      __IO uint32_t CR;
      __IO struct {
	uint32_t ADEN : 1;
	uint32_t ADDIS : 1;
	uint32_t ADSTART : 1;
	uint32_t JADSTART : 1;
	uint32_t ADSTP : 1;
	uint32_t JADSTP : 1;
	uint32_t : 2;
	uint32_t BOOST : 2;
	uint32_t : 6;
	uint32_t ADCALLIN : 1;
	uint32_t : 5;
	uint32_t LINCALRDYW1 : 6;
	uint32_t ADVREGEN : 1;
	uint32_t DEEPPWD : 1;
	uint32_t ADCALDIF : 1;
	uint32_t ADCAL : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC12_CR tADC12_CR;

    union tagADC3_CR {
      __IO uint32_t CR;
      __IO struct {
	uint32_t ADEN : 1;
	uint32_t ADDIS : 1;
	uint32_t ADSTART : 1;
	uint32_t JADSTART : 1;
	uint32_t ADSTP : 1;
	uint32_t JADSTP : 1;
	uint32_t : 22;
	uint32_t ADVREGEN : 1;
	uint32_t DEEPPWD : 1;
	uint32_t ADCALDIF : 1;
	uint32_t ADCAL : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC3_CR tADC3_CR;

    // CFGR register.
    union tagADC12_CFGR {
      __IO uint32_t CFGR;
      __IO struct {
	uint32_t DMNGT : 2;
	uint32_t RES : 3;
	uint32_t EXTSEL : 5;
	uint32_t EXTEN : 2;
	uint32_t OVRMOD : 1;
	uint32_t CONT : 1;
	uint32_t AUTDLY : 1;
	uint32_t : 1;
	uint32_t DISCEN : 1;
	uint32_t DISCNUM : 3;
	uint32_t JDISCEN : 1;
	uint32_t JQM : 1;
	uint32_t AWD1SGL : 1;
	uint32_t AWD1EN : 1;
	uint32_t JAWD1EN : 1;
	uint32_t JAUTO : 1;
	uint32_t AWD1CH : 5;
	uint32_t JQDIS : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC12_CFGR tADC12_CFGR;

    // ADC3 CFGR register.
    union tagADC3_CFGR {
      __IO uint32_t CFGR;
      __IO struct {
	uint32_t DMAEN : 1;
	uint32_t DMACFG : 1;
	uint32_t DFSDMCFG : 1;
	uint32_t RES : 2;
	uint32_t EXTSEL : 5;
	uint32_t EXTEN : 2;
	uint32_t OVRMOD : 1;
	uint32_t CONT : 1;
	uint32_t AUTDLY : 1;
	uint32_t ALIGN : 1;
	uint32_t DISCEN : 1;
	uint32_t DISCNUM : 3;
	uint32_t JDISCEN : 1;
	uint32_t JQM : 1;
	uint32_t AWD1SGL : 1;
	uint32_t AWD1EN : 1;
	uint32_t JAWD1EN : 1;
	uint32_t JAUTO : 1;
	uint32_t AWD1CH : 5;
	uint32_t JQDIS : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC3_CFGR tADC3_CFGR;

    // CFGR2 register.
    union tagADC12_CFGR2 {
      __IO uint32_t CFGR2;
      __IO struct {
	uint32_t ROVSE : 1;
	uint32_t JOVSE : 1;
	uint32_t : 3;
	uint32_t OVSS : 4;
	uint32_t TROVS : 1;
	uint32_t ROVSM : 1;
	uint32_t RSHIFT : 4;
	uint32_t : 1;
	uint32_t OSVR : 10;
	uint32_t : 2;
	uint32_t LSHIFT : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC12_CFGR2 tADC12_CFGR2;

    // ADC3 CFGR2 register.
    union tagADC3_CFGR2 {
      __IO uint32_t CFGR2;
      __IO struct {
	uint32_t ROVSE : 1;
	uint32_t JOVSE : 1;
	uint32_t OVSR : 3;
	uint32_t OVSS : 4;
	uint32_t TROVS : 1;
	uint32_t ROVSM : 1;
	uint32_t : 14;
	uint32_t SWTRIG : 1;
	uint32_t BULB : 1;
	uint32_t SMPTRIG : 1;
	uint32_t : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC3_CFGR2 tADC3_CFGR2;

    // SMPR(1/2) registers.
    union tagADC12_SMPR {
      __IO uint32_t SMPR;
      __IO struct {
	uint32_t SMP0 : 3;
	uint32_t SMP1 : 3;
	uint32_t SMP2 : 3;
	uint32_t SMP3 : 3;
	uint32_t SMP4 : 3;
	uint32_t SMP5 : 3;
	uint32_t SMP6 : 3;
	uint32_t SMP7 : 3;
	uint32_t SMP8 : 3;
	uint32_t SMP9 : 3;
	uint32_t : 2;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC12_SMPR tADC12_SMPR;

    union tagADC3_SMPR1 {
      __IO uint32_t SMPR1;
      __IO struct {
	uint32_t SMP0 : 3;
	uint32_t SMP1 : 3;
	uint32_t SMP2 : 3;
	uint32_t SMP3 : 3;
	uint32_t SMP4 : 3;
	uint32_t SMP5 : 3;
	uint32_t SMP6 : 3;
	uint32_t SMP7 : 3;
	uint32_t SMP8 : 3;
	uint32_t SMP9 : 3;
	uint32_t : 1;
	uint32_t SMPPLUS : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC3_SMPR1 tADC3_SMPR1;

    union tagADC3_SMPR2 {
      __IO uint32_t SMPR2;
      __IO struct {
	uint32_t SMP10 : 3;
	uint32_t SMP11 : 3;
	uint32_t SMP12 : 3;
	uint32_t SMP13 : 3;
	uint32_t SMP14 : 3;
	uint32_t SMP15 : 3;
	uint32_t SMP16 : 3;
	uint32_t SMP17 : 3;
	uint32_t SMP18 : 3;
	uint32_t : 5;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC3_SMPR2 tADC3_SMPR2;

    // ADC1 and 2 PCSEL register.
    union tagADC12_PCSEL {
      __IO uint32_t PCSEL;
      __IO struct {
	uint32_t PCHSEL : 20;
	uint32_t : 12;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC12_PCSEL tADC12_PCSEL;

    // ADC1 and 2 LTR(1-3) registers.
    union tagADC12_LTR {
      __IO uint32_t LTR;
      __IO struct {
	uint32_t AWLTR : 26;
	uint32_t : 6;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC12_LTR tADC12_LTR;

    // ADC1 and 2 HTR(1-3) registers.
    union tagADC12_HTR {
      __IO uint32_t HTR;
      __IO struct {
	uint32_t AWHTR : 26;
	uint32_t : 6;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC12_HTR tADC12_HTR;

    // ADC3 TR1 register.
    union tagADC3_TR1 {
      __IO uint32_t TR1;
      __IO struct {
	uint32_t LT1 : 12;
	uint32_t AWDFILT : 3;
	uint32_t : 1;
	uint32_t HT1 : 12;
	uint32_t : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC3_TR1 tADC3_TR1;

    // ADC3 TR2 register.
    union tagADC3_TR2 {
      __IO uint32_t TR2;
      __IO struct {
	uint32_t LT2 : 8;
	uint32_t : 8;
	uint32_t HT2 : 8;
	uint32_t : 8;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC3_TR2 tADC3_TR2;

    // ADC3 TR3 register.
    union tagADC3_TR3 {
      __IO uint32_t TR3;
      __IO struct {
	uint32_t LT3 : 8;
	uint32_t : 8;
	uint32_t HT3 : 8;
	uint32_t : 8;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC3_TR3 tADC3_TR3;

    // SQR1 register.
    union tagADC_SQR1 {
      __IO uint32_t SQR1;
      __IO struct {
	uint32_t L : 4;
	uint32_t : 2;
	uint32_t SQ1 : 5;
	uint32_t : 1;
	uint32_t SQ2 : 5;
	uint32_t : 1;
	uint32_t SQ3 : 5;
	uint32_t : 1;
	uint32_t SQ4 : 5;
	uint32_t : 3;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC_SQR1 tADC_SQR1;

    // SQR2 register.
    union tagADC_SQR2 {
      __IO uint32_t SQR2;
      __IO struct {
	uint32_t SQ5 : 5;
	uint32_t : 1;
	uint32_t SQ6 : 5;
	uint32_t : 1;
	uint32_t SQ7 : 5;
	uint32_t : 1;
	uint32_t SQ8 : 5;
	uint32_t : 1;
	uint32_t SQ9 : 5;
	uint32_t : 3;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC_SQR2 tADC_SQR2;

    // SQR3 register.
    union tagADC_SQR3 {
      __IO uint32_t SQR3;
      __IO struct {
	uint32_t SQ10 : 5;
	uint32_t : 1;
	uint32_t SQ11 : 5;
	uint32_t : 1;
	uint32_t SQ12 : 5;
	uint32_t : 1;
	uint32_t SQ13 : 5;
	uint32_t : 1;
	uint32_t SQ14 : 5;
	uint32_t : 3;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC_SQR3 tADC_SQR3;

    // SQR4 register.
    union tagADC_SQR4 {
      __IO uint32_t SQR4;
      __IO struct {
	uint32_t SQ15 : 5;
	uint32_t : 1;
	uint32_t SQ16 : 5;
	uint32_t : 21;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC_SQR4 tADC_SQR4;

    // ADC1 and 2 DR register.
    union tagADC12_DR {
      __IO uint32_t DR;
      __IO uint32_t RDATA : 32;
    } __attribute__ ((packed));

    typedef __IO union tagADC12_DR tADC12_DR;

    // ADC3 DR register.
    union tagADC3_DR {
      __IO uint32_t DR;
      __IO struct {
	uint32_t RDATA : 16;
	uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC3_DR tADC3_DR;

    // ADC1 and 2 JSQR register.
    union tagADC12_JSQR {
      __IO uint32_t JSQR;
      __IO struct {
	uint32_t JL : 1;
	uint32_t JEXTSEL : 5;
	uint32_t JEXTEN : 2;
	uint32_t JSQ1 : 5;
	uint32_t : 1;
	uint32_t JSQ2 : 5;
	uint32_t : 1;
	uint32_t JSQ3 : 5;
	uint32_t : 1;
	uint32_t JSQ4 : 5;
	uint32_t : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC12_JSQR tADC12_JSQR;

    // ADC3 JSQR register.
    union tagADC3_JSQR {
      __IO uint32_t JSQR;
      __IO struct {
	uint32_t JL : 2;
	uint32_t JEXTSEL : 5;
	uint32_t JEXTEN : 2;
	uint32_t JSQ1 : 5;
	uint32_t : 1;
	uint32_t JSQ2 : 5;
	uint32_t : 1;
	uint32_t JSQ3 : 5;
	uint32_t : 1;
	uint32_t JSQ4 : 5;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC3_JSQR tADC3_JSQR;

    // ADC1 and 2 OFR(1-4) registers.
    union tagADC12_OFR {
      __IO uint32_t OFR;
      __IO struct {
	uint32_t OFFSET : 26;
	uint32_t OFFSET_CH : 5;
	uint32_t SSATE : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC12_OFR tADC12_OFR;

    // ADC3 OFR(1-4) registers
    union tagADC3_OFR {
      __IO uint32_t OFR;
      __IO struct {
	uint32_t OFFSET : 12;
	uint32_t : 12;
	uint32_t OFFSETPOS : 1;
	uint32_t SATEN : 1;
	uint32_t OFFSET_CH : 5;
	uint32_t OFFSET_EN : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC3_OFR tADC3_OFR;

    // ADC1 and 2 JDR(1 - 4) registers.
    union tagADC12_JDR {
      __IO uint32_t JDR;
      __IO uint32_t JDATA : 32;
    } __attribute__ ((packed));

    typedef __IO union tagADC12_JDR tADC12_JDR;

    // ADC3 JDR register.
    union tagADC3_JDR {
      __IO uint32_t JDR;
      __IO struct {
	uint32_t JDATA : 16;
	uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC3_JDR tADC3_JDR;

    // ADC1 and 2 AWDCR(2/3) registers.
    union tagADC12_AWDCR {
      __IO uint32_t AWDCR;
      __IO struct {
	uint32_t AWDCH : 20;
	uint32_t : 12;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC12_AWDCR tADC12_AWDCR;

    // ADC3 AWDCR(2/3) registers.
    union tagADC3_AWDCR {
      __IO uint32_t AWDCR;
      __IO struct {
	uint32_t AWDCH : 19;
	uint32_t : 13;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC3_AWDCR tADC3_AWDCR;

    // ADC1 and 2 DIFSEL register.
    union tagADC12_DIFSEL {
      __IO uint32_t DIFSEL;
      __IO struct {
	uint32_t DIFMSEL : 20;
	uint32_t : 12;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC12_DIFSEL tADC12_DIFSEL;

    // ADC3 DIFSEL register.
    union tagADC3_DIFSEL {
      __IO uint32_t DIFSEL;
      __IO struct {
	uint32_t DIFMSEL : 19;
	uint32_t : 13;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC3_DIFSEL tADC3_DIFSEL;

    // ADC1 and 2 CALFACT register.
    union tagADC12_CALFACT {
      __IO uint32_t CALFACT;
      __IO struct {
	uint32_t CALFACT_S : 11;
	uint32_t : 5;
	uint32_t CALFACT_D : 11;
	uint32_t : 5;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC12_CALFACT tADC12_CALFACT;

    // ADC3 CALFACT register.
    union tagADC3_CALFACT {
      __IO uint32_t CALFACT;
      __IO struct {
	uint32_t CALFACT_S : 7;
	uint32_t : 9;
	uint32_t CALFACT_D : 7;
	uint32_t : 9;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC3_CALFACT tADC3_CALFACT;

    // ADC1 and 2 CALFACT2 register.
    union tagADC12_CALFACT2 {
      __IO uint32_t CALFACT2;
      __IO struct {
	uint32_t LINCALFACT : 30;
	uint32_t : 2;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC12_CALFACT2 tADC12_CALFACT2;

    // ADC1 and 2 CSR(1/2) registers.
    union tagADC12_CSR {
      __IO uint32_t CSR;
      __IO struct {
	uint32_t ADRDY_MST : 1;
	uint32_t EOSMP_MST : 1;
	uint32_t EOC_MST : 1;
	uint32_t EOS_MST : 1;
	uint32_t OVR_MST : 1;
	uint32_t JEOC_MST : 1;
	uint32_t JEOS_MST : 1;
	uint32_t AWD1_MST : 1;
	uint32_t AWD2_MST : 1;
	uint32_t AWD3_MST : 1;
	uint32_t JQOVF_MST : 1;
	uint32_t :  5;
	uint32_t ADRDY_SLV : 1;
	uint32_t EOSMP_SLV : 1;
	uint32_t EOC_SLV : 1;
	uint32_t EOS_SLV : 1;
	uint32_t OVR_SLV : 1;
	uint32_t JEOC_SLV : 1;
	uint32_t JEOS_SLV : 1;
	uint32_t AWD1_SLV : 1;
	uint32_t AWD2_SLV : 1;
	uint32_t AWD3_SLV : 1;
	uint32_t JQOVF_SLV : 1;
	uint32_t :  5;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC12_CSR tADC12_CSR;

    // ADC1 and 2 CCR(1/2) registers.
    union tagADC12_CCR {
      __IO uint32_t CCR;
      __IO struct {
	uint32_t DUAL : 5;
	uint32_t : 3;
	uint32_t DELAY : 4;
	uint32_t : 2;
	uint32_t DAMDF : 2;
	uint32_t CKMOD : 2;
	uint32_t PRESC : 4;
	uint32_t : 10;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC12_CCR tADC12_CCR;

    // ADC3 CCR register.
    union tagADC3_CCR {
      __IO uint32_t CCR;
      __IO struct {
	uint32_t : 16;
	uint32_t CKMODE : 2;
	uint32_t PRESC : 4;
	uint32_t VREFEN : 1;
	uint32_t TSEN : 1;
	uint32_t VBATEN : 1;
	uint32_t : 7;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC3_CCR tADC3_CCR;

    // ADC1 and 2 CDR(1/2) registers.
    union tagADC12_CDR {
      __IO uint32_t CDR;
      __IO struct {
	uint32_t RDATA_MST : 16;
	uint32_t RDATA_SLV : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagADC12_CDR tADC12_CDR;

    // ADC1 and 2 CDR2(1/2) registers.
    union tagADC12_CDR2 {
      __IO uint32_t CDR2;
      __IO uint32_t RDATA_ALT : 32;
    } __attribute__ ((packed));

    typedef __IO union tagADC12_CDR2 tADC12_CDR2;

    // ADC device class.
    class ADC : public DEVICE::device
    {
    public:
      ADC(const uint32_t &nBase = 0, \
	  const tADCRoles &sRole = ROLE_MASTER);
      ADC(const ADC &);
      ~ADC();

    public:
      ADC &operator=(const ADC &);

    public:
      tADC_IER *getIER(void);
      tADC_SQR1 *getSQR1(void);
      tADC_SQR2 *getSQR2(void);
      tADC_SQR3 *getSQR3(void);
      tADC_SQR4 *getSQR4(void);

    private:
      tADC_IER *m_pIER;
      tADC_SQR1 *m_pSQR1;
      tADC_SQR2 *m_pSQR2;
      tADC_SQR3 *m_pSQR3;
      tADC_SQR4 *m_pSQR4;
    };

    // ADC1 and 2 devices class.
    class ADC12 : public ADC
    {
    public:
      ADC12(const uint32_t &nBase = ADC12_BASE,		\
	    const tADCRoles &sRole = ROLE_MASTER);
      ADC12(const ADC12 &);
      ~ADC12();

    public:
      ADC12 &operator=(const ADC12 &);

    public:
      tADC12_ISR *getISR(void);
      tADC12_CR *getCR(void);
      tADC12_CFGR *getCFGR(void);
      tADC12_CFGR2 *getCFGR2(void);
      tADC12_SMPR *getSMPR(const size_t &);
      std::array< tADC12_SMPR *, 2 > getSMPRArray(void);
      tADC12_PCSEL *getPCSEL(void);
      tADC12_LTR *getLTR(const size_t &);
      std::array< tADC12_LTR *, 3 > getLTRArray(void);
      tADC12_HTR *getHTR(const size_t &);
      std::array< tADC12_HTR *, 3 > getHTRArray(void);
      tADC12_DR *getDR(void);
      tADC12_JSQR *getJSQR(void);
      tADC12_OFR *getOFR(const size_t &);
      std::array< tADC12_OFR *, 4 > getOFRArray(void);
      tADC12_JDR *getJDR(const size_t &);
      std::array< tADC12_JDR *, 4 > getJDRArray(void);
      tADC12_AWDCR *getAWDCR(const size_t &);
      std::array< tADC12_AWDCR *, 2 > getAWDCRArray(void);
      tADC12_DIFSEL *getDIFSEL(void);
      tADC12_CALFACT *getCALFACT(void);
      tADC12_CALFACT2 *getCALFACT2(void);
      tADC12_CSR *getCSR(void);
      tADC12_CCR *getCCR(void);
      tADC12_CDR *getCDR(void);
      tADC12_CDR2 *getCDR2(void);
      bool init(// to do
		);
      bool deInit(// to do
		  );

    private:
      tADC12_ISR *m_pISR;
      tADC12_CR *m_pCR;
      tADC12_CFGR *m_pCFGR;
      tADC12_CFGR2 *m_pCFGR2;
      std::array< tADC12_SMPR *, 2 > m_sSMPR;
      tADC12_PCSEL *m_pPCSEL;
      std::array< tADC12_LTR *, 3 > m_sLTR;
      std::array< tADC12_HTR *, 3 > m_sHTR;
      tADC12_DR *m_pDR;
      tADC12_JSQR *m_pJSQR;
      std::array< tADC12_OFR *, 4 > m_sOFR;
      std::array< tADC12_JDR *, 4 > m_sJDR;
      std::array< tADC12_AWDCR *, 2 > m_sAWDCR;
      tADC12_DIFSEL *m_pDIFSEL;
      tADC12_CALFACT *m_pCALFACT;
      tADC12_CALFACT2 *m_pCALFACT2;
      tADC12_CSR *m_pCSR;
      tADC12_CCR *m_pCCR;
      tADC12_CDR *m_pCDR;
      tADC12_CDR2 *m_pCDR2;
    };

    // ADC3 device class.
    class ADC3 : public ADC
    {
    public:
      ADC3(const uint32_t &nBase = ADC3_BASE,		\
	   const tADCRoles &sRole = ROLE_MASTER);
      ADC3(const ADC3 &);
      ~ADC3();

    public:
      ADC3 &operator=(const ADC3 &);

    public:
      tADC3_ISR *getISR(void);
      tADC3_CR *getCR(void);
      tADC3_CFGR *getCFGR(void);
      tADC3_CFGR2 *getCFGR2(void);
      tADC3_SMPR1 *getSMPR1(void);
      tADC3_SMPR2 *getSMPR2(void);
      tADC3_TR1 *getTR1(void);
      tADC3_TR2 *getTR2(void);
      tADC3_TR3 *getTR3(void);
      tADC3_DR *getDR(void);
      tADC3_JSQR *getJSQR(void);
      tADC3_OFR *getOFR(const size_t &);
      std::array< tADC3_OFR *, 4 > getOFRArray(void);
      tADC3_JDR *getJDR(const size_t &);
      std::array< tADC3_JDR *, 4 > getJDRArray(void);
      tADC3_AWDCR *getAWDCR(const size_t &);
      std::array< tADC3_AWDCR *, 2 > getAWDCRArray(void);
      tADC3_DIFSEL *getDIFSEL(void);
      tADC3_CALFACT *getCALFACT(void);
      tADC3_CCR *getCCR(void);
      bool init(const tFunctionalState &,				\
		const tFunctionalState &,				\
		const tFunctionalState &,				\
		const tFunctionalState &,				\
		const tFunctionalState &,				\
		const tFunctionalState &,				\
		const tFunctionalState &,				\
		const tFunctionalState &,				\
		const tFunctionalState &,				\
		const tFunctionalState &,				\
		const tFunctionalState &,				\
		const tFunctionalState &,				\
		const tFunctionalState &,				\
		const tFunctionalState &,				\
		const tFunctionalState &,				\
		const tDataResolutions &,				\
		const uint8_t &,					\
		const tExternalTriggerPolaritySelections &,		\
		const uint8_t &,					\
		const tExternalTriggerPolaritySelections &,		\
		const tFunctionalState &,				\
		const tConversionModes &,				\
		const tFunctionalState &,				\
		const tDataAlignments &,				\
		const tFunctionalState &,				\
		const uint8_t &,					\
		const tFunctionalState &,				\
		const tJSQRQueueModes &,				\
		const tAnalogWatchdog1ChannelsSpanModes &,		\
		const tFunctionalState &,				\
		const tFunctionalState &,				\
		const tFunctionalState &,				\
		const uint8_t &,					\
		const tFunctionalState &,				\
		const tFunctionalState &,				\
		const tFunctionalState &,				\
		const tOversamplingRatios &,				\
		const tOversamplingShifts &,				\
		const tFunctionalState &,				\
		const tRegularOversamplingModes &,			\
		const tFunctionalState &,				\
		const tFunctionalState &,				\
		const tFunctionalState &,				\
		const tFunctionalState &,				\
		std::list<tChannelConfiguration> ,			\
		const uint16_t &,					\
		const uint16_t &,					\
		const uint16_t &,					\
		const uint16_t &,					\
		const uint16_t &,					\
		const uint16_t &,					\
		const tAnalogWatchdogFilteringParameters &,		\
		std::list<tChannelOffsetConfiguration> ,		\
		const uint32_t &,					\
		const uint32_t &,					\
		const tClockModes &,					\
		const tPrescalerValues &,				\
		const tFunctionalState &,				\
		const tFunctionalState &,				\
		const tFunctionalState &);
      bool deInit(// to do
		  );
      bool setState(const tFunctionalState &);
      bool setDeepPowerDownMode(const tFunctionalState &);
      bool startConversion(void);
      bool isReady(void);

    private:
      tADC3_ISR *m_pISR;
      tADC3_CR *m_pCR;
      tADC3_CFGR *m_pCFGR;
      tADC3_CFGR2 *m_pCFGR2;
      tADC3_SMPR1 *m_pSMPR1;
      tADC3_SMPR2 *m_pSMPR2;
      tADC3_TR1 *m_pTR1;
      tADC3_TR2 *m_pTR2;
      tADC3_TR3 *m_pTR3;
      tADC3_DR *m_pDR;
      tADC3_JSQR *m_pJSQR;
      std::array< tADC3_OFR *, 4 > m_sOFR;
      std::array< tADC3_JDR *, 4 > m_sJDR;
      std::array< tADC3_AWDCR *, 2 > m_sAWDCR;
      tADC3_DIFSEL *m_pDIFSEL;
      tADC3_CALFACT *m_pCALFACT;
      tADC3_CCR *m_pCCR;
    };

  }

#ifdef __cplusplus
}
#endif

#endif // __STM32H7XX_ADC_HPP

// end of stm32h7xx_adc.hpp file.
