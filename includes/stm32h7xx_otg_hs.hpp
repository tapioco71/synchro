//-*- mode: c++; indent-tabs-mode: nil; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_otg_hs.hpp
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

#ifndef __STM32H7XX_OTG_HS_HPP
#define __STM32H7XX_OTG_HS_HPP

#include <vector>
#include <cstdarg>
#include <cstdint>
#include <cinttypes>
#include <array>

#include "utilities.hpp"
#include "queue.hpp"
#include "stm32h7xx_it.hpp"
#include "stm32h7xx.hpp"

#define OTG_HS_IS_TIMEOUT_CALIBRATION(n) ((n >= 0) && (n <= 8))
#define OTG_HS_IS_TURNAROUND_TIME(n) ((n >= 0) && (n < 16))

#ifdef __cplusplus
extern "C" {
#endif

#define OTG_HS_BASE ((uint32_t) (AHB1BUS_BASE + 0x00020000))

#define IS_OTG_HS_SPEED_VALUE(s) ((s == OTG_HS::HIGH_SPEED) ||          \
                                  (s == OTG_HS::FULL_SPEED_HS) ||       \
                                  (s == OTG_HS::RESERVED_SPEED) ||      \
                                  (s == OTG_HS::FULL_SPEED_FS_PHY))
#define IS_OTG_HS_FRAME_INTERVAL_VALUE(s) ((s == OTG_HS::FRAME_INTERVAL_80) || \
                                           (s == OTG_HS::FRAME_INTERVAL_85) ||  \
                                           (s == OTG_HS::FRAME_INTERVAL_90) ||  \
                                           (s == OTG_HS::FRAME_INTERVAL_95))

  namespace OTG_HS {

    enum tagBurstLengths {
      SINGLE = 0b0000,
      INCR = 0b0001,
      INCR4 = 0b0011,
      INCR8 = 0b0101,
      INCR16 = 0b0111,
    };

    typedef enum tagBurstLengths tBurstLengths;

    enum tagOperatingModes {
      UNKNOWN_MODE = 0x00,
      HOST_MODE,
      DEVICE_MODE
    };

    typedef enum tagOperatingModes tOperatingModes;

    enum tagDeviceSpeeds {
      HIGH_SPEED = 0b00,
      FULL_SPEED_HS = 0b01,
      RESERVED_SPEED = 0b10,
      FULL_SPEED_FS_PHY = 0b11
    };

    typedef enum tagDeviceSpeeds tDeviceSpeeds;

    enum tagPacketSizes {
      PACKET_64_BYTES = 0,
      PACKET_32_BYTES,
      PACKET_16_BYTES,
      PACKET_8_BYTES
    };

    typedef enum tagPacketSizes tPacketSizes;

    enum tagFrameIntervalValues {
      FRAME_INTERVAL_80 = 0b00,
      FRAME_INTERVAL_85 = 0b01,
      FRAME_INTERVAL_90 = 0b10,
      FRAME_INTERVAL_95 = 0b11
    };

    typedef enum tagFrameIntervalValues tFrameIntervalValues;

    enum tagRegistersOffsets {
      OTG_GOTGCTL = 0x000,
      OTG_GOTGINT = 0x004,
      OTG_GAHBCFG = 0x008,
      OTG_GUSBCFG = 0x00c,
      OTG_GRSTCTL = 0x010,
      OTG_GINTSTS = 0x014,
      OTG_GINTMSK = 0x018,
      OTG_GRXSTSR = 0x01c,
      OTG_GRXSTSP = 0x020,
      OTG_GRXFSIZ = 0x024,
      OTG_HNPTXFSIZ = 0x028,
      OTG_DIEPTXF0 = 0x028,
      OTG_HNPTXSTS = 0x02c,
      OTG_GCCFG = 0x038,
      OTG_CID = 0x03c,
      OTG_GLPMCFG = 0x054,
      OTG_HPTXFSIZ = 0x100,
      OTG_DIEPTXF1 = 0x104,
      OTG_DIEPTXF2 = 0x108,
      OTG_DIEPTXF3 = 0x10c,
      OTG_DIEPTXF4 = 0x110,
      OTG_DIEPTXF5 = 0x114,
      OTG_DIEPTXF6 = 0x118,
      OTG_DIEPTXF7 = 0x11c,
      OTG_DIEPTXF8 = 0x120,
      OTG_HCFG = 0x400,
      OTG_HFIR = 0x404,
      OTG_HFNUM = 0x408,
      OTG_HPTXSTS = 0x410,
      OTG_HAINT = 0x414,
      OTG_HAINTMSK = 0x418,
      OTG_HFLBADDR = 0x41c,
      OTG_HPRT = 0x440,
      OTG_HCCHAR0 = 0x500,
      OTG_HCSPLT0 = 0x504,
      OTG_HCINT0 = 0x508,
      OTG_HCINTMSK0 = 0x50c,
      OTG_HCTSIZ0 = 0x510,
      OTG_HCTSIZSG0 = 0x510,
      OTG_HCDMA0 = 0x514,
      OTG_HCDMASG0 = 0x514,
      OTG_HCDMAB0 = 0x51c,
      OTG_HCCHAR1 = 0x520,
      OTG_HCSPLT1 = 0x524,
      OTG_HCINT1 = 0x528,
      OTG_HCINTMSK1 = 0x52c,
      OTG_HCTSIZ1 = 0x530,
      OTG_HCTSIZSG1 = 0x530,
      OTG_HCDMA1 = 0x534,
      OTG_HCDMASG1 = 0x534,
      OTG_HCDMAB1 = 0x53c,
      OTG_HCCHAR2 = 0x540,
      OTG_HCSPLT2 = 0x544,
      OTG_HCINT2 = 0x548,
      OTG_HCINTMSK2 = 0x54c,
      OTG_HCTSIZ2 = 0x550,
      OTG_HCTSIZSG2 = 0x550,
      OTG_HCDMA2 = 0x554,
      OTG_HCDMASG2 = 0x554,
      OTG_HCDMAB2 = 0x55c,
      OTG_HCCHAR3 = 0x560,
      OTG_HCSPLT3 = 0x564,
      OTG_HCINT3 = 0x568,
      OTG_HCINTMSK3 = 0x56c,
      OTG_HCTSIZ3 = 0x570,
      OTG_HCTSIZSG3 = 0x570,
      OTG_HCDMA3 = 0x574,
      OTG_HCDMASG3 = 0x574,
      OTG_HCDMAB3 = 0x57c,
      OTG_HCCHAR4 = 0x580,
      OTG_HCSPLT4 = 0x584,
      OTG_HCINT4 = 0x588,
      OTG_HCINTMSK4 = 0x58c,
      OTG_HCTSIZ4 = 0x590,
      OTG_HCTSIZSG4 = 0x590,
      OTG_HCDMA4 = 0x594,
      OTG_HCDMASG4 = 0x594,
      OTG_HCDMAB4 = 0x59c,
      OTG_HCCHAR5 = 0x5a0,
      OTG_HCSPLT5 = 0x5a4,
      OTG_HCINT5 = 0x5a8,
      OTG_HCINTMSK5 = 0x5ac,
      OTG_HCTSIZ5 = 0x5b0,
      OTG_HCTSIZSG5 = 0x5b0,
      OTG_HCDMA5 = 0x5b4,
      OTG_HCDMASG5 = 0x5b4,
      OTG_HCDMAB5 = 0x5bc,
      OTG_HCCHAR6 = 0x5c0,
      OTG_HCSPLT6 = 0x5c4,
      OTG_HCINT6 = 0x5c8,
      OTG_HCINTMSK6 = 0x5cc,
      OTG_HCTSIZ6 = 0x5d0,
      OTG_HCTSIZSG6 = 0x5d0,
      OTG_HCDMA6 = 0x5d4,
      OTG_HCDMASG6 = 0x5d4,
      OTG_HCDMAB6 = 0x5dc,
      OTG_HCCHAR7 = 0x5e0,
      OTG_HCSPLT7 = 0x5e4,
      OTG_HCINT7 = 0x5e8,
      OTG_HCINTMSK7 = 0x5ec,
      OTG_HCTSIZ7 = 0x5f0,
      OTG_HCTSIZSG7 = 0x5f0,
      OTG_HCDMA7 = 0x5f4,
      OTG_HCDMASG7 = 0x5f4,
      OTG_HCDMAB7 = 0x5fc,
      OTG_HCCHAR8 = 0x600,
      OTG_HCSPLT8 = 0x604,
      OTG_HCINT8 = 0x608,
      OTG_HCINTMSK8 = 0x60c,
      OTG_HCTSIZ8 = 0x610,
      OTG_HCTSIZSG8 = 0x610,
      OTG_HCDMA8 = 0x614,
      OTG_HCDMASG8 = 0x614,
      OTG_HCDMAB8 = 0x61c,
      OTG_HCCHAR9 = 0x620,
      OTG_HCSPLT9 = 0x624,
      OTG_HCINT9 = 0x628,
      OTG_HCINTMSK9 = 0x62c,
      OTG_HCTSIZ9 = 0x630,
      OTG_HCTSIZSG9 = 0x630,
      OTG_HCDMA9 = 0x634,
      OTG_HCDMASG9 = 0x634,
      OTG_HCDMAB9 = 0x63c,
      OTG_HCCHAR10 = 0x640,
      OTG_HCSPLT10 = 0x644,
      OTG_HCINT10 = 0x648,
      OTG_HCINTMSK10 = 0x64c,
      OTG_HCTSIZ10 = 0x650,
      OTG_HCTSIZSG10 = 0x650,
      OTG_HCDMA10 = 0x654,
      OTG_HCDMASG10 = 0x654,
      OTG_HCDMAB10 = 0x65c,
      OTG_HCCHAR11 = 0x660,
      OTG_HCSPLT11 = 0x664,
      OTG_HCINT11 = 0x668,
      OTG_HCINTMSK11 = 0x66c,
      OTG_HCTSIZ11 = 0x670,
      OTG_HCTSIZSG11 = 0x670,
      OTG_HCDMA11 = 0x674,
      OTG_HCDMASG11 = 0x674,
      OTG_HCDMAB11 = 0x67c,
      OTG_HCCHAR12 = 0x680,
      OTG_HCSPLT12 = 0x684,
      OTG_HCINT12 = 0x688,
      OTG_HCINTMSK12 = 0x68c,
      OTG_HCTSIZ12 = 0x690,
      OTG_HCTSIZSG12 = 0x690,
      OTG_HCDMA12 = 0x694,
      OTG_HCDMASG12 = 0x694,
      OTG_HCDMAB12 = 0x69c,
      OTG_HCCHAR13 = 0x6a0,
      OTG_HCSPLT13 = 0x6a4,
      OTG_HCINT13 = 0x6a8,
      OTG_HCINTMSK13 = 0x6ac,
      OTG_HCTSIZ13 = 0x6b0,
      OTG_HCTSIZSG13 = 0x6b0,
      OTG_HCDMA13 = 0x6b4,
      OTG_HCDMASG13 = 0x6b4,
      OTG_HCDMAB13 = 0x6bc,
      OTG_HCCHAR14 = 0x6c0,
      OTG_HCSPLT14 = 0x6c4,
      OTG_HCINT14 = 0x6c8,
      OTG_HCINTMSK14 = 0x6cc,
      OTG_HCTSIZ14 = 0x6d0,
      OTG_HCTSIZSG14 = 0x6d0,
      OTG_HCDMA14 = 0x6d4,
      OTG_HCDMASG14 = 0x6d4,
      OTG_HCDMAB14 = 0x6dc,
      OTG_HCCHAR15 = 0x6e0,
      OTG_HCSPLT15 = 0x6e4,
      OTG_HCINT15 = 0x6e8,
      OTG_HCINTMSK15 = 0x6ec,
      OTG_HCTSIZ15 = 0x6f0,
      OTG_HCTSIZSG15 = 0x6f0,
      OTG_HCDMA15 = 0x6f4,
      OTG_HCDMASG15 = 0x6f4,
      OTG_HCDMAB15 = 0x6fc,
      OTG_DCFG = 0x800,
      OTG_DCTL = 0x804,
      OTG_DSTS = 0x808,
      OTG_DIEPMSK = 0x810,
      OTG_DOEPMSK = 0x814,
      OTG_DAINT= 0x818,
      OTG_DAINTMSK = 0x81c,
      OTG_DVBUSDIS = 0x828,
      OTG_DVBUSPULSE = 0x82c,
      OTG_DTHRCTL = 0x830,
      OTG_DIEPEMPMSK = 0x834,
      OTG_DEACHINT = 0x838,
      OTG_DEACHINTMSK = 0x83c,
      OTG_HS_DIEPEACHMSK1 = 0x844,
      OTG_HS_DOEPEACHMSK1 = 0x884,
      OTG_DIEPCTL0 = 0x900,
      OTG_DIEPINT0 = 0x908,
      OTG_DIEPTSIZ0 = 0x910,
      OTG_DIEPDMA0 = 0x914,
      OTG_DTXFSTS0 = 0x918,
      OTG_DIEPCTL1 = 0x920,
      OTG_DIEPINT1 = 0x928,
      OTG_DIEPSIZ1 = 0x930,
      OTG_DTXFSTS1 = 0x938,
      OTG_DIEPCTL2 = 0x940,
      OTG_DIEPINT2 = 0x948,
      OTG_DIEPSIZ2 = 0x950,
      OTG_DTXFSTS2 = 0x958,
      OTG_DIEPCTL3 = 0x960,
      OTG_DIEPINT3 = 0x968,
      OTG_DIEPSIZ3 = 0x970,
      OTG_DTXFSTS3 = 0x978,
      OTG_DIEPCTL4 = 0x980,
      OTG_DIEPINT4 = 0x988,
      OTG_DIEPSIZ4 = 0x990,
      OTG_DTXFSTS4 = 0x998,
      OTG_DIEPCTL5 = 0x9a0,
      OTG_DIEPINT5 = 0x9a8,
      OTG_DIEPSIZ5 = 0x9b0,
      OTG_DTXFSTS5 = 0x9b8,
      OTG_DIEPCTL6 = 0x9c0,
      OTG_DIEPINT6 = 0x9c8,
      OTG_DIEPSIZ6 = 0x9d0,
      OTG_DTXFSTS6 = 0x9d8,
      OTG_DIEPCTL7 = 0x9e0,
      OTG_DIEPINT7 = 0x9e8,
      OTG_DIEPSIZ7 = 0x9f0,
      OTG_DTXFSTS7 = 0x9f8,
      OTG_DOEPCTL0 = 0xb00,
      OTG_DOEPINT0 = 0xb08,
      OTG_DOEPTSIZ0 = 0xb10,
      OTG_DOEPDMA0 = 0xb14,
      OTG_DOEPCTL1 = 0xb20,
      OTG_DOEPINT1 = 0xb28,
      OTG_DOEPTSIZ1 = 0xb30,
      OTG_DOEPDMA1 = 0xb34,
      OTG_DOEPCTL2 = 0xb40,
      OTG_DOEPINT2 = 0xb48,
      OTG_DOEPTSIZ2 = 0xb50,
      OTG_DOEPDMA2 = 0xb54,
      OTG_DOEPCTL3 = 0xb60,
      OTG_DOEPINT3 = 0xb68,
      OTG_DOEPTSIZ3 = 0xb70,
      OTG_DOEPDMA3 = 0xb74,
      OTG_DOEPCTL4 = 0xb80,
      OTG_DOEPINT4 = 0xb88,
      OTG_DOEPTSIZ4 = 0xb90,
      OTG_DOEPDMA4 = 0xb94,
      OTG_DOEPCTL5 = 0xba0,
      OTG_DOEPINT5 = 0xba8,
      OTG_DOEPTSIZ5 = 0xbb0,
      OTG_DOEPDMA5 = 0xbb4,
      OTG_DOEPCTL6 = 0xbc0,
      OTG_DOEPINT6 = 0xbc8,
      OTG_DOEPTSIZ6 = 0xbd0,
      OTG_DOEPDMA6 = 0xbd4,
      OTG_DOEPCTL7 = 0xbe0,
      OTG_DOEPINT7 = 0xbe8,
      OTG_DOEPTSIZ7 = 0xbf0,
      OTG_DOEPDMA7 = 0xbf4,
      OTG_DOEPCTL8 = 0xc00,
      OTG_DOEPINT8 = 0xc08,
      OTG_DOEPTSIZ8 = 0xc10,
      OTG_DOEPDMA8 = 0xc14,
      OTG_PCGCCTL = 0xe00
    };

    typedef enum tagRegistersOffsets tRegistersOffsets;

    // GOTGCTL register.
    union tagOTG_GOTGCTL {
      __IO uint32_t GOTGCTL;
      __IO struct {
        uint32_t SRQSCS : 1;
        uint32_t SRQ : 1;
        uint32_t VBVALOEN : 1;
        uint32_t VBVALOVAL : 1;
        uint32_t AVALOEN : 1;
        uint32_t AVALOVAL : 1;
        uint32_t BVALOEN : 1;
        uint32_t BVALOVAL : 1;
        uint32_t HNGSCS : 1;
        uint32_t HNPRQ : 1;
        uint32_t HSHNPEN : 1;
        uint32_t DHNPEN : 1;
        uint32_t EHEN : 1;
        uint32_t : 3;
        uint32_t CIDSTS : 1;
        uint32_t DBCT : 1;
        uint32_t ASVLD : 1;
        uint32_t BSVLD : 1;
        uint32_t OTGVER : 1;
        uint32_t CURMOD : 1;
        uint32_t : 10;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_GOTGCTL tOTG_GOTGCTL;

    // GOTINT register.
    union tagOTG_GOTGINT {
      __IO uint32_t GOTGINT;
      __IO struct {
        uint32_t : 2;
        uint32_t SEDET : 1;
        uint32_t : 5;
        uint32_t SRSSCHG : 1;
        uint32_t HNSSCHG : 1;
        uint32_t : 7;
        uint32_t HNGDET : 1;
        uint32_t ADTOCHG : 1;
        uint32_t DBCDNE : 1;
        uint32_t : 12;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_GOTGINT tOTG_GOTGINT;

    // GAHBCFG register.
    union tagOTG_GAHBCFG {
      __IO uint32_t GAHBCFG;
      __IO struct {
        uint32_t GINTMSK : 1;
        uint32_t HBSTLEN : 4;
        uint32_t DMAEN : 1;
        uint32_t : 1;
        uint32_t TXFELVL : 1;
        uint32_t PTXFELVL : 1;
        uint32_t : 22;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_GAHBCFG tOTG_GAHBCFG;

    union tagOTG_GUSBCFG {
      __IO uint32_t GUSBCFG;
      __IO struct {
        uint32_t TOCAL : 3;
        uint32_t : 3;
        uint32_t PHYSEL : 1;
        uint32_t : 1;
        uint32_t SRPCAP : 1;
        uint32_t HNPCAP : 1;
        uint32_t TRDT : 4;
        uint32_t : 1;
        uint32_t PHYLPL : 1;
        uint32_t : 1;
        uint32_t ULPIFSL : 1;
        uint32_t ULPIAR : 1;
        uint32_t ULPICSM : 1;
        uint32_t ULPIEVBUSD : 1;
        uint32_t ULPIEVBUSI : 1;
        uint32_t TSDPS : 1;
        uint32_t PCCI : 1;
        uint32_t PTCI : 1;
        uint32_t ULPIIPD : 1;
        uint32_t : 3;
        uint32_t FHMOD : 1;
        uint32_t FDMOD : 1;
        uint32_t : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_GUSBCFG tOTG_GUSBCFG;

    // GRSTCTL register.
    union tagOTG_GRSTCTL {
      __IO uint32_t GRSTCTL;
      __IO struct {
        uint32_t CSRST : 1;
        uint32_t PSRST : 1;
        uint32_t FCRST : 1;
        uint32_t : 1;
        uint32_t RXFFLSH : 1;
        uint32_t TXFFLSH : 1;
        uint32_t TXFNUM : 5;
        uint32_t : 19;
        uint32_t DMAREQ : 1;
        uint32_t AHBIDL : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_GRSTCTL tOTG_GRSTCTL;

    // GINTSTS register.
    union tagOTG_GINTSTS {
      __IO uint32_t GINTSTS;
      __IO struct {
        uint32_t CMOD : 1;
        uint32_t MMIS : 1;
        uint32_t OTGINT : 1;
        uint32_t SOF : 1;
        uint32_t RXFLVL : 1;
        uint32_t NPTXFE : 1;
        uint32_t GINAKEFF : 1;
        uint32_t GONAKEFF : 1;
        uint32_t : 2;
        uint32_t ESUSP : 1;
        uint32_t USBSUSP : 1;
        uint32_t USBRST : 1;
        uint32_t ENUMDNE : 1;
        uint32_t ISOODRP : 1;
        uint32_t EOPF : 1;
        uint32_t : 2;
        uint32_t IEPINT : 1;
        uint32_t OEPINT : 1;
        uint32_t IISOIXFR : 1;
        uint32_t IPXFRIN_INCOMPISOOUT : 1;
        uint32_t DATAFSUSP : 1;
        uint32_t RSTDET : 1;
        uint32_t HPRTINT : 1;
        uint32_t HCINT : 1;
        uint32_t PTXFE : 1;
        uint32_t LPMINT : 1;
        uint32_t CIDSCHG : 1;
        uint32_t DISCINT : 1;
        uint32_t SRQINT : 1;
        uint32_t WKUPINT : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_GINTSTS tOTG_GINTSTS;

    // GINTMSK register.
    union tagOTG_GINTMSK {
      __IO uint32_t GINTMSK;
      __IO struct {
        uint32_t : 1;
        uint32_t MMISM : 1;
        uint32_t OTGINT : 1;
        uint32_t SOFM : 1;
        uint32_t RXFLVLM : 1;
        uint32_t NPTXFEM : 1;
        uint32_t GINAKEFFM : 1;
        uint32_t GONAKEFFM : 1;
        uint32_t : 2;
        uint32_t ESUSPM : 1;
        uint32_t USBSUSPM : 1;
        uint32_t USBRST : 1;
        uint32_t ENUMDNEM : 1;
        uint32_t ISOODRPM : 1;
        uint32_t EOPFM : 1;
        uint32_t : 2;
        uint32_t IEPINT : 1;
        uint32_t OEPINT : 1;
        uint32_t IISOIXFRM : 1;
        uint32_t IPXFRM_IISOOXFRM : 1;
        uint32_t FSUSPM : 1;
        uint32_t RSTDETM : 1;
        uint32_t PRTIM : 1;
        uint32_t HCIM : 1;
        uint32_t PTXFEM : 1;
        uint32_t LPMINTM : 1;
        uint32_t CIDSCHGM : 1;
        uint32_t DISCINT : 1;
        uint32_t SRQIM : 1;
        uint32_t WUIM : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_GINTMSK tOTG_GINTMSK;

    // GRXSTSR register.
    union tagOTG_GRXSTSR {
      __IO uint32_t GRXSTSR;
      __IO struct {
        uint32_t EPNUM : 4;
        uint32_t BCNT : 11;
        uint32_t DPID : 2;
        uint32_t PKTSTS : 4;
        uint32_t FRMNUM : 4;
        uint32_t : 2;
        uint32_t STSPHST : 1;
        uint32_t : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_GRXSTSR tOTG_GRXSTSR;

    // GRXSTSP register.
    union tagOTG_GRXSTSP {
      __IO uint32_t GRXSTSP;
      __IO struct {
        uint32_t EPNUM : 4;
        uint32_t BCNT : 11;
        uint32_t DPID : 2;
        uint32_t PKTSTS : 4;
        uint32_t FRMNUM : 4;
        uint32_t : 2;
        uint32_t STSPHST : 1;
        uint32_t : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_GRXSTSP tOTG_GRXSTSP;

    // GRXFSIZ register.
    union tagOTG_GRXFSIZ {
      __IO uint32_t GRXFSIZ;
      __IO struct {
        uint32_t RXFD : 16;
        uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_GRXFSIZ tOTG_GRXFSIZ;

    // HNPTXFSIZ register.
    union tagOTG_HNPTXFSIZ {
      __IO uint32_t HNPTXFSIZ;
      __IO struct {
        uint32_t NPTXFSA : 16;
        uint32_t NPTXFD  : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_HNPTXFSIZ tOTG_HNPTXFSIZ;

    // DIEPTXF0 register.
    union tagOTG_DIEPTXF0 {
      __IO uint32_t DIEPTXF0;
      __IO struct {
        uint32_t TX0FSA : 16;
        uint32_t TX0FD  : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_DIEPTXF0 tOTG_DIEPTXF0;

    union tagOTG_HNPTXSTS {
      __IO uint32_t HNPTXSTS;
      __IO struct {
        uint32_t NPTXFSAV : 16;
        uint32_t NPTQXSAV : 8;
        uint32_t NPTXQTOP : 7;
        uint32_t : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_HNPTXSTS tOTG_HNPTXSTS;

    union tagOTG_GCCFG {
      __IO uint32_t GCCFG;
      __IO struct {
        uint32_t DCDET : 1;
        uint32_t PDET : 1;
        uint32_t SDET : 1;
        uint32_t PS2DET : 1;
        uint32_t : 12;
        uint32_t PWRDWN : 1;
        uint32_t BCDEN : 1;
        uint32_t DCDEN : 1;
        uint32_t PDEN : 1;
        uint32_t SDEN : 1;
        uint32_t VBDEN : 1;
        uint32_t : 10;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_GCCFG tOTG_GCCFG;

    union tagOTG_CID {
      __IO uint32_t CID;
      __IO uint32_t PRODUCT_ID : 32;
    } __attribute__ ((packed));

    typedef __IO union tagOTG_CID tOTG_CID;

    union tagOTG_GLPMCFG {
      __IO uint32_t GLPMCFG;
      __IO struct {
        uint32_t LPMEN : 1;
        uint32_t LPMACK : 1;
        uint32_t BESL : 4;
        uint32_t REMWAKE : 1;
        uint32_t L1SSEN : 1;
        uint32_t BESLTHRS : 4;
        uint32_t L1DSEN : 1;
        uint32_t LPMRSP : 2;
        uint32_t SLPRTS : 1;
        uint32_t L1RSMOK : 1;
        uint32_t LPMCHIDX : 4;
        uint32_t LPMRCNT : 3;
        uint32_t SNDLPM : 1;
        uint32_t LPMRCNTSTS : 3;
        uint32_t ENBESL :1 ;
        uint32_t : 3;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_GLPMCFG tOTG_GLPMCFG;

    union tagOTG_HPTXFSIZ {
      __IO uint32_t HPTXFSIZ;
      __IO struct {
        uint32_t PTXSA : 16;
        uint32_t PTXFSIZ : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_HNPTXFSIZ tOTG_HPTXFSIZ;

    union tagOTG_DIEPTXF {
      __IO uint32_t DIEPTXF;
      __IO struct {
        uint32_t INEPTXSA : 16;
        uint32_t INEPTXFD : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_DIEPTXF tOTG_DIEPTXF;

    union tagOTG_HCFG {
      __IO uint32_t HCFG;
      __IO struct {
        uint32_t FSLSPCS : 2;
        uint32_t FSLSS : 1;
        uint32_t : 20;
        uint32_t DESCDMA : 1;
        uint32_t FRLSTEN : 2;
        uint32_t PERSSCHEDENA : 1;
        uint32_t : 5;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_HCFG tOTG_HCFG;

    union tagOTG_HFIR {
      __IO uint32_t HFIR;
      __IO struct {
        uint32_t FRIVL : 16;
        uint32_t RLDCTRL : 1;
        uint32_t : 15;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_HFIR tOTG_HFIR;

    union tagOTG_HFNUM {
      __IO uint32_t HFNUM;
      __IO struct {
        uint32_t FRNUM : 16;
        uint32_t FTREM : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_HFNUM tOTG_HFNUM;

    union tagOTG_HPTXSTS {
      __IO uint32_t HPTXSTS;
      __IO struct {
        uint32_t PTXFSAVL : 16;
        uint32_t PTXQSAV : 8;
        uint32_t PTXQTOP : 8;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_HPTXSTS tOTG_HPTXSTS;

    union tagOTG_HAINT {
      __IO uint32_t HAINT;
      __IO struct {
        uint32_t HAINTCH : 16;
        uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_HAINT tOTG_HAINT;

    union tagOTG_HAINTMSK {
      __IO uint32_t HAINTMSK;
      __IO struct {
        uint32_t HAINTM : 16;
        uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_HAINTMSK tOTG_HAINTMSK;

    union tagOTG_HFLBADDR {
      __IO uint32_t HFLBADDR;
      __IO uint32_t HFLBADDRR : 32;
    } __attribute__ ((packed));

    typedef __IO union tagOTG_HFLBADDR tOTG_HFLBADDR;

    union tagOTG_HPRT {
      __IO uint32_t HPRT;
      __IO struct {
        uint32_t PCSTS : 1;
        uint32_t PCDET : 1;
        uint32_t PENA : 1;
        uint32_t PENCHG : 1;
        uint32_t POCA : 1;
        uint32_t POCCHNG : 1;
        uint32_t PRES : 1;
        uint32_t PSUSP : 1;
        uint32_t PRST : 1;
        uint32_t : 1;
        uint32_t PLSTS : 2;
        uint32_t PPWR : 1;
        uint32_t PTCTL : 4;
        uint32_t PSPD : 2;
        uint32_t : 13;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_HPRT tOTG_HPRT;

    union tagOTG_HCCHAR {
      __IO uint32_t HCCHAR;
      __IO struct {
        uint32_t MPSIZ : 11;
        uint32_t EPNUM : 4;
        uint32_t EPDIR : 1;
        uint32_t : 1;
        uint32_t LSDEV : 1;
        uint32_t EPTYP : 2;
        uint32_t MCNT : 2;
        uint32_t DAD : 7;
        uint32_t ODDFRM : 1;
        uint32_t CHDIS : 1;
        uint32_t CHENA : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_HCCHAR tOTG_HCCHAR;

    union tagOTG_HCSPLT {
      __IO uint32_t HCSPLT;
      __IO struct {
        uint32_t PRTADDR : 7;
        uint32_t HUBADDR : 7;
        uint32_t XACTPOS : 2;
        uint32_t COMPLSPLT : 1;
        uint32_t : 14;
        uint32_t SPLITEN : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_HCSPLT tOTG_HCSPLT;

    union tagOTG_HCINT {
      __IO uint32_t HCINT;
      __IO struct {
        uint32_t XFRC : 1;
        uint32_t CHH : 1;
        uint32_t AHBERR : 1;
        uint32_t STALL : 1;
        uint32_t NAK : 1;
        uint32_t ACK : 1;
        uint32_t NYET : 1;
        uint32_t TXERR : 1;
        uint32_t BBERR : 1;
        uint32_t FRMOR : 1;
        uint32_t DTERR : 1;
        uint32_t BNA : 1;
        uint32_t XCSXACTERR : 1;
        uint32_t DESCLSTROLL : 1;
        uint32_t : 18;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_HCINT tOTG_HCINT;

    union tagOTG_HCINTMSK {
      __IO uint32_t HCINTMSK;
      __IO struct {
        uint32_t XFRCM : 1;
        uint32_t CHHM : 1;
        uint32_t AHBERRM : 1;
        uint32_t STALLM : 1;
        uint32_t NAKM : 1;
        uint32_t ACKM : 1;
        uint32_t NYET : 1;
        uint32_t TXERRM : 1;
        uint32_t BBERRM : 1;
        uint32_t FRMORM : 1;
        uint32_t DTERRM : 1;
        uint32_t BNAMSK : 1;
        uint32_t : 1;
        uint32_t DESCLSTROLLMSK : 1;
        uint32_t : 18;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_HCINTMSK tOTG_HCINTMSK;

    union tagOTG_HCTSIZ {
      __IO uint32_t HCTSIZ;
      __IO struct {
        uint32_t XFRSIZ : 19;
        uint32_t PKTCNT : 10;
        uint32_t DPID : 2;
        uint32_t DOPNG : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_HCTSIZ tOTG_HCTSIZ;

    union tagOTG_HCTSIZSG {
      __IO uint32_t HCTSIZSG;
      __IO struct {
        uint32_t SCHED_INFO : 8;
        uint32_t NTD : 8;
        uint32_t : 13;
        uint32_t PID : 2;
        uint32_t DOPNG : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_HCTSIZSG tOTG_HCTSIZSG;

    union tagOTG_HCDMA {
      __IO uint32_t HCDMA;
      __IO uint32_t DMAADDR : 32;
    } __attribute__ ((packed));

    typedef __IO union tagOTG_HCDMA tOTG_HCDMA;

    union tagOTG_HCDMASG {
      __IO uint32_t HCDMASG;
      __IO uint32_t DMASG : 32;
    } __attribute__ ((packed));

    typedef __IO union tagOTG_HCDMASG tOTG_HCDMASG;

    union tagOTG_HCDMAB {
      __IO uint32_t HCDMAB;
      __IO uint32_t HCDMABR : 32;
    } __attribute__ ((packed));

    typedef __IO union tagOTG_HCDMAB tOTG_HCDMAB;

    union tagOTG_DCFG {
      __IO uint32_t DCFG;
      __IO struct {
        uint32_t DSPD : 2;
        uint32_t NZLSOHSK : 1;
        uint32_t : 1;
        uint32_t DAD : 7;
        uint32_t PFIVL : 2;
        uint32_t : 1;
        uint32_t XCVRDLY : 1;
        uint32_t ERRATIM : 1;
        uint32_t : 7;
        uint32_t DESCDMA : 1;
        uint32_t PERSCHIVL : 2;
        uint32_t : 6;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_DCFG tOTG_DCFG;

    union tagOTG_DCTL {
      __IO uint32_t DCTL;
      __IO struct {
        uint32_t RWUSIG : 1;
        uint32_t SDIS : 1;
        uint32_t GINSTS : 1;
        uint32_t GONSTS : 1;
        uint32_t TCTL : 3;
        uint32_t SGINAK : 1;
        uint32_t CGINAK : 1;
        uint32_t SGONAK : 1;
        uint32_t CGONAK : 1;
        uint32_t POPRGDNE : 1;
        uint32_t : 5;
        uint32_t ENCONTINBNA : 1;
        uint32_t DSBESLRJCT : 1;
        uint32_t : 13;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_DCTL tOTG_DCTL;

    union tagOTG_DSTS {
      __IO uint32_t DSTS;
      __IO struct {
        uint32_t SUSPSTS : 1;
        uint32_t ENUMSPD : 2;
        uint32_t EERR : 1;
        uint32_t : 4;
        uint32_t FNSOF : 14;
        uint32_t DEVLNSTS : 2;
        uint32_t : 8;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_DSTS tOTG_DSTS;

    union tagOTG_DIEPMSK {
      __IO uint32_t DIEPMSK;
      __IO struct {
        uint32_t XFRCM : 1;
        uint32_t EPDM : 1;
        uint32_t AHBERRM : 1;
        uint32_t TOM : 1;
        uint32_t ITTXFEMSK : 1;
        uint32_t INEPNMM : 1;
        uint32_t INEPEM : 1;
        uint32_t : 1;
        uint32_t TXFURM : 1;
        uint32_t : 3;
        uint32_t NAKM : 1;
        uint32_t : 18;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_DIEPMSK tOTG_DIEPMSK;

    union tagOTG_DOEPMSK {
      __IO uint32_t DOEPMSK;
      __IO struct {
        uint32_t XFRCM : 1;
        uint32_t EPDM : 1;
        uint32_t AHBERRM : 1;
        uint32_t STUPM : 1;
        uint32_t OTEPDM : 1;
        uint32_t STSPHSRXM : 1;
        uint32_t B2BSTUPM : 1;
        uint32_t : 1;
        uint32_t OUTPKTERRM : 1;
        uint32_t BERRM : 1;
        uint32_t NAKMSK : 1;
        uint32_t NYETMSK : 1;
        uint32_t : 17;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_DOEPMSK tOTG_DOEPMSK;

    union tagOTG_DAINT {
      __IO uint32_t DAINT;
      __IO struct {
        uint32_t IEPINT : 16;
        uint32_t OEPINT : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_DAINT tOTG_DAINT;

    union tagOTG_DAINTMSK {
      __IO uint32_t DAINTMSK;
      __IO struct {
        uint32_t IEPM : 16;
        uint32_t OEPM : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_DAINTMSK tOTG_DAINTMSK;

    union tagOTG_DVBUSDIS {
      __IO uint32_t DVBUSDIS;
      __IO struct {
        uint32_t VBUSDT : 16;
        uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_DVBUSDIS tOTG_DVBUSDIS;

    union tagOTG_DVBUSPULSE {
      __IO uint32_t DVBUSPULSE;
      __IO struct {
        uint32_t DVBUSP : 16;
        uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_DVBUSPULSE tOTG_DVBUSPULSE;

    union tagOTG_DTHRCTL {
      __IO uint32_t DTHRCTL;
      __IO struct {
        uint32_t NONISOTHREN : 1;
        uint32_t ISOTHREN : 1;
        uint32_t TXTHRLEN : 9;
        uint32_t : 5;
        uint32_t RXTHREN : 1;
        uint32_t RXTHRLEN : 9;
        uint32_t : 1;
        uint32_t ARPEN : 1;
        uint32_t : 4;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_DTHRCTL tOTG_DTHRCTL;

    union tagOTG_DIEPEMPMSK {
      __IO uint32_t DIEPEMPMSK;
      __IO struct {
        uint32_t INEPTXFEM : 16;
        uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_DIEPEMPMSK tOTG_DIEPEMPMSK;

    union tagOTG_DEACHINT {
      __IO uint32_t DEACHINT;
      __IO struct {
        uint32_t : 1;
        uint32_t IEP1INT : 1;
        uint32_t : 15;
        uint32_t OEP1INT : 1;
        uint32_t : 14;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_DEACHINT tOTG_DEACHINT;

    union tagOTG_DEACHINTMSK {
      __IO uint32_t DEACHINTMSK;
      __IO struct {
        uint32_t : 1;
        uint32_t IEP1INTM : 1;
        uint32_t : 15;
        uint32_t OEP1INTM : 1;
        uint32_t : 14;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_DEACHINTMSK tOTG_DEACHINTMSK;

    union tagOTG_HS_DIEPEACHMSK1 {
      __IO uint32_t HS_DIEPEACHMSK1;
      __IO struct {
        uint32_t XFRCM : 1;
        uint32_t EPDM : 1;
        uint32_t AHBERRM : 1;
        uint32_t TOM : 1;
        uint32_t ITTXFEMSK : 1;
        uint32_t : 1;
        uint32_t INEPNEM : 1;
        uint32_t : 1;
        uint32_t TXFURM : 1;
        uint32_t BNAM : 1;
        uint32_t : 3;
        uint32_t NAKM : 1;
        uint32_t : 18;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_HS_DIEPEACHMSK1 tOTG_HS_DIEPEACHMSK1;

    union tagOTG_HS_DOEPEACHMSK1 {
      __IO uint32_t HS_DOEPEACHMSK1;
      __IO struct {
        uint32_t XFRCM : 1;
        uint32_t EPDM : 1;
        uint32_t AHBERRM : 1;
        uint32_t STUPM : 1;
        uint32_t OTEPDM : 1;
        uint32_t : 1;
        uint32_t B2BSTUPM : 1;
        uint32_t : 1;
        uint32_t OUTPKTERRM : 1;
        uint32_t BNAM : 1;
        uint32_t : 2;
        uint32_t BERRM : 1;
        uint32_t NAKMSK : 1;
        uint32_t NYETMSK : 1;
        uint32_t : 17;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_HS_DOEPEACHMSK1 tOTG_HS_DOEPEACHMSK1;

    union tagOTG_DIEPCTL {
      __IO uint32_t DIEPCTL;
      __IO struct {
        uint32_t MPSIZ : 11;
        uint32_t : 4;
        uint32_t USBAEP : 1;
        uint32_t EONUM_DPID : 1;
        uint32_t NAKSTS : 1;
        uint32_t EPTYP : 2;
        uint32_t : 1;
        uint32_t STALL : 1;
        uint32_t TXFNUM : 4;
        uint32_t CNAK : 1;
        uint32_t SNAK : 1;
        uint32_t SD0PID_SEVNFRM : 1;
        uint32_t SODDFRM : 1;
        uint32_t EPDIS : 1;
        uint32_t EPENA : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_DIEPCTL tOTG_DIEPCTL;

    union tagOTG_DIEPINT {
      __IO uint32_t DIEPINT;
      __IO struct {
        uint32_t XFRC : 1;
        uint32_t EPDISD : 1;
        uint32_t AHBERR : 1;
        uint32_t TOC : 1;
        uint32_t ITTXFE : 1;
        uint32_t INEPNM : 1;
        uint32_t INEPNE : 1;
        uint32_t TXFE : 1;
        uint32_t TXFIFOUDRN : 1;
        uint32_t BNA : 1;
        uint32_t : 1;
        uint32_t PKTDRPSTS : 1;
        uint32_t : 1;
        uint32_t NAK : 1;
        uint32_t : 18;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_DIEPINT tOTG_DIEPINT;

    union tagOTG_DIEPTSIZ0 {
      __IO uint32_t DIEPTSIZ0;
      __IO struct {
        uint32_t XFRSIZ : 7;
        uint32_t : 13;
        uint32_t PKTCNT : 2;
        uint32_t : 11;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_DIEPTSIZ0 tOTG_DIEPTSIZ0;

    union tagOTG_DIEPDMA {
      __IO uint32_t DIEPDMA;
      __IO uint32_t DMAADDR : 32;
    } __attribute__ ((packed));

    typedef __IO union tagOTG_DIEPDMA tOTG_DIEPDMA;

    union tagOTG_DTXFSTS {
      __IO uint32_t DTXFSTS;
      __IO struct {
        uint32_t INEPTFSAV : 16;
        uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_DTXFSTS tOTG_DTXFSTS;

    union tagOTG_DIEPTSIZ {
      __IO uint32_t DIEPTSIZ;
      __IO struct {
        uint32_t XFRSIZ : 19;
        uint32_t PKTCNT : 10;
        uint32_t MCNT : 2;
        uint32_t : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_DIEPTSIZ tOTG_DIEPTSIZ;

    union tagOTG_DOEPCTL0 {
      __IO uint32_t DOEPCTL0;
      __IO struct {
        uint32_t MPSIZ : 2;
        uint32_t : 13;
        uint32_t USBAEP : 1;
        uint32_t : 1;
        uint32_t NAKSTS : 1;
        uint32_t EPTYP : 2;
        uint32_t SNPM : 1;
        uint32_t STALL : 1;
        uint32_t : 4;
        uint32_t CNAK :1 ;
        uint32_t SNAK : 1;
        uint32_t : 2;
        uint32_t EPDIS : 1;
        uint32_t EPENA : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_DOEPCTL0 tOTG_DOEPCTL0;

    union tagOTG_DOEPINT {
      __IO uint32_t DOEPINT;
      __IO struct {
        uint32_t XFRC : 1;
        uint32_t EPDISD : 1;
        uint32_t AHBERR : 1;
        uint32_t STUP : 1;
        uint32_t OTEPDIS : 1;
        uint32_t STSPHSRX : 1;
        uint32_t B2BSTUP : 1;
        uint32_t : 1;
        uint32_t OUTPKTERR : 1;
        uint32_t BNA : 1;
        uint32_t : 2;
        uint32_t BERR : 1;
        uint32_t NAK : 1;
        uint32_t NYET : 1;
        uint32_t STPKTRX : 1;
        uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_DOEPINT tOTG_DOEPINT;

    union tagOTG_DOEPTSIZ0 {
      __IO uint32_t DOEPTSIZ0;
      __IO struct {
        uint32_t XFRSIZ : 7;
        uint32_t : 12;
        uint32_t PKTCNT : 1;
        uint32_t : 9;
        uint32_t STUPCNT : 2;
        uint32_t : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_DOEPTSIZ0 tOTG_DOEPTSIZ0;

    union tagOTG_DOEPDMA {
      __IO uint32_t DOEPDMA;
      __IO uint32_t DMADDR : 31;
    } __attribute__ ((packed));

    typedef __IO union tagOTG_DOEPDMA tOTG_DOEPDMA;

    union tagOTG_DOEPCTL {
      __IO uint32_t DOEPCTL;
      __IO struct {
        uint32_t MPSIZ : 11;
        uint32_t : 4;
        uint32_t USBAEP : 1;
        uint32_t EONUM_DPID : 1;
        uint32_t NAKSTS : 1;
        uint32_t EPTYP : 2;
        uint32_t SNPM : 1;
        uint32_t STALL : 1;
        uint32_t : 4;
        uint32_t CNAK : 1;
        uint32_t SNAK : 1;
        uint32_t SD0PID_SEVNFRM : 1;
        uint32_t SD1PID_SODDFRM : 1;
        uint32_t EPDIS : 1;
        uint32_t EPENA : 1;
      };
    };

    typedef __IO union tagOTG_DOEPCTL tOTG_DOEPCTL;

    union tagOTG_DOEPTSIZ {
      __IO uint32_t DOEPTSIZ;
      __IO struct {
        uint32_t XFRSIZ : 19;
        uint32_t PKTCNT : 10;
        uint32_t RXDPID_STUPCNT : 2;
        uint32_t : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_DOEPTSIZ tOTG_DOEPTSIZ;

    union tagOTG_PCGCCTL {
      __IO uint32_t PCGCCTL;
      __IO struct {
        uint32_t STPPCLK : 1;
        uint32_t GATEHCLK : 1;
        uint32_t : 2;
        uint32_t PHYSUSP : 1;
        uint32_t ENL1GTG : 1;
        uint32_t PHYSLEEP : 1;
        uint32_t SUSP : 1;
        uint32_t : 24;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_PCGCCTL tOTG_PCGCCTL;

    // OTG HS device class.
    class OTG_HS : public DEVICE::device
    {
    public:
      OTG_HS(const uint32_t &nBase = 0);
      OTG_HS(const OTG_HS &);
      ~OTG_HS();

    public:
      OTG_HS &operator=(const OTG_HS &);

    public:
      tOTG_GOTGCTL *getGOTGCTL(void);
      tOTG_GOTGINT *getGOTGINT(void);
      tOTG_GAHBCFG *getGAHBCFG(void);
      tOTG_GUSBCFG *getGUSBCFG(void);
      tOTG_GRSTCTL *getGRSTCTL(void);
      tOTG_GINTSTS *getGINTSTS(void);
      tOTG_GINTMSK *getGINTMSK(void);
      tOTG_GRXSTSR *getGRXSTSR(void);
      tOTG_GRXSTSP *getGRXSTSP(void);
      tOTG_GRXFSIZ *getGRXFSIZ(void);
      tOTG_HNPTXFSIZ *getHNPTXFSIZ(void);
      tOTG_DIEPTXF0 *getDIEPTXF0(void);
      tOTG_HNPTXSTS *getHNPTXSTS(void);
      tOTG_GCCFG *getGCCFG(void);
      tOTG_CID *getCID(void);
      tOTG_GLPMCFG *getGLPMCFG(void);
      tOTG_HPTXFSIZ *getHPTXFSIZ(void);
      tOTG_DIEPTXF *getDIEPTXF(const size_t &);
      tOTG_HCFG *getHCFG(void);
      tOTG_HFIR *getHFIR(void);
      tOTG_HFNUM *getHFNUM(void);
      tOTG_HPTXSTS *getHPTXSTS(void);
      tOTG_HAINT *getHAINT(void);
      tOTG_HAINTMSK *getHAINTMSK(void);
      tOTG_HFLBADDR *getHFLBADDR(void);
      tOTG_HPRT *getHPRT(void);
      tOTG_HCCHAR *getHCCHAR(const size_t &);
      tOTG_HCSPLT *getHCSPLT(const size_t &);
      tOTG_HCINT *getHCINT(const size_t &);
      tOTG_HCINTMSK *getHCINTMSK(const size_t &);
      tOTG_HCTSIZ *getHCTSIZ(const size_t &);
      tOTG_HCTSIZSG *getHCTSIZSG(const size_t &);
      tOTG_HCDMA *getHCDMA(const size_t &);
      tOTG_HCDMASG *getHCDMASG(const size_t &);
      tOTG_HCDMAB *getHCDMAB(const size_t &);
      tOTG_DCFG *getDCFG(void);
      tOTG_DCTL *getDCTL(void);
      tOTG_DSTS *getDSTS(void);
      tOTG_DIEPMSK *getDIEPMSK(void);
      tOTG_DOEPMSK *getDOEPMSK(void);
      tOTG_DAINT *getDAINT(void);
      tOTG_DAINTMSK *getDAINTMSK(void);
      tOTG_DVBUSDIS *getDVBUSDIS(void);
      tOTG_DVBUSPULSE *getDVBUSPULSE(void);
      tOTG_DTHRCTL *getDTHRCTL(void);
      tOTG_DIEPEMPMSK *getDIEPEMPMSK(void);
      tOTG_DEACHINT *getDEACHINT(void);
      tOTG_DEACHINTMSK *getDEACHINTMSK(void);
      tOTG_HS_DIEPEACHMSK1 *getHS_DIEPEACHMSK1(void);
      tOTG_HS_DOEPEACHMSK1 *getHS_DOEPEACHMSK1(void);
      tOTG_DIEPCTL *getDIEPCTL(const size_t &);
      std::array< tOTG_DIEPCTL *, 9 > getDIEPCTLArray(void);
      tOTG_DIEPINT *getDIEPINT(const size_t &);
      tOTG_DIEPTSIZ0 *getDIEPTSIZ0(void);
      tOTG_DIEPDMA *getDIEPDMA(const size_t &);
      std::array< tOTG_DIEPDMA *, 9 > getDIEPDMAArray(void);
      tOTG_DTXFSTS *getDTXFSTS(const size_t &);
      tOTG_DIEPTSIZ *getDIEPTSIZ(const size_t &);
      tOTG_DOEPCTL0 *getDOEPCTL0(void);
      tOTG_DOEPINT *getDOEPINT(const size_t &);
      tOTG_DOEPTSIZ0 *getDOEPTSIZ0(void);
      tOTG_DOEPDMA *getDOEPDMA(const size_t &);
      std::array< tOTG_DOEPDMA *, 9 > getDOEPDMAArray(void);
      tOTG_DOEPCTL *getDOEPCTL(const size_t &);
      std::array< tOTG_DOEPCTL *, 8 > getDOEPCTLArray(void);
      size_t getDOEPCTLSize(void);
      tOTG_DOEPTSIZ *getDOEPTSIZ(const size_t &);
      tOTG_PCGCCTL *getPCGCCTL(void);
      bool init(const tOperatingModes & = DEVICE_MODE);
      bool deInit(void);
      bool getOperatingMode(tOperatingModes &);
      bool getSoftDisconnect(tFlagStatus &);
      bool setOperatingMode(const tOperatingModes & = DEVICE_MODE);
      bool setGlobalInterruptState(const tFunctionalState &);
      bool setRXFIFONonEmptyInterruptState(const tFunctionalState &);
      bool setTXFIFOEmptyInterruptState(const tFunctionalState &);
      bool setModeMismatchInterruptState(const tFunctionalState &);
      bool setOTGInterruptState(const tFunctionalState &);
      bool setFSTimeoutCalibrationValue(const uint8_t &);
      bool setSRPCapabilityState(const tFunctionalState &);
      bool setHNPCapabilityState(const tFunctionalState &);
      bool setTurnaroundTimeValue(const uint8_t &);
      bool setDeviceModeScatterGatherDMAState(const tFunctionalState &);
      bool setDeviceSpeed(const tDeviceSpeeds &);
      bool setNonzeroLengthHandshakeState(const tFunctionalState &);
      bool setPeriodicFrameIntervalValue(const tFrameIntervalValues &);
      bool setSoftDisconnect(const tFlagStatus & = RESET);
      bool setPHYState(const tFunctionalState &);
      bool isRXFIFOEmpty(void);
      bool isCurrentMode(const tOperatingModes &);
      bool coreInit(const tOperatingModes &,                            \
                    const tFunctionalState & = ENABLE,                  \
                    const tFunctionalState & = ENABLE,                  \
                    const tFunctionalState & = ENABLE,                  \
                    const tFunctionalState & = ENABLE,                  \
                    const uint8_t & = 7,                                \
                    const uint8_t & = 10,                               \
                    const tFunctionalState & = ENABLE,                  \
                    const tFunctionalState & = ENABLE,                  \
                    const tFunctionalState & = ENABLE,                  \
                    const tFunctionalState & = ENABLE,                  \
                    const tFunctionalState & = ENABLE,                  \
                    const tFunctionalState & = DISABLE,                 \
                    const tFunctionalState & = DISABLE,                 \
                    const tFunctionalState & = DISABLE,                 \
                    const tFunctionalState & = ENABLE,                  \
                    const tFunctionalState & = ENABLE,                  \
                    const tFunctionalState & = ENABLE,                  \
                    const tFunctionalState & = ENABLE,                  \
                    const tFunctionalState & = DISABLE,                 \
                    const tFunctionalState & = DISABLE,                 \
                    const tFunctionalState & = DISABLE,                 \
                    const tFunctionalState & = DISABLE,                 \
                    const tFunctionalState & = DISABLE,                 \
                    const tFunctionalState & = DISABLE,                 \
                    const tFunctionalState & = DISABLE,                 \
                    const tFunctionalState & = DISABLE,                 \
                    const tFunctionalState & = DISABLE,                 \
                    const tFunctionalState & = DISABLE,                 \
                    const tFunctionalState & = DISABLE,                 \
                    const tFunctionalState & = DISABLE,                 \
                    const tFunctionalState & = DISABLE,                 \
                    const tFunctionalState & = DISABLE,                 \
                    const tFunctionalState & = DISABLE,                 \
                    const tFunctionalState & = DISABLE);
      bool coreDeinit(void);
      bool deviceInit(const tFunctionalState & = ENABLE,                \
                      const uint16_t & = 512,                           \
                      const tFunctionalState & = DISABLE,               \
                      const uint16_t & = 512,                           \
                      const tDeviceSpeeds & = FULL_SPEED_FS_PHY);
      bool hostInit(void);

    private:
      // Registers pointers.
      tOTG_GOTGCTL *m_pGOTGCTL;
      tOTG_GOTGINT *m_pGOTGINT;
      tOTG_GAHBCFG *m_pGAHBCFG;
      tOTG_GUSBCFG *m_pGUSBCFG;
      tOTG_GRSTCTL *m_pGRSTCTL;
      tOTG_GINTSTS *m_pGINTSTS;
      tOTG_GINTMSK *m_pGINTMSK;
      tOTG_GRXSTSR *m_pGRXSTSR;
      tOTG_GRXSTSP *m_pGRXSTSP;
      tOTG_GRXFSIZ *m_pGRXFSIZ;
      tOTG_HNPTXFSIZ *m_pHNPTXFSIZ;
      tOTG_DIEPTXF0 *m_pDIEPTXF0;
      tOTG_HNPTXSTS *m_pHNPTXSTS;
      tOTG_GCCFG *m_pGCCFG;
      tOTG_CID *m_pCID;
      tOTG_GLPMCFG *m_pGLPMCFG;
      tOTG_HPTXFSIZ *m_pHPTXFSIZ;
      std::array< tOTG_DIEPTXF *, 7 > m_sDIEPTXF;
      tOTG_HCFG *m_pHCFG;
      tOTG_HFIR *m_pHFIR;
      tOTG_HFNUM *m_pHFNUM;
      tOTG_HPTXSTS *m_pHPTXSTS;
      tOTG_HAINT *m_pHAINT;
      tOTG_HAINTMSK *m_pHAINTMSK;
      tOTG_HFLBADDR *m_pHFLBADDR;
      tOTG_HPRT *m_pHPRT;
      std::array< tOTG_HCCHAR *, 16 > m_sHCCHAR;
      std::array< tOTG_HCSPLT *, 16 > m_sHCSPLT;
      std::array< tOTG_HCINT *, 16 > m_sHCINT;
      std::array< tOTG_HCINTMSK *, 16 > m_sHCINTMSK;
      std::array< tOTG_HCTSIZ *, 16 > m_sHCTSIZ;
      std::array< tOTG_HCTSIZSG *, 16 > m_sHCTSIZSG;
      std::array< tOTG_HCDMA *, 16 > m_sHCDMA;
      std::array< tOTG_HCDMASG *, 16 > m_sHCDMASG;
      std::array< tOTG_HCDMAB *, 16 > m_sHCDMAB;
      tOTG_DCFG *m_pDCFG;
      tOTG_DCTL *m_pDCTL;
      tOTG_DSTS *m_pDSTS;
      tOTG_DIEPMSK *m_pDIEPMSK;
      tOTG_DOEPMSK *m_pDOEPMSK;
      tOTG_DAINT *m_pDAINT;
      tOTG_DAINTMSK *m_pDAINTMSK;
      tOTG_DVBUSDIS *m_pDVBUSDIS;
      tOTG_DVBUSPULSE *m_pDVBUSPULSE;
      tOTG_DTHRCTL *m_pDTHRCTL;
      tOTG_DIEPEMPMSK *m_pDIEPEMPMSK;
      tOTG_DEACHINT *m_pDEACHINT;
      tOTG_DEACHINTMSK *m_pDEACHINTMSK;
      tOTG_HS_DIEPEACHMSK1 *m_pHS_DIEPEACHMSK1;
      tOTG_HS_DOEPEACHMSK1 *m_pHS_DOEPEACHMSK1;
      std::array< tOTG_DIEPCTL *, 9 > m_sDIEPCTL;
      std::array< tOTG_DIEPINT *, 9 > m_sDIEPINT;
      tOTG_DIEPTSIZ0 *m_pDIEPTSIZ0;
      std::array< tOTG_DIEPDMA *, 9 > m_sDIEPDMA;
      std::array< tOTG_DTXFSTS *, 9 > m_sDTXFSTS;
      std::array< tOTG_DIEPTSIZ *, 8 > m_sDIEPTSIZ;
      tOTG_DOEPCTL0 *m_pDOEPCTL0;
      std::array< tOTG_DOEPINT *, 9 > m_sDOEPINT;
      tOTG_DOEPTSIZ0 *m_pDOEPTSIZ0;
      std::array< tOTG_DOEPDMA *, 9 > m_sDOEPDMA;
      std::array< tOTG_DOEPCTL *, 8 > m_sDOEPCTL;
      std::array< tOTG_DOEPTSIZ *, 8 > m_sDOEPTSIZ;
      tOTG_PCGCCTL *m_pPCGCCTL;
    };

  }

#ifdef __cplusplus
}
#endif

#endif // __STM32H7XX_OTG_HS_HPP

// end of stm32h7xx_otg_hs.hpp file.
