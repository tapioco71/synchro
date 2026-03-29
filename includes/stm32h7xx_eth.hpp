//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_eth.hpp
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

#ifndef __STM32H7XX_ETH_HPP
#define __STM32H7XX_ETH_HPP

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

#ifdef __cplusplus
extern "C" {
#endif

#define ETH_BASE 0x00008000
#define ETH_MAC_BASE 0x00000000
#define ETH_MMC_BASE 0x00000700
#define ETH_MTL_BASE 0x00000c00
#define ETH_DMA_BASE 0x00001000

  namespace ETH {

    enum tagETHRegistersOffsets {
      // DMA registers.
      ETH_DMAMR = 0x000,
      ETH_DMASBMR = 0x004,
      ETH_DMAISR = 0x008,
      ETH_DMADSR = 0x00c,
      ETH_DMACCR = 0x100,
      ETH_DMACTXCR = 0x104,
      ETH_DMACRXCR = 0x108,
      ETH_DMACTXDLAR = 0x114,
      ETH_DMACRXDLAR = 0x11c,
      ETH_DMACTXDTPR = 0x120,
      ETH_DMACRXDTPR = 0x128,
      ETH_DMACRXRLR = 0x130,
      ETH_DMACIER = 0x134,
      ETH_DMACRXIWTR = 0x138,
      ETH_DMACCARXDR = 0x14c,
      ETH_DMACCATXBR = 0x154,
      ETH_DMACSR = 0x160,
      ETH_DMACMFCR = 0x16c,
      // MTL registers.
      ETH_MTLOMR = 0x000,
      ETH_MTLISR = 0x020,
      ETH_MTLTXQOMR = 0x100,
      ETH_MTLTXQUR = 0x104,
      ETH_MTLTXQDR = 0x108,
      ETH_MTLQICSR = 0x12c,
      ETH_MTLRXQOMR = 0x130,
      ETH_MTLRXQMPO = 0x134,
      ETH_MTLRXQDR = 0x138,
      // MAC registers.
      ETH_MACCR = 0x000,
      ETH_MACECR = 0x004,
      ETH_MACPFR = 0x008,
      ETH_MACWTR = 0x00c,
      ETH_MACHT0R = 0x010,
      ETH_MACHT1R = 0x014,
      ETH_MACVTR = 0x050,
      ETH_MACVHTR = 0x58,
      ETH_MACVIR = 0x060,
      ETH_MACIVIR = 0x064,
      ETH_MACQTXFCR = 0x070,
      ETH_MACRXFCR = 0x090,
      ETH_MACISR = 0x0b0,
      ETH_MACIER = 0x0b4,
      ETH_MACRXTXSR = 0x0b8,
      ETH_MACPCSR = 0x0c0,
      ETH_MACRWKPFR = 0x0c4,
      ETH_MACLCSR = 0x0d0,
      ETH_MACLTCR = 0x0d4,
      ETH_MACLETR = 0x0d8,
      ETH_MAC1USTCR = 0x0dc,
      ETH_MACVR = 0x110,
      ETH_MACDR = 0x114,
      ETH_MACHWF0R = 0x11c,
      ETH_MACHWF1R = 0x120,
      ETH_MACHWF2R = 0x124,
      ETH_MACHWF3R = 0x128,
      ETH_MACMDIOAR = 0x200,
      ETH_MACMDIODR = 0x204,
      ETH_MACARPAR = 0x210,
      ETH_MACCSRSWCR = 0x230,
      ETH_MACA0HR = 0x300,
      ETH_MACA0LR = 0x304,
      ETH_MACA1HR = 0x308,
      ETH_MACA1LR = 0x30c,
      ETH_MACA2HR = 0x310,
      ETH_MACA2LR = 0x314,
      ETH_MACA3HR = 0x318,
      ETH_MACA3LR = 0x31c,
      // MMC registers
      ETH_MMC_CONTROL = 0x000,
      ETH_MMC_RX_INTERRUPT = 0x004,
      ETH_MMC_TX_INTERRUPT = 0x008
    };

    typedef enum tagETHRegistersOffsets tETHRegistersOffsets;

    // ETH registers.
    // DMA device.
    // DMAMR register.
    union tagETH_DMAMR {
      __IO uint32_t DMAMR;
      __IO struct {
	uint32_t SWR : 1;
	uint32_t DA : 1;
	uint32_t : 9;
	uint32_t TXPR : 1;
	uint32_t PR : 3;
	uint32_t : 1;
	uint32_t INTM : 2;
	uint32_t : 14;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_DMAMR tETH_DMAMR;

    // DMASBMR register.
    union tagETH_DMASBMR {
      __IO uint32_t DMASBMR;
      __IO struct {
	uint32_t FB : 1;
	uint32_t : 11;
	uint32_t AAL : 1;
	uint32_t : 1;
	uint32_t MB : 1;
	uint32_t RB : 1;
	uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_DMASBMR tETH_DMASBMR;

    // DMAISR register.
    union tagETH_DMAISR {
      __IO uint32_t DMAISR;
      __IO struct {
	uint32_t DC0IS : 1;
	uint32_t : 15;
	uint32_t MTLIS : 1;
	uint32_t MACIS : 1;
	uint32_t : 14;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_DMAISR tETH_DMAISR;

    // DMADSR register.
    union tagETH_DMADSR {
      __IO uint32_t DMADSR;
      __IO struct {
	uint32_t AXWHSTS : 1;
	uint32_t : 7;
	uint32_t RPS0 : 4;
	uint32_t TPS0 : 4;
	uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_DMADSR tETH_DMADSR;

    // DMACCR register.
    union tagETH_DMACCR {
      __IO uint32_t DMACCR;
      __IO struct {
	uint32_t MSS : 14;
	uint32_t : 2;
	uint32_t PBLX8 : 1;
	uint32_t : 1;
	uint32_t DSL : 3;
	uint32_t : 11;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_DMACCR tETH_DMACCR;

    // DMACTXCR register.
    union tagETH_DMACTXCR {
      __IO uint32_t DMACTXCR;
      __IO struct {
	uint32_t ST : 1;
	uint32_t : 3;
	uint32_t OSF : 1;
	uint32_t : 7;
	uint32_t TSE : 1;
	uint32_t : 3;
	uint32_t TXPBL : 6;
	uint32_t : 10;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_DMACTXCR tETH_DMACTXCR;

    // DMACRXCR rregister.
    union tagETH_DMACRXCR {
      __IO uint32_t DMACRXCR;
      __IO struct {
	uint32_t SR : 1;
	uint32_t RBSZ : 14;
	uint32_t RXPBL : 6;
	uint32_t : 9;
	uint32_t RPS : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_DMACRXCR tETH_CRXCR;

    // DMACTXDLAR register.
    union tagETH_DMACTXDLAR {
      __IO uint32_t DMACTXDLAR;
      __IO uint32_t TDESLA : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_DMACTXDLAR tETH_DMACTXDLAR;

    // DMACRXDLAR register.
    union tagETH_DMACRXDLAR {
      __IO uint32_t DMACRXDLAR;
      __IO uint32_t RDESLA : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_DMACRXDLAR tETH_DMACRXDLAR;

    // DMACTXDTPR register.
    union tagETH_DMACTXDTPR {
      __IO uint32_t DMACTXDTPR;
      __IO uint32_t TDT : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_DMACTXDTPR tETH_DMACTXDTPR;

    // DMACRXDTPR register.
    union tagETH_DMACRXDTPR {
      __IO uint32_t DMACRXDTPR;
      __IO uint32_t RDT : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_DMACRXDTPR tDMACRXDTPR;

    // DMACTXRLR register.
    union tagETH_DMACTXRLR {
      __IO uint32_t DMACTXRLR;
      __IO struct {
	uint32_t TDRL : 10;
	uint32_t : 22;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_DMACTXRLR tETH_DMACTXRLR;

    // DMACRXRLR register.
    union tagETH_DMACRXRLR {
      __IO uint32_t DMACRXRLR;
      __IO struct {
	uint32_t RDRL : 10;
	uint32_t : 6;
	uint32_t ARBS : 8;
	uint32_t : 8;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_DMACRXRLR tETH_DMACRXRLR;

    // DMACIER register.
    union tagETH_DMACIER {
      __IO uint32_t DMACIER;
      __IO struct {
	uint32_t TIE : 1;
	uint32_t TXSE : 1;
	uint32_t TBUE : 1;
	uint32_t : 3;
	uint32_t RIE : 1;
	uint32_t RBUE : 1;
	uint32_t RSE : 1;
	uint32_t RWTE : 1;
	uint32_t ETIE : 1;
	uint32_t ERIE : 1;
	uint32_t FBEE : 1;
	uint32_t CDEE : 1;
	uint32_t AIE : 1;
	uint32_t NIE : 1;
	uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_DMACIER tETH_DMACIER;

    // DMACRXIWTR register.
    union tagETH_DMACRXIWTR {
      __IO uint32_t DMACRXIWTR;
      __IO struct {
	uint32_t RWT : 8;
	uint32_t : 8;
	uint32_t RWTU : 2;
	uint32_t : 14;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_DMACRXIWTR tETH_DMACRXIWTR;

    // DMACCATXDR register.
    union tagETH_DMACCATXDR {
      __IO uint32_t DMACCATXDR;
      __IO uint32_t CURTDESAPTR;
    } __attribute__ ((packed));

    typedef __IO union tagETH_DMACCATXDR tETH_DMACCATXDR;

    // DMACCARXDR register.
    union tagETH_DMACCARXDR {
      __IO uint32_t DMACCARXDR;
      __IO uint32_t CURRDESAPTR : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_DMACCARXDR tETH_DMACCARXDR;

    // DMACCATXBR register.
    union tagETH_DMACCATXBR {
      __IO uint32_t DMACCATXBR;
      __IO uint32_t CURTBUFAPTR : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACCATXBR tETH_MACCATXBR;

    // DMACCARXBR register.
    union tagETH_DMACCARXBR {
      __IO uint32_t DMACCARXBR;
      __IO uint32_t CURRBUFAPTR : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_DMACCARXBR tETH_DMACCARXBR;

    // DMACSR register.
    union tagETH_DMACSR {
      __IO uint32_t DMACSR;
      __IO struct {
	uint32_t TI : 1;
	uint32_t TPS : 1;
	uint32_t TBU : 1;
	uint32_t : 3;
	uint32_t RI : 1;
	uint32_t RBU : 1;
	uint32_t RPS : 1;
	uint32_t RWT : 1;
	uint32_t ETI : 1;
	uint32_t ERI : 1;
	uint32_t FBE : 1;
	uint32_t CDE : 1;
	uint32_t AIS : 1;
	uint32_t NIS : 1;
	uint32_t TEB : 3;
	uint32_t REB : 3;
	uint32_t : 10;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_DMACSR tETH_DMACSR;

    // DMACMFCR register.
    union tagETH_DMACMFCR {
      __IO uint32_t DMACMFCR;
      __IO struct {
	uint32_t MFC : 11;
	uint32_t : 4;
	uint32_t MFCO : 1;
	uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_DMACMFCR tETH_DMACMFCR;

    // MTL device.
    // MTLOMR register.
    union tagETH_MTLOMR {
      __IO uint32_t MTLOMR;
      __IO struct {
	uint32_t : 1;
	uint32_t DTXSTS : 1;
	uint32_t : 6;
	uint32_t CNTPRST : 1;
	uint32_t CNTCLR : 1;
	uint32_t : 22;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MTLOMR tETH_MTLOMR;

    // MTLISR register.
    union tagETH_MTLISR {
      __IO uint32_t MTLISR;
      __IO struct {
	uint32_t Q0IS : 1;
	uint32_t : 31;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MTLISR tETH_MTLISR;

    // MTLTXQOMR register.
    union tagETH_MTLTXQOMR {
      __IO uint32_t MTLTXQOMR;
      __IO struct {
	uint32_t FTQ : 1;
	uint32_t TSF : 1;
	uint32_t TXQEN : 2;
	uint32_t TTC : 3;
	uint32_t : 9;
	uint32_t TQS : 3;
	uint32_t : 13;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MTLTXQOMR tETH_MTLTXQOMR;

    // MTLTXQUR register.
    union tagETH_MTLTXQUR {
      __IO uint32_t MTLTXQUR;
      __IO struct {
	uint32_t UFFRMCNT : 11;
	uint32_t UFCNTOVF : 1;
	uint32_t : 20;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MTLTXQUR tETH_MTLTXQUR;

    // MTLTXQDR register.
    union tagETH_MTLTXQDR {
      __IO uint32_t MTLTXQDR;
      __IO struct {
	uint32_t TXQPAUSED : 1;
	uint32_t TRCSTS : 2;
	uint32_t TWCSTS : 1;
	uint32_t TXQSTS : 1;
	uint32_t TXSTSFSTS : 1;
	uint32_t : 10;
	uint32_t PTXQ : 3;
	uint32_t : 1;
	uint32_t STXSTSF : 3;
	uint32_t : 9;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MTLTXQDR tETH_MTLXQDR;

    // MTLQICSR register.
    union tagETH_MTLQICSR {
      __IO uint32_t MTLQICSR;
      __IO struct {
	uint32_t TXUNFIS : 1;
	uint32_t : 7;
	uint32_t TXUIE : 1;
	uint32_t : 7;
	uint32_t RXOVFIS : 1;
	uint32_t : 7;
	uint32_t RXOIE : 1;
	uint32_t : 7;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MTLQICSR tETH_MTLQICSR;

    // MTLRXQOMR register.
    union tagETH_MTLRXQOMR {
      __IO uint32_t MTLRXQOMR;
      __IO struct {
	uint32_t RTC : 2;
	uint32_t : 1;
	uint32_t FUP : 1;
	uint32_t FEP : 1;
	uint32_t RSF : 1;
	uint32_t DIS_TCP_EF : 1;
	uint32_t : 13;
	uint32_t RQS : 3;
	uint32_t : 9;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MTLRXQOMR tETH_MTLRXQOMR;

    // MTLRXQMPOCR register.
    union tagETH_MTLRXQMPOCR {
      __IO uint32_t MTLRXQMPOCR;
      __IO struct {
	uint32_t OVFPKTCNT : 11;
	uint32_t OVFCNTOVF : 1;
	uint32_t : 4;
	uint32_t MISPKTCNT : 11;
	uint32_t MISCNTOVF : 1;
	uint32_t : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MTLRXQMPOCR tETH_MTLRXQMPOCR;

    // MTLRXQDR register.
    union tagETH_MTLRXQDR {
      __IO uint32_t MTLRXQDR;
      __IO struct {
	uint32_t RWCSTS : 1;
	uint32_t RRCSTS : 2;
	uint32_t : 1;
	uint32_t RXQSTS : 2;
	uint32_t : 10;
	uint32_t PRXQ : 14;
	uint32_t : 2;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MTLRXQDR tETH_MTLRXQDR;

    // MAC device.
    // MACCR register.
    union tagETH_MACCR {
      __IO uint32_t MACCR;
      __IO struct {
	uint32_t RE : 1;
	uint32_t TE : 1;
	uint32_t PRELEN : 2;
	uint32_t DC : 1;
	uint32_t BL : 2;
	uint32_t : 1;
	uint32_t DR : 1;
	uint32_t DCRS : 1;
	uint32_t DO : 1;
	uint32_t ECRSFD : 1;
	uint32_t LM : 1;
	uint32_t DM : 1;
	uint32_t FES : 1;
	uint32_t : 1;
	uint32_t JE : 1;
	uint32_t JD : 1;
	uint32_t : 1;
	uint32_t WD : 1;
	uint32_t ACS : 1;
	uint32_t CST : 1;
	uint32_t S2KP : 1;
	uint32_t GPSLCE : 1;
	uint32_t IPG : 3;
	uint32_t IPC : 1;
	uint32_t SARC : 3;
	uint32_t ARPEN : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACCR tETH_MACCR;

    // MACECR register.
    union tagETH_MACECR {
      __IO uint32_t MACECR;
      __IO struct {
	uint32_t GPSL : 14;
	uint32_t : 2;
	uint32_t DCRCC : 1;
	uint32_t SPEN : 1;
	uint32_t USP : 1;
	uint32_t : 5;
	uint32_t EIPGEN : 1;
	uint32_t EIPG : 5;
	uint32_t : 2;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACECR tETH_MACECR;

    // MACPFR register.
    union tagETH_MACPFR {
      __IO uint32_t MACPFR;
      __IO struct {
	uint32_t PR : 1;
	uint32_t HUC : 1;
	uint32_t HMC : 1;
	uint32_t DAIF : 1;
	uint32_t PM : 1;
	uint32_t DBF : 1;
	uint32_t PCF : 2;
	uint32_t SAIF : 1;
	uint32_t SAF : 1;
	uint32_t HPF : 1;
	uint32_t : 5;
	uint32_t VTFE : 1;
	uint32_t : 3;
	uint32_t IPFE : 1;
	uint32_t DNTU : 1;
	uint32_t : 9;
	uint32_t RA : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACPFR tETH_MACPFR;

    // MACWTR register.
    union tagETH_MACWTR {
      __IO uint32_t MACWTR;
      __IO struct {
	uint32_t WTO : 4
	uint32_t : 4;
	uint32_t PWE : 1;
	uint32_t : 23;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACWTR tETH_MACWTR;

    // MACHT0R register.
    union tagETH_MACHT0R {
      __IO uint32_t MACHT0R;
      __IO uint32_t HT31T0 : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACHT0R tETH_MACHT0R;

    // MACHT1R register.
    union tagETH_MACHT1R {
      __IO uint32_t MACHT1R;
      __IO uint32_t HT63T32 : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACHT1R tETH_MACHT1R;

    // MACVTR register.
    union tagETH_MACVTR {
      __IO uint32_t MACVTR;
      __IO struct {
	uint32_t VL : 16;
	uint32_t ETV : 1;
	uint32_t VTM : 1;
	uint32_t ESVL : 1;
	uint32_t ERSVLM : 1;
	uint32_t DOVLTC : 1;
	uint32_t EVLS : 2;
	uint32_t : 1;
	uint32_t EVLRXS : 1;
	uint32_t VTHM : 1;
	uint32_t EDVLP : 1;
	uint32_t ERIVLT : 1;
	uint32_t EIVLS : 2;
	uint32_t : 1;
	uint32_t EIVLRXS : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACVTR tETH_MACVTR;

    // MACVHTR register.
    union tagETH_MACVHTR {
      __IO uint32_t MACVHTR;
      __IO struct {
	uint32_t VLHT : 16;
	uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACVHTR tETH_NACVHTR;

    // MACVIR register.
    union tagETH_MACVIR {
      __IO uint32_t MACVIR;
      __IO struct {
	uint32_t VLT : 16;
	uint32_t VLC : 2;
	uint32_t VLP : 1;
	uint32_t CSVL : 1;
	uint32_t VLTI : 1;
	uint32_t : 11;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACVIR tETH_MACVIR;

    // MACIVIR register.
    union tagETH_MACIVIR {
      __IO uint32_t MACIVIR;
      __IO struct {
	uint32_t VLT : 16;
	uint32_t VLC : 2;
	uint32_t VLP : 1;
	uint32_t CSVL : 1;
	uint32_t VLTI : 1;
	uint32_t : 11;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACVIR tETH_MACVIR;

    // MACQTXFCR register.
    union tagETH_MACQTXCFR {
      __IO uint32_t MACQTXFCR;
      __IO struct {
	uint32_t FCB_BPA : 1;
	uint32_t TFE : 1;
	uint32_t : 2;
	uint32_t PLT : 3;
	uint32_t DZPQ : 1;
	uint32_t : 8;
	uint32_t PT : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACQTXCFR tETH_MACQTXCFR;

    // MACRXFCR register.
    union tagETH_MACRXFCR {
      __IO uint32_t MACRXFCR;
      __IO struct {
	uint32_t RFE : 1;
	uint32_t UP : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACRXFCR tETH_MACRXFCR;

    // MACISR register.
    union tagETH_MACISR {
      __IO uint32_t MACISR;
      __IO struct {
	uint32_t : 3;
	uint32_t PHYIS : 1;
	uint32_t PMTIS : 1;
	uint32_t LPIS : 1;
	uint32_t : 2;
	uint32_t MMCIS : 1;
	uint32_t MMCRXIS : 1;
	uint32_t MMCTXIS : 1;
	uint32_t : 1;
	uint32_t TSIS : 1;
	uint32_t TXSTSIS : 1;
	uint32_t RXSTSIS : 1;
	uint32_t : 17;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACISR tETH_MACISR;

    // MACIER register.
    union tagETH_MACIER {
      __IO uint32_t MACIER;
      __IO struct {
	uint32_t : 3;
	uint32_t PHYIE : 1;
	uint32_t PMTIE : 1;
	uint32_t LPIE : 1;
	uint32_t : 6;
	uint32_t TSIE : 1;
	uint32_t TXSTSIE : 1;
	uint32_t RXSTSIE : 1;
	uint32_t : 17;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACIER tETH_MACIER;

    // MACRXTXSR register.
    union tagETH_MACRXTXSR {
      __IO uint32_t MACRXTXSR;
      __IO struct {
	uint32_t TJT : 1;
	uint32_t NCARR : 1;
	uint32_t LCARR : 1;
	uint32_t EXDEF : 1;
	uint32_t LCOL : 1;
	uint32_t EXCOL : 1;
	uint32_t : 2;
	uint32_t RWT : 1;
	uint32_t : 23;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACRXTXSR tETH_MACRXTXSR;

    // MACPCSR register.
    union tagETH_MACPCSR {
      __IO uint32_t MACPCSR;
      __IO struct {
	uint32_t PWRDWN : 1;
	uint32_t MGKPKTEN : 1;
	uint32_t RWKPKTEN : 1;
	uint32_t : 2;
	uint32_t MGKPRCVD : 1;
	uint32_t RWKPRCVD : 1;
	uint32_t : 2;
	uint32_t GLBLUCAST : 1;
	uint32_t RWKPFE : 1;
	uint32_t : 13;
	uint32_t RWKPTR : 5;
	uint32_t : 2;
	uint32_t RWKFILTRST : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACPCSR tETH_MACPCSR;

    // MACRWKPFR register.
    union tagETH_MACRWKPFR {
      __IO uint32_t MACRWKPFR;
      __IO uint32_t RWPF : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACRWKPFR tETH_MACRWKPFR;

    // MACLCSR register.
    union tagETH_MACLCSR {
      __IO uint32_t MCLCSR;
      __IO struct {
	uint32_t TLPIEN : 1;
	uint32_t TLPIEX : 1;
	uint32_t RLPIEN : 1;
	uint32_t RLPIEX : 1;
	uint32_t : 4;
	uint32_t TLPIST : 1;
	uint32_t RLPIST : 1;
	uint32_t : 6;
	uint32_t LPIEN :1;
	uint32_t PLS : 1;
	uint32_t : 1;
	uint32_t LPITXA : 1;
	uint32_t LPITE : 1;
	uint32_t LPITCSE : 1;
	uint32_t : 10;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACLCSR tETH_MACLCSR;

    // MACLTCR register.
    union tagETH_MACLTCR {
      __IO uint32_t MACLTCR;
      __IO struct {
	uint32_t TWT : 16;
	uint32_t LST : 10;
	uint32_t : 6;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACLTCR tETH_MACLTCR;

    // MACLETR register.
    union tagETH_MACLETR {
      __IO uint32_t MACLETR;
      __IO struct {
	uint32_t LPIET : 20;
	uint32_t : 12;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACLETR tETH_MACLETR;

    // MAC1USTCR register.
    union tagETH_MAC1USTCR {
      __IO uint32_t MAC1USTCR;
      __IO struct {
	uint32_t TIC_1US_CNTR : 12;
	uint32_t : 20;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MAC1USTCR tETH_MAC1USTCR;

    // MACVR register.
    union tagETH_MACVR {
      __IO uint32_t MACVR;
      __IO struct {
	uint32_t SNPSVER : 8;
	uint32_t USERVER : 8;
	uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACVR tETH_MACVR;

    // MACDR register.
    union tagETH_MACDR {
      __IO uint32_t MACDR;
      __IO struct {
	uint32_t RPESTS : 1;
	uint32_t RFCFCSTS : 2;
	uint32_t : 13;
	uint32_t TPESTS : 1;
	uint32_t TFCSTS : 2;
	uint32_t : 13;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACDR tETH_MACDR;

    // MACHWF0R register.
    union tagETH_MACHWF0R {
      __IO uint32_t MACHWF0R;
      __IO struct {
	uint32_t MISEL : 1;
	uint32_t GMIISEL : 1;
	uint32_t HDSEL : 1;
	uint32_t PCSSEL : 1;
	uint32_t VLHASH : 1;
	uint32_t SMASEL : 1;
	uint32_t RWKSEL : 1;
	uint32_t MGKSEL : 1;
	uint32_t MMCSEL : 1;
	uint32_t ARPOFFSEL : 1;
	uint32_t : 2;
	uint32_t TSSEL : 1;
	uint32_t EEESEL : 1;
	uint32_t TXCOESEL : 1;
	uint32_t : 1;
	uint32_t RXCOESEL : 1;
	uint32_t : 1;
	uint32_t ADDMACADRSEL : 5;
	uint32_t MACADR32SEL : 1;
	uint32_t MACADR64SEL : 1;
	uint32_t TSSTSSEL : 2;
	uint32_t SAVLANINS : 1;
	uint32_t ACTPHYSEL : 3;
	uint32_t : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACHWF0R tETH_MACHWF0R;

    // MACHWF1R register.
    union tagETH_MACHWF1R {
      __IO uint32_t MACHWF1R;
      __IO struct {
	uint32_t RXFIFOSIZE : 5;
	uint32_t : 1;
	uint32_t TXFIFOSIZE : 5;
	uint32_t OSTEN : 1;
	uint32_t PTOEN : 1;
	uint32_t ADVTHWORD : 1;
	uint32_t ADDR64 : 2;
	uint32_t DCBEN : 1;
	uint32_t SPHEN : 1;
	uint32_t TSOEN : 1;
	uint32_t DBGMEMA : 1;
	uint32_t AVSEL : 1;
	uint32_t RAVSEL : 1;
	uint32_t : 1;
	uint32_t POUOST : 1;
	uint32_t HASHTBLSZ : 2;
	uint32_t : 1;
	uint32_t L3L4FNUM : 4;
	uint32_t : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACHWF1R tETH_MACHWF1R;

    // MACHWF2R register.
    union tagETH_MACHWF2R {
      __IO uint32_t MACHWF2R;
      __IO struct {
	uint32_t RXQCNT : 4;
	uint32_t : 2;
	uint32_t TXQCNT : 4;
	uint32_t : 2;
	uint32_t RXCHCNT : 4;
	uint32_t RDCSZ : 2;
	uint32_t TXCHCNT : 4;
	uint32_t TDCSZ : 2;
	uint32_t PPSOUTNUM : 3;
	uint32_t : 1;
	uint32_t AUXSNAPNUM : 3;
	uint32_t : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACHWF2R tETH_MACHWF2R;

    // MACHWF3R register.
    union tagETH_MACHWF3R {
      __IO uint32_t MACHWF3R;
      __IO struct {
	uint32_t NRVF : 3;
	uint32_t : 1;
	uint32_t CBTISEL : 1;
	uint32_t DVLAN : 1;
	uint32_t : 26;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACHWF3R tETH_MACHWF3R;

    // MACMDIOAR register.
    union tagETH_MACMDIOAR {
      __IO uint32_t MACMDIOAR;
      __IO struct {
	uint32_t MB : 1;
	uint32_t C45E : 1;
	uint32_t GOC : 2;
	uint32_t SKAP : 1;
	uint32_t : 3;
	uint32_t CR : 4;
	uint32_t NTC : 3;
	uint32_t : 1;
	uint32_t RDA : 5;
	uint32_t PA : 5;
	uint32_t BTB : 1;
	uint32_t PSE : 1;
	uint32_t : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACMDIOAR tETH_MACMDIOAR;

    // MACMDIODR register.
    union tagETH_MACMDIODR {
      __IO uint32_t MACMDIODR;
      __IO struct {
	uint32_t MD : 16;
	uint32_t RA : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACMDIODR tETH_MACMDIODR;

    // MACARPAR register.
    union tagETH_MACARPAR {
      __IO uint32_t MACARPAR;
      __IO uint32_t ARPPA : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACARPAR tETH_MACARPAR;

    // MACCSRSWCR register.
    union tagETH_MACCSRSWCR {
      __IO uint32_t MACCSRSWCR;
      __IO struct {
	uint32_t RCWE : 1;
	uint32_t : 7;
	uint32_t SEEN : 1;
	uint32_t : 23;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACCSRSWCR tETH_MACCSRSWCR;

    // MACA0HR register.
    union tagETH_MACA0HR {
      __IO uint32_t MACA0HR;
      __IO struct {
	uint32_t ADDRHI : 16;
	uint32_t : 15;
	uint32_t AE : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACA0HR tETH_MACA0HR;

    // MACAxLR registers.
    union tagETH_MACALR {
      __IO uint32_t MACALR;
      __IO uint32_t ADDRLO : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACALR tETH_MACALR;

    // MACAxHR rgisters.
    union tagETH_MACAHR {
      __IO uint32_t MACAHR;
      __IO struct {
	uint32_t ADDRHI : 16;
	uint32_t : 8;
	uint32_t MBC : 6;
	uint32_t SA : 1;
	uint32_t AE : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACAHR tETH_MACAHR;

    // MMC device.
    // MMC_CONTROL register.
    union tagETH_MMC_CONTROL {
      __IO uint32_t MMC_CONTROL;
      __IO struct {
	uint32_t CNTRST : 1;
	uint32_t CNTSTOPRO : 1;
	uint32_t RSTONRD : 1;
	uint32_t CNTFREEZ : 1;
	uint32_t CNTPRST : 1;
	uint32_t CNTPRSTLVL : 1;
	uint32_t : 2;
	uint32_t UCDBC : 1;
	uint32_t : 23;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MMC_CONTROL tETH_MMC_CONTROL;

    // MMC_RX_INTERUPT register.
    union tagETH_MMC_RX_INTERRUPT {
      __IO uint32_t MMC_RX_INTERRUPT;
      __IO struct {
	uint32_t : 5;
	uint32_t RXCRCERPIS : 1;
	uint32_t RXALGNERPIS : 1;
	uint32_t : 10;
	uint32_t RXUCGPIS : 1;
	uint32_t : 8;
	uint32_t RXLPIUSCIS : 1;
	uint32_t RXLPITRCIS : 1;
	uint32_t : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MMC_RX_INTERRUPT tETH_MMC_RX_INTERRUPT;

    // MMC_TX_INTERRUPT register.
    union tagETH_MMC_TX_INTERRUPT {
      __IO uint32_t MMC_TX_INTERRUPT;
      __IO struct {
	uint32_t : 14;
	uint32_t TXSCOLGPIS : 1;
	uint32_t TXMCOLGPIS : 1;
	uint32_t : 5;
	uint32_t TXGPKTIS : 1;
	uint32_t : 4;
	uint32_t TXLPIUSCIS : 1;
	uint32_t TXLPITRCIS : 1;
	uint32_t : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MMC_TX_INTERRUPT tETH_MMC_TX_INTERRUPT;

    // MMC_RX_INTERRUPT_MASK register.
    union tagETH_MMC_RX_INTERRUPT_MASK {
      __IO uint32_t MMC_RX_INTERRUPT_MASK;
      __IO struct {
	uint32_t : 5;
	uint32_t RXCRCERPIM : 1;
	uint32_t RXALGNERPIM : 1;
	uint32_t : 10;
	uint32_t RXUCGPIM : 1;
	uint32_t : 8;
	uint32_t RXLPIUSCIM : 1;
	uint32_t RXLPITRCIM : 1;
	uint32_t : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MMC_RX_INTERRUPT_MASK tETH_MMC_RX_INTERRUPT_MASK;

    // MMC_TX_INTERRUPT_MASK register.
    union tagETH_MMC_TX_INTERRUPT_MASK {
      __IO uint32_t MMC_TX_INTERRUPT_MASK;
      __IO struct {
	uint32_t : 14;
	uint32_t TXSCOLGPIM : 1;
	uint32_t TXMCOLGPIM : 1;
	uint32_t : 5;
	uint32_t TXGPKTIM : 1;
	uint32_t : 4;
	uint32_t TXLPIUSCIM : 1;
	uint32_t TXLPITRCIM : 1;
	uint32_t : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MMC_TX_INTERRUPT_MASK tETH_MMC_TX_INTERRUPT_MASK;

    // TX_SINGLE_COLLISION_GOOD_PACKETS register.
    union tagETH_TX_SINGLE_COLLISION_GOOD_PACKETS {
      __IO uint32_t TX_SINGLE_COLLISION_GOOD_PACKETS;
      __IO uint32_t TXSNGLCOLG : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_TX_SINGLE_COLLISION_GOOD_PACKETS tETH_TX_SINGLE_COLLISION_GOOD_PACKETS;

    // TX_MULTIPLE_COLLISION_GOOD_PACKETS register.
    union tagETH_TX_MULTIPLE_COLLISION_GOOD_PACKETS {
      __IO uint32_t TX_MULTIPLE_COLLISION_GOOD_PACKETS;
      __IO uint32_t TXMULTCOLG : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_TX_MULTIPLE_COLLISION_GOOD_PACKETS tETH_TX_MULTIPLE_COLLISION_GOOD_PACKETS;

    // TX_PACKET_COUNT_GOOD register.
    union tagETH_TX_PACKET_COUNT_GOOD {
      __IO uint32_t TX_PACKET_COUNT_GOOD;
      __IO uint32_t TXPKTG : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_TX_PACKET_COUNT_GOOD tETH_TX_PACKET_COUNT_GOOD;

    // RX_CRC_ERROR_PACKETS register.
    union tagETH_RX_CRC_ERROR_PACKETS {
      __IO uint32_t RX_CRC_ERROR_PACKETS;
      __IO uint32_t RXCRCERR : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_RX_CRC_ERROR_PACKETS tETH_RX_CRC_ERROR_PACKETS;

    // RX_ALIGNMENT_ERROR_PACKETS register.
    union tagETH_RX_ALIGNMENT_ERROR_PACKETS {
      __IO uint32_t RX_ALIGNMENT_ERROR_PACKETS;
      __IO uint32_t RXALGNERR : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_RX_ALIGNMENT_ERROR_PACKETS tETH_RX_ALIGNMENT_ERROR_PACKETS;

    // RX_UNICAST_PACKETS_GOOD register.
    union tagETH_RX_UNICAST_PACKETS_GOOD {
      __IO uint32_t RX_UNICAST_PACKETS_GOOD;
      __IO uint32_t RXUCASTG : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_RX_UNICAST_PACKETS_GOOD tETH_RX_UNICAST_PACKETS_GOOD;

    // TX_LPI_USEC_CNTR register.
    union tagETH_TX_LPI_USEC_CNTR {
      __IO uint32_t TX_LPI_USEC_CNTR;
      __IO uint32_t TXLPIUSC : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_TX_LPI_USEC_CNTR tETH_TX_LPI_USEC_CNTR;

    // TX_LPI_TRAN_CNTR register.
    union tagETH_TX_LPI_TRAN_CNTR {
      __IO uint32_t TX_LPI_TRAN_CNTR;
      __IO uint32_t TXLPITRC : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_TX_LPI_TRAN_CNTR tETH_TX_LPI_TRAN_CNTR;

    // RX_LPI_USEC_CNTR register.
    union tagETH_RX_LPI_USEC_CNTR {
      __IO uint32_t RX_LPI_USEC_CNTR;
      __IO uint32_t RXLPIUSC : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_RX_LPI_USEC_CNTR tETH_RX_LPI_USEC_CNTR;

    // RX_LPI_TRAN_CNTR register.
    union tagETH_RX_LPI_TRAN_CNTR {
      __IO uint32_t RX_LPI_TRAN_CNTR;
      __IO uint32_t RXLPITRC : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_RX_LPI_TRAN_CNTR tETH_RX_LPI_TRAN_CNTR;

    // MACL3L4C0R register.
    union tagETH_MACL3L4C0R {
      __IO uint32_t MACL3L4C0R;
      __IO struct {
	uint32_t L3PEN0 : 1;
	uint32_t : 1;
	uint32_t L3SAM0 : 1;
	uint32_t L3SAIM0 : 1;
	uint32_t L3DAM0 : 1;
	uint32_t L3DAIM0 : 1;
	uint32_t L3HSBM0 : 5;
	uint32_t L3HDBM0 : 5;
	uint32_t L4PEN0 : 1;
	uint32_t : 1;
	uint32_t L4SPM0 : 1;
	uint32_t L4SPIM0 : 1;
	uint32_t L4DPIM0 : 1;
	uint32_t L4DPIM0 : ;1
	uint32_t : 10;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACL3L4C0R tETH_MACL3L4C0R;

    // MACL4A0R register.
    union tagETH_MACL4A0R {
      __IO uint32_t MACL4A0R;
      __IO struct {
	uint32_t L4SP0 : 16;
	uint32_t L4DP0 : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACL4A0R tETH_MACL4A0R;

    // MACL3A00R register.
    union tagETH_MACL3A00R {
      __IO uint32_t MACL3A00R;
      __IO uint32_t L3A00 : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACL3A00R tETH_MACL3A00R;

    // MACL3A10R register.
    union tagETH_MACL3A10R {
      __IO uint32_t MACL3A10R;
      __IO uint32_t L3A10 : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACL3A10R tETH_MACL3A10R;

    // MACL3A20R register.
    union tagETH_MACL3A20R {
      __IO uint32_t MACL3A20R;
      __IO uint32_t L3A20 : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACL3A20R tETH_MACL3A20R;

    // MACL3A30R register.
    union tagETH_MACL3A30R {
      __IO uint32_t MACL3A30R;
      __IO uint32_t L3A30 : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACL3A30R tETH_MACL3A30R;

    // MACL3L4C1R register.
    union tagETH_MACL3L4C1R {
      __IO uint32_t MACL3L4C1R;
      __IO struct {
	uint32_t L3PEN1 : 1;
	uint32_t : 1;
	uint32_t L3SAM1 : 1;
	uint32_t L3SAIM1 : 1;
	uint32_t L3DAM1 : 1;
	uint32_t L3DAIM1 : 1;
	uint32_t L3HSBM : 15;
	uint32_t L3HDBM1 : 15;
	uint32_t L3PEN1 : 1;
	uint32_t : 1;
	uint32_t L4SPM1 : 1;
	uint32_t L4SPIM1 : 1;
	uint32_t L4DPMI1 : 1;
	uint32_t L4DPIM1 : 1;
	uint32_t : 10;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACL3L4C1R tETH_MACL3L4C1R;

    // MACL4A1R register.
    union tagETH_MACL4A1R {
      __IO uint32_t MACL4A1R;
      __IO struct {
	uint32_t L4SP1 : 16;
	uint32_t L4DP1 : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACL4A1R tETH_MACL4A1R;

    // MACL3A01R register.
    union tagETH_MACL3A01R {
      __IO uint32_t MACL3A01R;
      __IO uint32_t L3A01 : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACL3A01R tETH_MACL3A01R;

    // MACL3A11R register.
    union tagETH_MACL3A11R {
      __IO uint32_t MACL3A11R;
      __IO uint32_t L3A11 : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACL3A11R tETH_MACL3A11R;

    // MACL3A21R register.
    union tagETH_MACL3A21R {
      __IO uint32_t MACL3A21R;
      __IO uint32_t L3A21 : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACL3A21R tETH_MACL3A21R;

    // MACL3A31R register.
    union tagETH_MACL3A31R {
      __IO uint32_t MACL3A31R;
      __IO uint32_t L3A31 : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACL3A31R tETH_MACL3A31R;

    // MACTSCR register.
    union tagETH_MACTSCR {
      __IO uint32_t MACTSCR;
      __IO struct {
	uint32_t TSENA : 1;
	uint32_t TSCFUPDT : 1;
	uint32_t TSINT : 1;
	uint32_t TSUPDT : 1;
	uint32_t : 1;
	uint32_t TSADDREG : 1;
	uint32_t : 2;
	uint32_t TSENALL : 1;
	uint32_t TSCTRLSSR : 1;
	uint32_t TSVER2ENA : 1;
	uint32_t TSIPENA : 1;
	uint32_t TSIPV6ENA : 1;
	uint32_t TSIPV4ENA : 1;
	uint32_t TSEVNTENA : 1;
	uint32_t TSMSTRENA : 1;
	uint32_t SNAPTYPSEL : 2;
	uint32_t TSENMACADDR : 1;
	uint32_t : 5;
	uint32_t TXTSSTSM : 1;
	uint32_t : 3;
	uint32_t AV8021ASMEN : 1;
	uint32_t : 3;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACTSCR tETH_MACTSCR;

    // MACSSIR register.
    union tagETH_MACSSIR {
      __IO uint32_t MACSSIR;
      __IO struct {
	uint32_t : 16;
	uint32_t SSINC : 8;
	uint32_t : 8;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACSSIR tETH_MACSSIR;

    // MACSTSR register.
    union tagETH_MACSTSR {
      __IO uint32_t MACSTSR;
      __IO uint32_t TSS : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACSTSR tETH_MACSTR;

    // MACSTNR register.
    union tagETH_MACSTNR {
      __IO uint32_t MACSTNR;
      __IO uint32_t TSSS : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACSTNR tETH_MACSTNR;

    // MACSTSUR register.
    union tagETH_MACSTSUR {
      __IO uint32_t MACSTSUR;
      __IO uint32_t TSSS;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACSTSUR tETH_MACSTSUR;

    // MACSTNUR register.
    union tagETH_MACSTNUR {
      __IO uint32_t MACSTNUR;
      __IO uint32_t TSSS : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACSTNUR tETH_MACSTNUR;

    // MACTSAR register.
    union tagETH_MACTSAR {
      __IO uint32_t MACTSAR;
      __IO uint32_t TSAR : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACTSAR tETH_MACTSAR;

    // MACTSSR register.
    union tagETH_MACTSSR {
      __IO uint32_t MACTSSR;
      __IO struct {
	uint32_t TSSOVF : 1;
	uint32_t TSARGT0 : 1;
	uint32_t AUXTSTRIG : 1;
	uint32_t TSTRGTERR0 : 1;
	uint32_t : 11;
	uint32_t TXTSSIS : 1;
	uint32_t ATSSTN : 4;
	uint32_t : 4;
	uint32_t ATSSTM : 1;
	uint32_t ATSNS : 5;
	uint32_t : 2;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACTSSR tETH_MACTSSR;

    // MACTXTSSNR register.
    union tagETH_MACTXTSSNR {
      __IO uint32_t MACTXTSSNR;
      __IO struct {
	uint32_t TXTSSLO : 31;
	uint32_t TXTMSSMIS : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACTXTSSNR tETH_MACTXTSSNR;

    // MACTXTSSSR register.
    union tagETH_MACTXTSSSR {
      __IO uint32_t MACTXTSSSR;
      __IO uint32_t TXTSSHI : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACTXTSSSR tETH_MACTXTSSSR;

    // MACACR register.
    union tagETH_MACACR {
      __IO uint32_t MACACR;
      __IO struct {
	uint32_t ATSFC : 1;
	uint32_t : 3;
	uint32_t ATSEN0 : 1;
	uint32_t ATSEN1 : 1;
	uint32_t ATSEN2 : 1;
	uint32_t : 24;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACACR tETH_MACACR;

    // MACATSSR register.
    union tagETH_MACATSSR {
      __IO uint32_t MACATSSR;
      __IO uint32_t AUXTSHI : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACATSSR tETH_MACATSSR;

    // MACTSIACR register.
    union tagETH_MACTSIACR {
      __IO uint32_t MACTSIACR;
      __IO uint32_t OSTIAC : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACTSIACR tETH_MACTSIACR;

    // MACTSEACR register.
    union tagETH_MACTSEACR {
      __IO uint32_t MACTSEACR;
      __IO uint32_t OSTEAC : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACTSEACR tETH_MACTSEACR;

    // MACTSICNR register.
    union tagETH_MACTSICNR {
      __IO uint32_t MACTSICNR;
      __IO uint32_t TSIC : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACTSEACR tETH_MACTSEACR;

    // MACTSECNR register.
    union tagETH_MACTSECNR {
      __IO uint32_t MACTSECNR;
      __IO uint32_t TSEC : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACTSEACR tETH_MACTSEACR;

    // MACPPSCR register.
    union tagETH_MACPPSCR {
      __IO uint32_t MACPPSCR;
      __IO struct {
	uint32_t PPSCTRL : 4;
	uint32_t PPSEN0 : 1;
	uint32_t TRGTMODSEL0 : 2;
	uint32_t : 25;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACPPSCR tETH_MACPPSCR;

    // MACPPSTTSR register.
    union tagETH_MACPPSTTSR {
      __IO uint32_t MACPPSTTSR;
      __IO uint32_t TSTRH0 : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACPPSTTSR tETH_MACPPSTTSR;

    // MACPPSTTNR register.
    union tagETH_MACPPSTTNR {
      __IO uint32_t MACPPSTTNR;
      __IO uint32_t TTSL0 : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACPPSTTNR tETH_MACPPSTTNR;

    // MACPPSIR register.
    union tagETH_MACPPSIR {
      __IO uint32_t MACPPSIR;
      __IO uint32_t PPSINT0 : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACPPSIR tETH_MACPPSIR;

    // MACPPSWR register.
    union tagETH_MACPPSWR {
      __IO uint32_t MACPPSWR;
      __IO uint32_t PPSWIDTH0 : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACPPSWR tETH_MACPPSWR;

    // MACPOCR register.
    union tagETH_MACPOCR {
      __IO uint32_t MACPOCR;
      __IO struct {
	uint32_t PTOEN : 1;
	uint32_t ASYNCEN : 1;
	uint32_t APDREQEN : 1;
	uint32_t : 1;
	uint32_t ASYNCTRIG : 1;
	uint32_t APDREQTRIG : 1;
	uint32_t DRRDIS : 1;
	uint32_t : 1;
	uint32_t DN : 8;
	uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACPOCR tETH_MACPOCR;

    // MACSPI0R register.
    union tagETH_MACSPI0R {
      __IO uint32_t MACSPI0R;
      __IO uint32_t SPI0 : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACSPI0R tETH_MACSPI0R;

    // MACSPI1R register.
    union tagETH_MACSPI1R {
      __IO uint32_t MACSPI1R;
      __IO uint32_t SPI1 : 32;
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACSPI1R tETH_MACSPI1R;

    // MACSPI2R register.
    union tagETH_MACSPI2R {
      __IO uint32_t MACSPI2R;
      __IO struct {
	uint32_t SPI2 : 16;
	uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagETH_MACSPI1R tETH_MACSPI1R;

    // MACLMIR register.
    union tagETH_MACLMIR {
      __IO uint32_t MACLMIR;
      __IO struct {
	uint32_t LSI : 8;
	uint32_t DRSYNCR : 3;
	uint32_t : 13;
	uint32_t LMPDRI : 8;
      } __attribute__ ((packed));
    } __attribute__ ((packed))

    typedef __IO union tagETH_MACLMIR tETH_MACLMIR;

    // ETH device class.
    class ETH : public DEVICE::device {
    public:
      ETH(const uint32_t &nBase = 0);
      ETH(const ETH &);
      ~ETH();

    public:
      ETH &operator=(const ETH &);

    public:

    private:

    };

  }

#ifdef __cplusplus
}
#endif

#endif // __STM32H7XX_ETH_HPP

// end of stm32h7xx_eth.hpp file.
