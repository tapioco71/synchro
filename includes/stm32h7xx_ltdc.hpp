//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_ltdc.hpp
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

#ifndef __STM32H7XX_LTDC_HPP
#define __STM32H7XX_LTDC_HPP

#include <cstdint>
#include <cinttypes>
#include <ctime>
#include <list>
#include <array>
#include <iterator>

#include "utilities.hpp"
#include "queue.hpp"
#include "error.hpp"
#include "stm32h7xx.hpp"
#include "core_cm7.hpp"
#include "stm32h7xx_it.hpp"

#define IS_LTDC_VERTICAL_SYNCHRONIZATION_HEIGHT(h) ((h >=0) && (h <= 0b111111111111))
#define IS_LTDC_HORIZONTAL_SYNCHRONIZATION_WIDTH(w) ((w >=0) && (w <= 0b111111111111))
#define IS_LTDC_VERTICAL_BACK_PORCH(v) ((v >= 0) && (v <= 0b11111111111))
#define IS_LTDC_HORIZONTAL_BACK_PORCH(h) ((h >= 0) && (h <= 0b111111111111))
#define IS_LTDC_ACTIVE_HEIGHT(h) ((h >= 0) && (h <= 0b11111111111))
#define IS_LTDC_ACTIVE_WIDTH(w) ((w >= 0) && (w <= 0b111111111111))
#define IS_LTDC_TOTAL_HEIGHT(h) ((h >= 0) && (h <= 0b11111111111))
#define IS_LTDC_TOTAL_WIDTH(w) ((w >= 0) && (w <= 0b111111111111))
#define IS_LTDC_DITHER_COLOR_WIDTH(c) ((c >= 0) && (c <= 0b111))
#define IS_LTDC_BACKGROUND_COLOR(c) ((c >= 0) && (c <= 0b11111111))
#define IS_LTDC_LINE_INTERRUPT_POSITION(p) ((p >= 0) && (p <= 0b11111111111))
#define IS_LTDC_WINDOW_HORIZONTAL_POSITION(h) ((h >= 0) && (h <= 0b111111111111))
#define IS_LTDC_WINDOW_VERTICAL_POSITION(v) ((h >= 0) && (h <= 0b111111111111))
#define IS_LTDC_COLOR_KEY(c) ((c >= 0) && (c <= 0b11111111))
#define IS_LTDC_CONSTANT_ALPHA(a) ((a >= 0) && (a <= 0b11111111))
#define IS_LTDC_DEFAULT_COLOR(c) ((c >= 0) && (c <= 0b11111111))
#define IS_LTDC_DEFAULT_ALPHA(a) ((a >= 0) && (a <= 0b11111111))
#define IS_LTDC_BLENDING_FACTOR(f) ((f >= 0) && (f <= 0b111))
#define IS_LTDC_FRAME_BUFFER_LINE_LENGTH(l) ((l >= 0) && (l <= 0b1111111111111))
#define IS_LTDC_FRAME_BUFFER_PITCH_BYTES(b) ((b >= 0) && (b <= 0b1111111111111))
#define IS_LTDC_FRAME_BUFFER_LINE(n) ((n >= 0) && (n <= 0b11111111111))
#define IS_LTDC_CLUT_COLOR(c) ((c >= 0) && (c <= 0b11111111))
#define IS_LTDC_CLUT_ADDRESS(a) ((a >= 0) && (a <= 0b11111111))

#define LTDC_BASE ((uint32_t) (APB3BUS_BASE + 0x00001000))

#ifdef __cplusplus
extern "C" {
#endif

  namespace LTDC {

    enum tagRegistersOffsets {
      LTDC_SSCR = 0x008,
      LTDC_BPCR = 0x00c,
      LTDC_AWCR = 0x010,
      LTDC_TWCR = 0x014,
      LTDC_GCR = 0x018,
      LTDC_SRCR = 0x024,
      LTDC_BCCR = 0x02c,
      LTDC_IER = 0x034,
      LTDC_ISR = 0x038,
      LTDC_ICR = 0x03c,
      LTDC_LIPCR = 0x040,
      LTDC_CPSR = 0x044,
      LTDC_CDSR = 0x048,
      LTDC_L1CR = 0x084,
      LTDC_L1WHPCR = 0x088,
      LTDC_L1WVPCR = 0x08c,
      LTDC_L1CKCR = 0x090,
      LTDC_L1PFCR = 0x094,
      LTDC_L1CACR = 0x098,
      LTDC_L1DCCR = 0x09c,
      LTDC_L1BFCR = 0x0a0,
      LTDC_L1CFBAR = 0x0ac,
      LTDC_L1CFBLR = 0x0b0,
      LTDC_L1CFBLNR = 0x0b4,
      LTDC_L1CLUTWR = 0x0c4,
    };

    typedef enum tagRegistersOffsets tRegisterOffsets;

    enum tagPixelFormats {
      ARGB8888 = 0,
      RGB888,
      RGB565,
      ARGB1555,
      ARGB4444,
      L8,
      AL44,
      AL88,
    };

    typedef enum tagPixelFormats tPixelFormats;

    enum tagBlendingFactors {
      CONSTANT_ALPHA = 0b100,
      PIXEL_ALPHA_X_CONSTANT_ALPHA = 0b110,
      ONE_CONSTANT_ALPHA = 0b101,
      ONE_PIXEL_ALPHA_X_CONSTANT_ALPHA = 0b111
    };

    typedef enum tagBlendingFactors tBlendingFactors;

    enum tagInterruptNames {
      LTDC_LINE_INTERRUPT = 0x01,
      LTDC_FIFO_UNDERRUN_INTERRUPT = 0x02,
      LTDC_TRANSFER_ERROR_INTERRUPT = 0x04,
      LTDC_REGISTER_RELOAD_INTERRUPT = 0x08,
    };

    typedef enum tagInterruptNames tInterruptNames;

    // LTDC device registers.
    // LTDC SSCR register.
    union tagLTDC_SSCR {
      __IO uint32_t SSCR;
      __IO struct {
	uint32_t VSH : 11;
	uint32_t : 5;
	uint32_t HSW : 12;
	uint32_t : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagLTDC_SSCR tLTDC_SSCR;

    // LTDC BPCR register.
    union tagLTDC_BPCR {
      __IO uint32_t BPCR;
      __IO struct {
	uint32_t AVBP : 11;
	uint32_t : 5;
	uint32_t AHBP : 12;
	uint32_t : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagLTDC_BPCR tLTDC_BPCR;

    // LTDC AWCR register.
    union tagLTDC_AWCR {
      __IO uint32_t AWCR;
      __IO struct {
	uint32_t AAH : 11;
	uint32_t : 5;
	uint32_t AAW : 12;
	uint32_t : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagLTDC_AWCR tLTDC_AWCR;

    // LTDC TWCR register.
    union tagLTDC_TWCR {
      __IO uint32_t TWCR;
      __IO struct {
	uint32_t TOTALH : 11;
	uint32_t : 5;
	uint32_t TOTALW : 12;
	uint32_t : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagLTDC_TWCR tLTDC_TWCR;

    union tagLTDC_GCR {
      __IO uint32_t GCR;
      __IO struct {
	uint32_t LTDCEN : 1;
	uint32_t : 3;
	uint32_t DBW : 3;
	uint32_t : 1;
	uint32_t DGW : 3;
	uint32_t : 1;
	uint32_t DRW : 3;
	uint32_t : 1;
	uint32_t DEN : 1;
	uint32_t : 11;
	uint32_t PCPOL : 1;
	uint32_t DEPOL : 1;
	uint32_t VSPOL : 1;
	uint32_t HSPOL : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagLTDC_GCR tLTDC_GCR;

    // LTDC SRCR register.
    union tagLTDC_SRCR {
      __IO uint32_t SRCR;
      __IO struct {
	uint32_t IMR : 1;
	uint32_t VBR : 1;
	uint32_t : 30;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagLTDC_SRCR tLTDC_SRCR;

    // LTDC BCCR register.
    union tagLTDC_BCCR {
      __IO uint32_t BCCR;
      __IO struct {
	uint32_t BCBLUE : 8;
	uint32_t BCGREEN : 8;
	uint32_t BCRED : 8;
	uint32_t : 8;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagLTDC_BCCR tLTDC_BCCR;

    // LTDC IER register.
    union tagLTDC_IER {
      __IO uint32_t IER;
      __IO struct {
	uint32_t LIE : 1;
	uint32_t FUIE : 1;
	uint32_t TERRIE : 1;
	uint32_t RRIE : 1;
	uint32_t : 28;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagLTDC_IER tLTDC_IER;

    // LTDC ISR register.
    union tagLTDC_ISR {
      __IO uint32_t ISR;
      __IO struct {
	uint32_t LIF : 1;
	uint32_t FUIF : 1;
	uint32_t TERRIF : 1;
	uint32_t RRIF : 1;
	uint32_t : 28;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagLTDC_ISR tLTDC_ISR;

    // LTDC ICR registers.
    union tagLTDC_ICR {
      __IO uint32_t ICR;
      __IO struct {
	uint32_t CLIF : 1;
	uint32_t CFUIF : 1;
	uint32_t CTERRIF : 1;
	uint32_t CRRIF : 1;
	uint32_t : 28;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagLTDC_ICR tLTDC_ICR;

    // LTDC LIPCR register.
    union tagLTDC_LIPCR {
      __IO uint32_t LIPCR;
      __IO struct {
	uint32_t LIPOS : 11;
	uint32_t : 21;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagLTDC_LIPCR tLTDC_LIPCR;

    // LTDC CPSR register.
    union tagLTDC_CPSR {
      __IO uint32_t CPSR;
      __IO struct {
	uint32_t CYPOS : 16;
	uint32_t CXPOS : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagLTDC_CPSR tLTDC_CPSR;

    // LTDC CDSR register.
    union tagLTDC_CDSR {
      __IO uint32_t CDSR;
      __IO struct {
	uint32_t VDES : 1;
	uint32_t HDES : 1;
	uint32_t VSYNCS : 1;
	uint32_t HSYNCS : 1;
	uint32_t : 28;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagLTDC_CDSR tLTDC_CDSR;

    // LTDC LxCR registers.
    union tagLTD_LCR {
      __IO uint32_t LCR;
      __IO struct {
	uint32_t LEN : 1;
	uint32_t COLKEN : 1;
	uint32_t : 2;
	uint32_t CLUTEN : 1;
	uint32_t : 27;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagLTDC_LCR tLTDC_LCR;

    // LTDC LxWHPCR registers.
    union tagLTDC_LWHPCR {
      __IO uint32_t LWHPCR;
      __IO struct {
	uint32_t WHSTPOS : 12;
	uint32_t : 4;
	uint32_t WHSPPOS : 12;
	uint32_t : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagLTDC_LWHPCR tLTDC_LWHPCR;

    // LTDC LWVPCR register.
    union tagLTDC_LWVPCR {
      __IO uint32_t LWVPCR;
      __IO struct {
	uint32_t WVSTPOS : 11;
	uint32_t : 5;
	uint32_t WVSPPOS : 11;
	uint32_t : 5;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagLTDC_LWVPCR tLTDC_LWVPCR;

    // LTDC LxCKCR register.
    union tagLTDC_LCKCR {
      __IO uint32_t LCKCR;
      __IO struct {
	uint32_t CKBLUE : 8;
	uint32_t CKGREEN: 8;
	uint32_t CKRED : 8;
	uint32_t : 8;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagLTDC_LCKCR tLTDC_LCKCR;

    // LTDC LxPFCR  register.
    union tagLTDC_LPFCR {
      __IO uint32_t LPFCR;
      __IO struct {
	uint32_t PF : 3;
	uint32_t : 29;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagLTDC_LPFCR tLTDC_LPFCR;

    // LTDC LxCACR register.
    union tagLTDC_LCACR {
      __IO uint32_t LCACR;
      __IO struct {
	uint32_t CONSTA : 8;
	uint32_t : 24;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagLTDC_LCACR tLTDC_LCACR;

    // LTDC LxDCCR register.
    union tagLTDC_LDCCR {
      __IO uint32_t LDCCR;
      __IO struct {
	uint32_t DCBLUE : 8;
	uint32_t DCGREEN : 8;
	uint32_t DCRED : 8;
	uint32_t DCALPHA: 8;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagLTDC_LDCCR tLTDC_LDCCR;

    // LTDC LxBFCR register.
    union tagLTDC_LBFCR {
      __IO uint32_t LBFCR;
      __IO struct {
	uint32_t BF2 : 3;
	uint32_t : 5;
	uint32_t BF1 : 3;
	uint32_t : 21;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagLTDC_LBFCR tLTDC_LBFCR;

    // LTDC LxCFBAR register.
    union tagLTDC_LCFBAR {
      __IO uint32_t LCFBAR;
      __IO uint32_t CFBADD;
    } __attribute__ ((packed));

    typedef __IO union tagLTDC_LCFBAR tLTDC_LCFBAR;

    // LTDC LxCFBLR register.
    union tagLTDC_LCFBLR {
      __IO uint32_t LCFBLR;
      struct {
	uint32_t CFBLL : 13;
	uint32_t : 3;
	uint32_t CFBP : 13;
	uint32_t : 3;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagLTDC_LCFBLR tLTDC_LCFBLR;

    // LTDC LxCFBLNR register.
    union tagLTDC_LCFBLNR {
      __IO uint32_t LCFBLNR;
      __IO struct {
	uint32_t CFBLNBR : 11;
	uint32_t : 21;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagLTDC_LCFBLNR tLTDC_LCFBLNR;

    // LTDC LxCLUTWR register.
    union tagLTDC_LCLUTWR {
      __IO uint32_t LCLUTWR;
      __IO struct {
	uint32_t BLUE : 8;
	uint32_t GREEN : 8;
	uint32_t RED : 8;
	uint32_t CLUTADD : 8;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagLTDC_LCLUTWR tLTDC_LCLUTWR;

    // LTDC device class.
    class LTDC : public DEVICE::device
    {
    public:
      LTDC(const uint32_t &nBase = 0);
      LTDC(const LTDC &);
      ~LTDC();

    public:
      LTDC &operator=(const LTDC &);

    public:
      tLTDC_SSCR *getSSCR(void);
      tLTDC_BPCR *getBPCR(void);
      tLTDC_AWCR *getAWCR(void);
      tLTDC_TWCR *getTWCR(void);
      tLTDC_GCR *getGCR(void);
      tLTDC_SRCR *getSRCR(void);
      tLTDC_BCCR *getBCCR(void);
      tLTDC_IER *getIER(void);
      tLTDC_ISR *getISR(void);
      tLTDC_ICR *getICR(void);
      tLTDC_LIPCR *getLIPCR(void);
      tLTDC_CPSR *getCPSR(void);
      tLTDC_CDSR *getCDSR(void);
      tLTDC_LCR *getLxCR(const int &);
      tLTDC_LWHPCR *getLxWHPCR(const int &);
      tLTDC_LWVPCR *getLxWVPCR(const int &);
      tLTDC_LCKCR *getLxCKCR(const int &);
      tLTDC_LPFCR *getLxPFCR(const int &);
      tLTDC_LCACR *getLxCACR(const int &);
      tLTDC_LDCCR *getLxDCCR(const int &);
      tLTDC_LBFCR *getLxBFCR(const int &);
      tLTDC_LCFBAR *getLxCFBAR(const int &);
      tLTDC_LCFBLR *getLxCFBLR(const int &);
      tLTDC_LCFBLNR *getLxCFBLNR(const int &);
      tLTDC_LCLUTWR *getLxCLUTWR(const int &);

    public:
      bool init(const uint16_t & = 0x0002,				\
		const uint16_t & = 0x000a,				\
		const uint16_t & = 0x0002,				\
		const uint16_t & = 0x0014,				\
		const uint16_t & = 0,					\
		const uint16_t & = 0,					\
		const uint16_t & = 0,					\
		const uint16_t & = 0,					\
		//
		const uint8_t & = 0,					\
		const uint8_t & = 0,					\
		const uint8_t & = 0,					\
		//
		const tFunctionalState & = DISABLE,	\
		//
		const tLogicLevel & = LOW,				\
		const tLogicLevel & = LOW,				\
		const tLogicLevel & = LOW,				\
		const tLogicLevel & = LOW,
		//
		const uint8_t & = 0,					\
		const uint8_t & = 0,					\
		const uint8_t & = 0,					\
		//
		const tFunctionalState & = DISABLE,			\
		const tFunctionalState & = DISABLE,			\
		const tFunctionalState & = DISABLE,			\
		const tFunctionalState & = DISABLE,			\
		//
		const uint16_t & = 0,		\
		//
		const tLogicLevel & = LOW,				\
		const tLogicLevel & = LOW,				\
		const tLogicLevel & = LOW,				\
		const tLogicLevel & = LOW,				\
		//
		std::array< tFunctionalState, 2 > const & = { DISABLE, DISABLE }, \
		std::array< tFunctionalState, 2 > const & = { DISABLE, DISABLE }, \
		std::array< tFunctionalState, 2 > const & = { DISABLE, DISABLE }, \
		//
		std::array< uint16_t, 2 > const & = { 0, 0 },		\
		std::array< uint16_t, 2 > const & = { 0, 0 },		\
		std::array< uint16_t, 2 > const & = { 0, 0 },		\
		std::array< uint16_t, 2 > const & = { 0, 0 },		\
		//
		std::array< uint8_t, 2 > const & = { 0, 0 },		\
		std::array< uint8_t, 2 > const & = { 0, 0 },		\
		std::array< uint8_t, 2 > const & = { 0, 0 },		\
		std::array< uint8_t, 2 > const & = { 0, 0 },		\
		std::array< uint8_t, 2 > const & = { 0, 0 },		\
		std::array< uint8_t, 2 > const & = { 0, 0 },		\
		std::array< uint8_t, 2 > const & = { 0, 0 },		\
		std::array< uint8_t, 2 > const & = { 0, 0 },		\
		std::array< uint8_t, 2 > const & = { 0, 0 },		\
		std::array< uint8_t, 2 > const & = { 0, 0 },		\
		std::array< uint8_t, 2 > const & = { 0, 0 },		\
		//
		std::array< uint32_t, 2 > const & = { 0, 0 },		\
		//
		std::array< uint16_t, 2 > const & = { 0, 0 },		\
		std::array< uint16_t, 2 > const & = { 0, 0 },		\
		std::array< uint16_t, 2 > const & = { 0, 0 },		\
		//
		std::array< uint8_t, 2 > const & = { 0, 0 },		\
		std::array< uint8_t, 2 > const & = { 0, 0 },		\
		std::array< uint8_t, 2 > const & = { 0, 0 },		\
		std::array< uint8_t, 2 > const & = { 0, 0 });
      int deinit(void);
      bool enableInterrupt(const uint32_t &);
      int getBackgroundColor(uint8_t &, uint8_t &, uint8_t &);
      int setBackgroundColor(const uint8_t &, const uint8_t &, const uint8_t &);

    private:
      tLTDC_SSCR *m_pSSCR;
      tLTDC_BPCR *m_pBPCR;
      tLTDC_AWCR *m_pAWCR;
      tLTDC_TWCR *m_pTWCR;
      tLTDC_GCR *m_pGCR;
      tLTDC_SRCR *m_pSRCR;
      tLTDC_BCCR *m_pBCCR;
      tLTDC_IER *m_pIER;
      tLTDC_ISR *m_pISR;
      tLTDC_ICR *m_pICR;
      tLTDC_LIPCR *m_pLIPCR;
      tLTDC_CPSR *m_pCPSR;
      tLTDC_CDSR *m_pCDSR;
      std::array< tLTDC_LCR *, 2 > m_sLxCR;
      std::array< tLTDC_LWHPCR *, 2 > m_sLxWHPCR;
      std::array< tLTDC_LWVPCR *, 2 > m_sLxWVPCR;
      std::array< tLTDC_LCKCR *, 2 > m_sLxCKCR;
      std::array< tLTDC_LPFCR *, 2 > m_sLxPFCR;
      std::array< tLTDC_LCACR *, 2 > m_sLxCACR;
      std::array< tLTDC_LDCCR *, 2 > m_sLxDCCR;
      std::array< tLTDC_LBFCR *, 2 > m_sLxBFCR;
      std::array< tLTDC_LCFBAR *, 2 > m_sLxCFBAR;
      std::array< tLTDC_LCFBLR *, 2 > m_sLxCFBLR;
      std::array< tLTDC_LCFBLNR *, 2 > m_sLxCFBLNR;
      std::array< tLTDC_LCLUTWR *, 2 > m_sLxCLUTWR;
    };

  }

#ifdef __cplusplus
}
#endif

#endif // __STM32H7XX_LTDC_HPP

// end of stm32h7xx_ltdc.hpp file.
