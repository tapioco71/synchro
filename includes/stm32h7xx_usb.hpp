//-*- mode: c++; indent-tabs-mode: nil; coding: utf-8; show-trailing-whitespace: t -*-
// stm32f7xx_usb.hpp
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

#ifndef __STM32F7XX_USB_HPP
#define __STM32F7XX_USB_HPP

#include <cstdint>
#include <cinttypes>

#include "utilities.hpp"
#include "queue.hpp"
#include "error.hpp"
#include "stm32f7xx.hpp"
#include "core_cm7.hpp"
#include "stm32f7xx_it.hpp"
#include "stm32f7xx_rcc.hpp"

#define USB_OTG_FS_BASE ((uint32_t) (AHB2BUS_BASE + 0x00000))
#define USB_OTG_HS_BASE ((uint32_t) (AHB1BUS_BASE + 0x40000))

/* Exported constants --------------------------------------------------------*/

#ifdef __cplusplus
extern "C" {
#endif

#if !defined (USB_DEVICE_MODE || USB_HOST_MODE)
#error "No USB mode selected."
#endif

  namespace USB {

    //
    // USB Peripheral.
    //

    enum tagPWRRegistersOffsets {
      OTG_FS_GOTGCTL = 0x000,
      OTG_FS_GOTGINT = 0x004,
      OTG_FS_GAHBCFG = 0x008,
      OTG_FS_GUSBCFG = 0x00c,
      OTG_FS_GRSTCTL = 0x010,
      OTG_FS_GINTSTS = 0x014,
      OTG_FS_GINTMSK = 0x018,
      OTG_FS_GRXSTSR = 0x01c,
      OTG_FS_GRXSTSP = 0x020,
      OTG_FS_GRXFSIZ = 0x024,
#ifdef USB_HOST_MODE
      OTG_FS_HNPTXFSIZ = 0x028,
      OTG_FS_HNPTXSTS = 0x02c,
#endif
#ifdef USB_DEVICE_MODE
      OTG_FS_DIEPTXF0 = 0x028,
#endif
      OTG_FS_GCCFG = 0x038,
      OTG_FS_CID = 0x03c,
      OTG_FS_HPTXFSIZ = 0x100,
      OTG_FS_DIEPTXF1 = 0x104,
      OTG_FS_DIEPTXF2 = 0x108,
      OTG_FS_DIEPTXF3 = 0x10c,
#ifdef USB_HOST_MODE
      OTG_FS_HCFG = 0x400,
      OTG_FS_HFIR = 0x404,
      OTG_FS_HFNUM = 0x408,
      OTG_FS_HPTXSTS = 0x410,
      OTG_FS_HAINT = 0x414,
      OTG_FS_HAINTMSK = 0x418,
      OTG_FS_HPRT = 0x440,
      OTG_FS_HCCHARO = 0x500,
      OTG_FS_HCINT0 = 0x508,
      OTG_FS_HCINTMSK0 = 0x50c,
      OTG_FS_HCTSIZ0 = 0x510,
      OTG_FS_HCCHAR1 = 0x520,
      OTG_FS_HCINT1 = 0x528,
      OTG_FS_HCINTMSK1 = 0x52c,
      OTG_FS_HCTSIZ1 = 0x530,
      OTG_FS_HCCHAR2 = 0x540,
      OTG_FS_HCINT2 = 0x548,
      OTG_FS_HCINTMSK2 = 0x54c,
      OTG_FS_HCTSIZ2 = 0x550,
      OTG_FS_HCCHAR3 = 0x560,
      OTG_FS_HCINT3 = 0x568,
      OTG_FS_HCINTMSK3 = 0x56c,
      OTG_FS_HCTSIZ3 = 0x570,
      OTG_FS_HCCHAR4 = 0x580,
      OTG_FS_HCINT4 = 0x588,
      OTG_FS_HCINTMSK4 = 0x58c,
      OTG_FS_HCTSIZ4 = 0x590,
      OTG_FS_HCCHAR5 = 0x5a0,
      OTG_FS_HCINT5 = 0x5a8,
      OTG_FS_HCINTMSK5 = 0x5ac,
      OTG_FS_HCTSIZ5 = 0x5b0,
      OTG_FS_HCCHAR6 = 0x5c0,
      OTG_FS_HCINT6 = 0x5c8,
      OTG_FS_HCINTMSK6 = 0x5cc,
      OTG_FS_HCTSIZ6 = 0x5d0,
      OTG_FS_HCCHAR7 = 0x5e0,
      OTG_FS_HCINT7 = 0x5e8,
      OTG_FS_HCINTMSK7 = 0x5ec,
      OTG_FS_HCTSIZ7 = 0x5f0,
#endif
#ifdef USB_DEVICE_MODE
      OTG_FS_DCFG = 0x800,
      OTG_FS_DCTL = 0x804,
      OTG_FS_DSTS = 0x808,
      OTG_FS_DIEPMSK = 0x810,
      OTG_FS_DOEPMSK = 0x814,
      OTG_FS_DAINT = 0x818,
      OTG_FS_DAINTMSK = 0x81c,
      OTG_FS_DVBUSDIS = 0x828,
      OTG_FS_DVBUSPULSE = 0x82c,
      OTG_FS_DIEPEMPMSK = 0x834,
      OTG_FS_DIEPCTL0 = 0x900,
      OTG_FS_DIEPINT0 = 0x908,
      OTG_FS_DIEPTSIZ0 = 0x910,
      OTG_FS_DTXFSTS0 = 0x918,
      OTG_FS_DIEPCTL1 = 0x920,
      OTG_FS_DIEPINT1 = 0x928,
      OTG_FS_DIEPTSIZ1 = 0x930,
      OTG_FS_DTXFSTS1 = 0x938,
      OTG_FS_DIEPCTL2 = 0x940,
      OTG_FS_DIEPINT2 = 0x948,
      OTG_FS_DIEPTSIZ2 = 0x950,
      OTG_FS_DTXFSTS2 = 0x958,
      OTG_FS_DIEPCTL3 = 0x960,
      OTG_FS_DIEPINT3 = 0x968,
      OTG_FS_DIEPTSIZ3 = 0x970,
      OTG_FS_DTXFSTS3 = 0x978,
      OTG_FS_DOEPCTL0 = 0xb00,
      OTG_FS_DOEPINT0 = 0xb08,
      OTG_FS_DOEPTSIZ0 = 0xb10,
      OTG_FS_DOEPCTL1 = 0xb20,
      OTG_FS_DOEPINT1 = 0xb28,
      OTG_FS_DOEPTSIZ1 = 0xb30,
      OTG_FS_DOEPCTL2 = 0xb40,
      OTG_FS_DOEPINT2 = 0xb48,
      OTG_FS_DOEPTSIZ2 = 0xb50,
      OTG_FS_DOEPCTL3 = 0xb60,
      OTG_FS_DOEPINT3 = 0xb68,
      OTG_FS_DOEPTSIZ3 = 0xb70,
#endif
      OTG_FS_PCGCCTL = 0xe00
    };

    union tagOTG_FS_GOTGCTL {
      __IO uint32_t GOTGCTL;
      __IO struct {
#ifdef USB_DEVICE_MODE
        uint32_t SRQSCS : 1;
        uint32_t SRQ : 1;
#else
        uint32_t : 2;
#endif
        uint32_t : 6;
#ifdef USB_DEVICE_MODE
        uint32_t HNGSCS : 1;
        uint32_t HNPRQ : 1;
#else
        uint32_t : 2;
#endif
#ifdef USB_HOST_MODE
        uint32_t HSHNPEN : 1;
#else
        uint32_t : 1;
#endif
#ifdef USB_DEVICE_MODE
        uint32_t DHNPEN : 1;
#else
        uitn32_t : 1;
#endif
        uint32_t : 4;
        uint32_t CIDSTS : 1;
#ifdef USB_HOST_MODE
        uint32_t DBCT : 1;
        uint32_t ASVLD : 1;
#else
        uint32_t : 2;
#endif
#ifdef USB_DEVICE_MODE
        uint32_t BSVLD : 1;
#else
        uint32_t : 1;
#endif
        uint32_t : 12;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_FS_GOTGCTL tOTG_FS_GOTGCTL;

    union tagOTG_FS_GOTGINT {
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
#ifdef USB_HOST_MODE
        uint32_t DBCDNE : 1;
#else
        uint32_t : 1;
#endif
        uint32_t : 12;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_FS_GOTGINT tOTG_FS_GOTGINT;

    union tagOTG_FS_GAHBCFG {
      __IO uint32_t GAHBCFG;
      __IO struct {
        uint32_t GINTMSK : 1;
        uint32_t : 6;
        uint32_t TXFELVL : 1;
#ifdef USB_HOST_MODE
        uint32_t PTXFELVL : 1;
#else
        uint32_t : 1;
#endif
        uint32_t : 23;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_FS_GAHBCFG tOTG_FS_GAHBCFG;

    union tagOTG_FS_GUSBCFG {
      __IO uint32_t GUSBCFG;
      __IO struct {
        uint32_t TOCAL : 3;
        uint32_t : 3;
        uint32_t PHYSEL : 1;
        uint32_t : 1;
        uint32_t SRPCAP : 1;
        uint32_t HNPCAP : 1;
#ifdef USB_DEVICE_MODE
        uint32_t TRDT : 4;
#else
        uint32_t : 1;
#endif
        uint32_t : 15;
        uint32_t FHMOD : 1;
        uint32_t FDMOD : 1;
        uint32_t CTXPKT : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_FS_GUSBCFG tOTG_FS_GUSBCFG;

    union tagOTG_FS_GRSTCTL {
      __IO uint32_t GRSTCTL;
      __IO struct {
        uint32_t CSRST : 1;
        uint32_t HSRST : 1;
#ifdef USB_HOST_MODE
        uint32_t FCRST : 1;
#else
        uint32_t : 1;
#endif
        uint32_t : 1;
        uint32_t RXFFLSH : 1;
        uint32_t TXFFLSH : 1;
        uint32_t TXFNUM : 5;
        uint32_t : 20;
        uint32_t AHBIDL : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_FS_GRSTCTL tOTG_FS_GRSTCTL;

    union tagOTG_FS_GINTSTS {
      __IO uint32_t GINTSTS;
      __IO struct {
        uint32_t CMOD : 1;
        uint32_t MMIS : 1;
        uint32_t OTGINT : 1;
        uint32_t SOF : 1;
        uint32_t RXFLVL : 1;
#ifdef USB_HOST_MODE
        uint32_t NPTXFE : 1;
#else
        uint32_t : 1;
#endif
#ifdef USB_DEVICE_MODE
        uint32_t GINAKEFF : 1;
        uint32_t GONAKEFF : 1;
#else
        uint32_t : 2;
#endif
        uint32_t : 2;
#ifdef USB_DEVICE_MODE
        uint32_t ESUSP : 1;
        uint32_t USBSUSP : 1;
        uint32_t USBRST : 1;
        uint32_t ENUMDNE : 1;
        uint32_t ISOODRP : 1;
        uint32_t EOPF : 1;
#else
        uint32_t : 6;
#endif
        uint32_t : 2;
#ifdef USB_DEVICE_MODE
        uint32_t IEPINT : 1;
        uint32_t OEPINT : 1;
        uint32_t IISOIXFR : 1;
#else
        uint32_t : 3;
#endif
#ifdef USB_HOST_MODE
        uint32_t IPXFR : 1;
#endif
#ifdef USB_DEVICE_MODE
        uint32_t INCOMPISOOUT : 1;
#endif
        uint32_t : 2;
#ifdef USB_HOST_MODE
        uint32_t HPRTINT : 1;
        uint32_t HCINT : 1;
        uint32_t PTXFE : 1;
#else
        uint32_t : 3;
#endif
        uint32_t : 1;
        uint32_t CIDSCHG : 1;
#ifdef USB_HOST_MODE
        uint32_t DISCINT : 1;
#else
        uint32_t : 1;
#endif
        uint32_t SRQINT : 1;
        uint32_t WKUPINT : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_FS_GINTSTS tOTG_FS_GINTSTS;

    union tagOTG_FS_GINTMSK {
      __IO uint32_t GINTMSK;
      __IO struct {
        uint32_t : 1;
        uint32_t MMISM : 1;
        uint32_t OTGINT : 1;
        uint32_t SOFM : 1;
        uint32_t RXFLVLM : 1;
#ifdef USB_HOST_MODE
        uint32_t NPTXFEM : 1;
#else
        uint32_t : 1;
#endif
#ifdef USB_DEVICE_MODE
        uint32_t GINAKEFFM : 1;
        uint32_t GONAKEFFM : 1;
        uint32_t ESUSPM : 1;
        uint32_t USBSUSPM : 1;
        uint32_t USBRST : 1;
        uint32_t ENUMDNEM : 1;
        uint32_t ISOODRPM : 1;
        uint32_t EOPFM : 1;
#else
        uint32_t : 8;
#endif
        uint32_t : 2;
#ifdef USB_DEVICE_MODE
        uint32_t IEPINT : 1;
        uint32_t OEPINT : 1;
        uint32_t IISOIXFRM : 1;
#else
        uint32_t : 3;
#endif
#ifdef USB_HOST_MODE
        uint32_t IPXFRM : 1;
#endif
#ifdef USB_DEVICE_MODE
        uint32_t IISOOXFRM : 1;
#endif
        uint32_t : 2;
#ifdef USB_HOST_MODE
        uint32_t PRTIM : 1;
        uint32_t HCIM : 1;
        uint32_t PTXFEM : 1;
#else
        uint32_t : 3;
#endif
        uint32_t : 1;
        uint32_t CIDSCHGM : 1;
#ifdef USB_DEVICE_MODE
        uint32_t DISCINT : 1;
#else
        uint32_t : 1;
#endif
        uint32_t SRQIM : 1;
        uint32_t WUIM : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_FS_GINTMSK tOTG_FS_GINTMSK;

#ifdef USB_HOST_MODE
    union tagOTG_FS_GRXSTSR {
      __IO uint32_t GRXSTSR;
      __IO struct {
        uint32_t CHNUM : 4;
        uint32_t BCNT : 11;
        uint32_t DPID : 2;
        uint32_t PKTSTS : 4;
        uint32_t : 11;
      } __attribute__ ((packed));
    } __attribute__ ((packed));
#endif
#ifdef USB_DEVICE_MODE
    union tagOTG_FS_GRXSTSR {
      __IO uint32_t GRXSTSR;
      __IO struct {
        uint32_t EPNUM : 4;
        uint32_t BCNT : 11;
        uint32_t DPID : 2;
        uint32_t PKTSTS : 4;
        uint32_t FRMNUM : 4;
        uint32_t : 7;
      } __attribute__ ((packed));
    } __attribute__ ((packed));
#endif

    union tagOTG_FS_GRXFSIZ {
      __IO uint32_t GRXFSIZ;
      __IO struct {
        uint32_t RXFD : 16;
        uint32_t : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_FS_GRXFSIZ tOTG_FS_GRXFSIZ;

#ifdef USB_HOST_MODE
    union tagOTG_FS_HNPTXFSIZ {
      __IO uint32_t HNPTXFSIZ;
      __IO struct {
        uint32_t NPTXFSA : 16;
        uint32_t NPTXFD : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_FS_HNPTXFSIZ tOTG_FS_HNPTXFSIZ;
#endif
#ifdef USB_DEVICE_MODE
    union tagOTG_FS_DIEPTXF0 {
      __IO uint32_t DIEPTXF0;
      __IO struct {
        uint32_t TX0FSA : 16;
        uint32_t TX0FD : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_FS_DIEPTXF0;
#endif

#ifdef USB_HOST_MODE
    union tagOTG_FS_GRXSTSP {
      __IO uint32_t GRXSTSP;
      __IO struct {
        uint32_t CHNUM : 4;
        uint32_t BCNT : 11;
        uint32_t DPID : 2;
        uint32_t PKTSTS : 4;
        uint32_t : 11;
      } __attribute__ ((packed));
    } __attribute__ ((packed));
#endif
#ifdef USB_DEVICE_MODE
    union tagOTG_FS_GRXSTSP {
      __IO uint32_t GRXSTSP;
      __IO struct {
        uint32_t EPNUM : 4;
        uint32_t BCNT : 11;
        uint32_t DPID : 2;
        uint32_t PKTSTS : 4;
        uint32_t FRMNUM : 4;
        uint32_t : 7;
      } __attribute__ ((packed));
    } __attribute__ ((packed));
#endif

    typedef __IO union tagOTG_FS_GRXSTSP tOTG_FS_GRXSTSP;

#ifdef USB_HOST_MODE
    union tagOTG_FS_HNPTXSTS {
      __IO uint32_t HNPTXSTS;
      __IO struct {
        uint32_t NPTXFSAV : 16;
        uint32_t NPTQXSAV : 8;
        uint32_t NPTXQTOP : 7;
        uint32_t : 1;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_FS_HNPTXSTS tOTG_FS_HNPTXSTS;
#endif

    union tagOTG_FS_GCCFG {
      __IO uint32_t GCCFG;
      __IO struct {
        uint32_t : 16;
        uint32_t PWRDWN : 1;
        uint32_t : 1;
        uint32_t VBUSASEN : 1;
        uint32_t VBUSBSEN : 1;
        uint32_t SOFOUTEN : 1;
        uint32_t NOVBUSSENS : 1;
        uint32_t : 10;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_FS_GCCFG tOTG_FS_HCCFG;

    union tagOTG_FS_CID {
      __IO uint32_t CID;
      __IO struct {
        uint32_t PRODUCT_ID : 32;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagOTG_FS_CID tOTG_FS_CID;

    // OTG FS class
    class USB_OTG_FS : public device {
    public:
      USB_OTG_FS(const uint32_t &base = 0)
      {
        if (base != 0)
          setBase(base);
        else
          setBase(USB_OTG_FS_BASE);
        this -> m_pRCC = nullptr;
        this -> m_pSCB = nullptr;
      }

      USB_OTG_FS(const PWR &a)
      {
        *this = a;
      }

      ~USB_OTG_FS()
      {
      }

    public:
      PWR &operator=(const USB_OTG_FS &a)
      {
        this -> m_pRCC = a.m_pRCC;
        this -> m_pSCB = a.m_pSCB;
        return *this;
      }

    private:
      CORE::SCB *m_pSCB;
      RCC::RCC *m_pRCC;

    public:

      // Function used to set the PWR configuration to the enable state
      void init(RCC::RCC *, CORE::SCB *);

      // Function used to set the PWR configuration to the default reset state
      void deInit(void);

    };

  }

#ifdef __cplusplus
}
#endif

#endif // __STM32F7XX_USB_HPP

// end of stm32f7xx_usb.hpp file.
