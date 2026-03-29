//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// core_cm7.hpp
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

#ifndef __CORE_CM7_HPP
#define __CORE_CM7_HPP

#include <algorithm>
#include <array>
#include <cinttypes>
#include <cstdint>
#include <exception>
#include <stdexcept>
#include <iterator>

#include "utilities.hpp"
#include "device.hpp"
#include "core_cm7_types.hpp"
#include "core_cm7_func.hpp"

#ifdef __cplusplus
  extern "C" {
#endif

// check device defines and use defaults
#if defined __CHECK_DEVICE_DEFINES
#ifndef __CORTEX_M
#define __CORTEX_M 0x07
#warning "__CORTEX_M not defined in device header file; using default!"
#endif

#ifndef __CM7_REV
#define __CM7_REV 0x0000
#warning "__CM7_REV not defined in device header file; using default!"
#endif

#ifndef __FPU_PRESENT
#define __FPU_PRESENT 1
#warning "__FPU_PRESENT not defined in device header file; using default!"
#endif

#ifndef __MPU_PRESENT
#define __MPU_PRESENT 1
#warning "__MPU_PRESENT not defined in device header file; using default!"
#endif

#ifndef __NVIC_PRIO_BITS
#define __NVIC_PRIO_BITS 4
#warning "__NVIC_PRIO_BITS not defined in device header file; using default!"
#endif

#ifndef __Vendor_SysTickConfig
#define __Vendor_SysTickConfig 0
#warning "__Vendor_SysTickConfig not defined in device header file; using default!"
#endif
#endif

#include "core_cm7_instr.hpp"
#include "core_cm7_func.hpp"
#include "core_cm7_simd.hpp"

// NVIC Vectors Table possible relocations.
#define NVIC_VectTab_RAM ((uint32_t) 0x20000000)
#define NVIC_VectTab_FLASH ((uint32_t) 0x08000000)

#define IS_NVIC_VECTTAB(VECTTAB) (((VECTTAB) == NVIC_VectTab_RAM) ||    \
                                  ((VECTTAB) == NVIC_VectTab_FLASH))

#define NVIC_LP_SEVONPEND ((uint8_t) 0x10)
#define NVIC_LP_SLEEPDEEP ((uint8_t) 0x04)
#define NVIC_LP_SLEEPONEXIT ((uint8_t) 0x02)

#define IS_NVIC_LP(LP) (((LP) == NVIC_LP_SEVONPEND) ||  \
                        ((LP) == NVIC_LP_SLEEPDEEP) ||  \
                        ((LP) == NVIC_LP_SLEEPONEXIT))

// 0 bits for pre-emption priority 4 bits for subpriority
#define NVIC_PriorityGroup_0 ((uint32_t) 0x700)
// 1 bits for pre-emption priority 3 bits for subpriority
#define NVIC_PriorityGroup_1 ((uint32_t) 0x600)
// 2 bits for pre-emption priority 2 bits for subpriority
#define NVIC_PriorityGroup_2 ((uint32_t) 0x500)
// 3 bits for pre-emption priority 1 bits for subpriority
#define NVIC_PriorityGroup_3 ((uint32_t) 0x400)
// 4 bits for pre-emption priority 0 bits for subpriority
#define NVIC_PriorityGroup_4 ((uint32_t) 0x300)

#define IS_NVIC_PRIORITY_GROUP(GROUP) (((GROUP) == NVIC_PriorityGroup_0) || \
                                       ((GROUP) == NVIC_PriorityGroup_1) || \
                                       ((GROUP) == NVIC_PriorityGroup_2) || \
                                       ((GROUP) == NVIC_PriorityGroup_3) || \
                                       ((GROUP) == NVIC_PriorityGroup_4))
#define IS_NVIC_PREEMPTION_PRIORITY(PRIORITY) ((PRIORITY) < 0x10)
#define IS_NVIC_SUB_PRIORITY(PRIORITY) ((PRIORITY) < 0x10)
#define IS_NVIC_OFFSET(OFFSET) ((OFFSET) < 0x000FFFFF)

#define FPU_COPROCESSOR_0 0x0
#define FPU_COPROCESSOR_1 0x1
#define FPU_COPROCESSORS_BOTH 0x3
#define FPU_COPROCESSOR_ACCESS_DENIED 0x0
#define FPU_COPROCESSOR_PRIVILEGED_ACCESS_ONLY 0x1
#define FPU_COPROCESSOR_RESERVED_ACCESS_ONLY 0x2
#define FPU_COPROCESSOR_FULL_ACCESS 0x3

#define IS_FPU_COPROCESSOR_NUMBER(NUMBER) (((NUMBER) == FPU_COPROCESSOR_1) || \
                                           ((NUMBER) == FPU_COPROCESSOR_2) || \
                                           ((NUMBER) == FPU_COPROCESSORS_BOTH))
#define IS_FPU_COPROCESSOR_ACCESS_FLAG(FLAG) (((FLAG) == FPU_COPROCESSOR_ACCESS_DENIED) || \
                                              ((FLAG) == FPU_COPROCESSOR_PRIVILEGED_ACCESS_ONLY) || \
                                              ((FLAG) == FPU_COPROCESSOR_RESERVED_ACCESS_ONLY) || \
                                              ((FLAG) == FPU_COPROCESSOR_FULL_ACCESS))

#define SysTick_CLKSource_HCLK_Div8 ((uint32_t) 0xFFFFFFFB)
#define SysTick_CLKSource_HCLK ((uint32_t) 0x00000004)

namespace CORE
{

  // Devices address bases.
  enum tagCoreBases {
    SYSTICK_BASE     = ((uint32_t) 0xe000e010),
    NVIC_BASE        = ((uint32_t) 0xe000e100),
    SCB_BASE         = ((uint32_t) 0xe000ed00),
    CPU_BASE         = ((uint32_t) 0xe000ed70),
    MPU_BASE         = ((uint32_t) 0xe000ed90),
    FPU_BASE         = ((uint32_t) 0xe000ef30),
    CACHE_BASE       = ((uint32_t) 0xe000ef50),
    ACCESS_BASE      = ((uint32_t) 0xe000ef90)
  };

  //
  // NVIC Core Peripheral.
  //

  // NVIC Registers Offsets.
  enum tagNVICOffsets {
    NVIC_ISER0 = 0x000,
    NVIC_ISER1 = 0x004,
    NVIC_ISER2 = 0x008,
    NVIC_ISER3 = 0x00c,
    NVIC_ISER4 = 0x010,
    NVIC_ISER5 = 0x014,
    NVIC_ISER6 = 0x018,
    NVIC_ISER7 = 0x01c,
    NVIC_ICER0 = 0x080,
    NVIC_ICER1 = 0x084,
    NVIC_ICER2 = 0x088,
    NVIC_ICER3 = 0x08c,
    NVIC_ICER4 = 0x090,
    NVIC_ICER5 = 0x094,
    NVIC_ICER6 = 0x098,
    NVIC_ICER7 = 0x09c,
    NVIC_ISPR0 = 0x100,
    NVIC_ISPR1 = 0x104,
    NVIC_ISPR2 = 0x108,
    NVIC_ISPR3 = 0x10c,
    NVIC_ISPR4 = 0x110,
    NVIC_ISPR5 = 0x114,
    NVIC_ISPR6 = 0x118,
    NVIC_ISPR7 = 0x11c,
    NVIC_ICPR0 = 0x180,
    NVIC_ICPR1 = 0x184,
    NVIC_ICPR2 = 0x188,
    NVIC_ICPR3 = 0x18c,
    NVIC_ICPR4 = 0x190,
    NVIC_ICPR5 = 0x194,
    NVIC_ICPR6 = 0x198,
    NVIC_ICPR7 = 0x19c,
    NVIC_IABR0 = 0x200,
    NVIC_IABR1 = 0x204,
    NVIC_IABR2 = 0x208,
    NVIC_IABR3 = 0x20c,
    NVIC_IABR4 = 0x210,
    NVIC_IABR5 = 0x214,
    NVIC_IABR6 = 0x218,
    NVIC_IABR7 = 0x21c,
    NVIC_IPR0  = 0x300,
    NVIC_IPR1  = 0x304,
    NVIC_IPR2  = 0x308,
    NVIC_IPR3  = 0x30c,
    NVIC_IPR4  = 0x310,
    NVIC_IPR5  = 0x314,
    NVIC_IPR6  = 0x318,
    NVIC_IPR7  = 0x31c,
    NVIC_IPR8  = 0x320,
    NVIC_IPR9  = 0x324,
    NVIC_IPR10 = 0x328,
    NVIC_IPR11 = 0x32c,
    NVIC_IPR12 = 0x330,
    NVIC_IPR13 = 0x334,
    NVIC_IPR14 = 0x338,
    NVIC_IPR15 = 0x33c,
    NVIC_IPR16 = 0x340,
    NVIC_IPR17 = 0x344,
    NVIC_IPR18 = 0x348,
    NVIC_IPR19 = 0x34c,
    NVIC_IPR20 = 0x350,
    NVIC_IPR21 = 0x354,
    NVIC_IPR22 = 0x358,
    NVIC_IPR23 = 0x35c,
    NVIC_IPR24 = 0x360,
    NVIC_IPR25 = 0x364,
    NVIC_IPR26 = 0x368,
    NVIC_IPR27 = 0x36c,
    NVIC_IPR28 = 0x370,
    NVIC_IPR29 = 0x374,
    NVIC_IPR30 = 0x378,
    NVIC_IPR31 = 0x37c,
    NVIC_IPR32 = 0x380,
    NVIC_IPR33 = 0x384,
    NVIC_IPR34 = 0x388,
    NVIC_IPR35 = 0x38c,
    NVIC_IPR36 = 0x390,
    NVIC_IPR37 = 0x394,
    NVIC_IPR38 = 0x398,
    NVIC_IPR39 = 0x39c,
    NVIC_IPR40 = 0x3a0,
    NVIC_IPR41 = 0x3a4,
    NVIC_IPR42 = 0x3a8,
    NVIC_IPR43 = 0x3ac,
    NVIC_IPR44 = 0x3b0,
    NVIC_IPR45 = 0x3b4,
    NVIC_IPR46 = 0x3b8,
    NVIC_IPR47 = 0x3bc,
    NVIC_IPR48 = 0x3c0,
    NVIC_IPR49 = 0x3c4,
    NVIC_IPR50 = 0x3c8,
    NVIC_IPR51 = 0x3cc,
    NVIC_IPR52 = 0x3d0,
    NVIC_IPR53 = 0x3d4,
    NVIC_IPR54 = 0x3d8,
    NVIC_IPR55 = 0x3dc,
    NVIC_IPR56 = 0x3e0,
    NVIC_IPR57 = 0x3e4,
    NVIC_IPR58 = 0x3e8,
    NVIC_IPR59 = 0x3ec,
    NVIC_STIR  = 0xe00
  };

  // ISER registers.
  union tagNVIC_ISER {
    __IO uint32_t ISER;
    __IO uint32_t SETENA;
  } __attribute__ ((packed));

  typedef __IO union tagNVIC_ISER tNVIC_ISER;

  // ICER registers.
  union tagNVIC_ICER {
    __IO uint32_t ICER;
    __IO uint32_t CLRENA;
  } __attribute__ ((packed));

  typedef __IO union tagNVIC_ICER tNVIC_ICER;

  // ISPR registers.
  union tagNVIC_ISPR {
    __IO uint32_t ISPR;
    __IO uint32_t SETPEND;
  } __attribute__ ((packed));

  typedef __IO union tagNVIC_ISPR tNVIC_ISPR;

  // ICPR registers.
  union tagNVIC_ICPR {
    __IO uint32_t ICPR;
    __IO uint32_t CLRPEND;
  } __attribute__ ((packed));

  typedef __IO union tagNVIC_ICPR tNVIC_ICPR;

  // IABR registers.
  union tagNVIC_IABR {
    __IO uint32_t IABR;
    __IO uint32_t ACTIVE;
  } __attribute__ ((packed));

  typedef __IO union tagNVIC_IABR tNVIC_IABR;

  // IPR registers.
  union tagNVIC_IPR {
    __IO uint32_t IPR;
    __IO struct {
      uint32_t PRI0 : 1;
      uint32_t PRI1 : 1;
      uint32_t PRI2 : 1;
      uint32_t PRI3 : 1;
      uint32_t PRI4 : 1;
      uint32_t PRI5 : 1;
      uint32_t PRI6 : 1;
      uint32_t PRI7 : 1;
      uint32_t PRI8 : 1;
      uint32_t PRI9 : 1;
      uint32_t PRI10 : 1;
      uint32_t PRI11 : 1;
      uint32_t PRI12 : 1;
      uint32_t PRI13 : 1;
      uint32_t PRI14 : 1;
      uint32_t PRI15 : 1;
      uint32_t PRI16 : 1;
      uint32_t PRI17 : 1;
      uint32_t PRI18 : 1;
      uint32_t PRI19 : 1;
      uint32_t PRI20 : 1;
      uint32_t PRI21 : 1;
      uint32_t PRI22 : 1;
      uint32_t PRI23 : 1;
      uint32_t PRI24 : 1;
      uint32_t PRI25 : 1;
      uint32_t PRI26 : 1;
      uint32_t PRI27 : 1;
      uint32_t PRI28 : 1;
      uint32_t PRI29 : 1;
      uint32_t PRI30 : 1;
      uint32_t PRI31 : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagNVIC_IPR tNVIC_IPR;

  // NVIC STIR Register.
  union tagNVIC_STIR {
    __IO uint32_t STIR;
    __IO struct {
      uint32_t INTID : 9;
      uint32_t : 23;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagNVIC_STIR tNVIC_STIR;

  class SCB;

  // NVIC class definition.
  class NVIC : public DEVICE::device {
  public:
    NVIC(const uint32_t &nBase = 0);
    NVIC(const NVIC &);
    ~NVIC();

  public:
    NVIC &operator=(const NVIC &);

  private:
    SCB *m_pSCB;

  public:
    tNVIC_ISER *getISER(const size_t &);
    std::array< tNVIC_ISER *, 8 > getISERArray(void);
    tNVIC_ICER *getICER(const size_t &);
    std::array< tNVIC_ICER *, 8 > getICERArray(void);
    tNVIC_ISPR *getISPR(const size_t &);
    std::array< tNVIC_ISPR *, 8 > getISPRArray(void);
    tNVIC_ICPR *getICPR(const size_t &);
    std::array< tNVIC_ICPR *, 8 > getICPRArray(void);
    tNVIC_IABR *getIABR(const size_t &);
    std::array< tNVIC_IABR *, 8 > getIABRArray(void);
    tNVIC_IPR *getIPR(const size_t &);
    std::array< tNVIC_IPR *, 60 > getIPRArray(void);
    tNVIC_STIR *getSTIR(void);
    void init(SCB *);
    void setVectorTable(const uint32_t &, const uint32_t &);
    void systemLPConfig(const uint8_t &, const tFunctionalState &);
    void systemReset(void);
    bool setPriorityGrouping(const uint32_t &);
    bool getPriorityGrouping(uint32_t *);
    bool enableIRQ(const tIRQn &);
    bool disableIRQ(const tIRQn &);
    bool getPendingIRQ(const tIRQn &, tFlagStatus *);
    bool setPendingIRQ(const tIRQn &);
    bool clearPendingIRQ(const tIRQn &);
    bool getActive(const tIRQn &, tFlagStatus *);
    bool setPriority(const tIRQn &, const uint8_t &);
    bool getPriority(const tIRQn &, uint8_t *);
    uint32_t encodePriority (const uint32_t &, const uint32_t &, const uint32_t &);
    void decodePriority (const uint32_t &, const uint32_t &, uint32_t *, uint32_t *);

  private:
    std::array< tNVIC_ISER *, 8 > m_sISER;
    std::array< tNVIC_ICER *, 8 > m_sICER;
    std::array< tNVIC_ISPR *, 8 > m_sISPR;
    std::array< tNVIC_ICPR *, 8 > m_sICPR;
    std::array< tNVIC_IABR *, 8 > m_sIABR;
    std::array< tNVIC_IPR *, 60 > m_sIPR;
    tNVIC_STIR *m_pSTIR;
  };

  //
  // SCB Core Peripheral.
  //

  // SCB Registers Offsets.
  enum tagSCBOffsets {
    SCB_ACTLR = -0xcf8,
    SCB_CPUID = 0x000,
    SCB_ICSR  = 0x004,
    SCB_VTOR  = 0x008,
    SCB_AIRCR = 0x00c,
    SCB_SCR   = 0x010,
    SCB_CCR   = 0x014,
    SCB_SHPR1 = 0x018,
    SCB_SHPR2 = 0x01c,
    SCB_SHPR3 = 0x020,
    SCB_SHCSR = 0x024,
    SCB_CFSR  = 0x028,
    SCB_MMSR  = 0x028,
    SCB_BFSR  = 0x029,
    SCB_UFSR  = 0x02a,
    SCB_HFSR  = 0x02c,
    SCB_MMFAR = 0x034,
    SCB_BFAR  = 0x038,
    SCB_AFSR  = 0x03c
  };

  // SCB ACTLR register.
  union tagACTLR {
    __IO uint32_t ACTLR;
    __IO struct {
      uint32_t : 2;
      uint32_t DISFOLD : 1;
      uint32_t : 7;
      uint32_t FPEXCODIS : 1;
      uint32_t DISRAMODE : 1;
      uint32_t DISITMATBFLUSH : 1;
      uint32_t : 19;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagSCB_ACTLR tSCB_ACTLR;

  // CPUID register
  union tagSCB_CPUID {
    __IO uint32_t CPUID;
    __IO struct {
      uint32_t Revision : 4;
      uint32_t PartNo : 12;
      uint32_t Constant : 4;
      uint32_t Variant : 4;
      uint32_t Implementer : 8;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagSCB_CPUID tSCB_CPUID;

  // ICSR register
  union tagSCB_ICSR {
    __IO uint32_t ICSR;
    __IO struct {
      uint32_t VECTACTIVE : 9;
      uint32_t : 2;
      uint32_t RETTOBASE : 1;
      uint32_t VECTPENDING : 9;
      uint32_t : 1;
      uint32_t ISPRPENDING : 1;
      uint32_t : 2;
      uint32_t PENDSTCLR : 1;
      uint32_t PENDSTSET : 1;
      uint32_t PENDSVCLR : 1;
      uint32_t PENDSVSET : 1;
      uint32_t : 2;
      uint32_t NMIPENDSET : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagSCB_ICSR tSCB_ICSR;

  // VTOR register
  union tagSCB_VTOR {
    __IO uint32_t VTOR;
    __IO struct {
      uint32_t : 9;
      uint32_t TBLOFF : 23;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagSCB_VTOR tSCB_VTOR;

  // AIRCR register
  union tagSCB_AIRCR {
    __IO uint32_t AIRCR;
    __IO struct {
      uint32_t VECTRESET : 1;
      uint32_t VECTCLRACTIVE : 1;
      uint32_t SYSRESETREQ : 1;
      uint32_t : 5;
      uint32_t PRIGROUP : 3;
      uint32_t : 4;
      uint32_t ENDIANESS : 1;
      union {
        __IO uint32_t VECTKEYSTAT : 16;
        __IO uint32_t VECTKEY : 16;
      } __attribute__ ((packed));
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagSCB_AIRCR tSCB_AIRCR;

  // SCR register
  union tagSCB_SCR {
    __IO uint32_t SCR;
    __IO struct {
      uint32_t : 1;
      uint32_t SLEEPONEXIT : 1;
      uint32_t SLEEPDEEP : 1;
      uint32_t : 1;
      uint32_t SEVONPEND : 1;
      uint32_t : 27;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagSCB_SCR tSCB_SCR;

  // CCR register
  union tagSCB_CCR {
    __IO uint32_t CCR;
    __IO struct {
      uint32_t NONBASETHRDENA : 1;
      uint32_t USERSETMPEND : 1;
      uint32_t : 1;
      uint32_t UNALIGN_TRP : 1;
      uint32_t DIV_0_TRP : 1;
      uint32_t : 3;
      uint32_t BFHFNMIGN : 1;
      uint32_t STKALIGN : 1;
      uint32_t : 6;
      uint32_t DC : 1;
      uint32_t IC : 1;
      uint32_t BP : 1;
      uint32_t : 13;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagSCB_CCR tSCB_CCR;

  // SHPR1 Registers
  union tagSCB_SHPR1 {
    __IO uint32_t SHPR1;
    __IO struct {
      uint8_t MEMMANAGE_PRI;
      uint8_t BUSFAULT_PRI;
      uint8_t USAGEFAULT_PRI;
      uint8_t RESERVED;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagSCB_SHPR1 tSCB_SHPR1;

  // SHPR2 Registers
  union tagSCB_SHPR2 {
    __IO uint32_t SHPR2;
    __IO uint8_t SHPR2_BYTES[ 4 ];
    __IO struct {
      uint32_t : 16;
      uint32_t DEBUG_PRI : 8;
      uint32_t SVCALL_PRI : 8;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagSCB_SHPR2 tSCB_SHPR2;

  // SHPR3 Registers
  union tagSCB_SHPR3 {
    __IO uint32_t SHPR3;
    __IO uint8_t SHPR3_BYTES[ 4 ];
    __IO struct {
      uint32_t : 16;
      uint32_t PENDSV_PRI : 8;
      uint32_t SYSTICK_PRI : 8;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagSCB_SHPR3 tSCB_SHPR3;

  // SHCSR register
  union tagSCB_SHCSR {
    __IO uint32_t SHCSR;
    __IO struct {
      uint32_t MEMFAULTACT : 1;
      uint32_t BUSFAULTACT : 1;
      uint32_t : 1;
      uint32_t USGFAULTACT : 1;
      uint32_t : 3;
      uint32_t SVCALLACT : 1;
      uint32_t MONITORACT : 1;
      uint32_t : 1;
      uint32_t PENDSVACT : 1;
      uint32_t SYSTICKACT : 1;
      uint32_t USGFAULTPENDED : 1;
      uint32_t MEMFAULTPENDED : 1;
      uint32_t BUSFAULTPENDED : 1;
      uint32_t SVCALLPENDED : 1;
      uint32_t MEMFAULTENA : 1;
      uint32_t BUSFAULTENA : 1;
      uint32_t USGFAULTENA : 1;
      uint32_t : 13;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagSCB_SHCSR tSCB_SHCSR;

  // MMFSR register.
  union tagSCB_MMFSR {
    __IO uint8_t MMFSR;
    __IO struct {
      uint8_t IACCVIOL : 1;
      uint8_t DACCVIOL : 1;
      uint8_t : 1;
      uint8_t MUNSTKERR : 1;
      uint8_t MSTKERR : 1;
      uint8_t MLSPERR : 1;
      uint8_t : 1;
      uint8_t MMARVALID : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagSCB_MMFSR tSCB_MMFSR;

  // BFSR register
  union tagSCB_BFSR {
    __IO uint8_t BFSR;
    __IO struct {
      uint8_t IBUSERR : 1;
      uint8_t PRECISERR : 1;
      uint8_t IMPRECISERR : 1;
      uint8_t UNSTKERR : 1;
      uint8_t STKERR : 1;
      uint8_t LSPERR : 1;
      uint8_t : 1;
      uint8_t BFARVALID : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef union tagSCB_BFSR tSCB_BFSR;

  // UFSR register
  union tagSCB_UFSR {
    __IO uint16_t UFSR;
    __IO struct {
      uint16_t UNDEFINSTR : 1;
      uint16_t INVSTATE : 1;
      uint16_t INVPC : 1;
      uint16_t NOCP : 1;
      uint16_t : 4;
      uint16_t UNALIGNED : 1;
      uint16_t DIVBYZERO : 1;
      uint16_t : 6;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagSCB_UFSR tSCB_UFSR;

  // CFSR register
  union tagSCB_CFSR {
    __IO uint32_t CFSR;
    __IO struct {
      // MMFSR register
      tSCB_MMFSR MMFSR;

      // BFSR register
      tSCB_BFSR BFSR;

      // UFSR register
      tSCB_UFSR UFSR;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagSCB_CFSR tSCB_CFSR;

  // HFSR register.
  union tagSCB_HFSR {
    __IO uint32_t HFSR;
    __IO struct {
      uint32_t : 1;
      uint32_t VECTTBL : 1;
      uint32_t : 28;
      uint32_t FORCED : 1;
      uint32_t DEBUGEVT : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagSCB_HFSR tSCB_HFSR;

  // MMFAR register.
  union tagSCB_MMFAR {
    __IO uint32_t MMFAR;
    __IO uint32_t ADDRESS;
  } __attribute__ ((packed));

  typedef __IO union tagSCB_MMFAR tSCB_MMFAR;

  // BFAR resiter.
  union tagSCB_BFAR {
    __IO uint32_t BFAR;
    __IO uint32_t ADDRESS;
  } __attribute__ ((packed));

  typedef __IO union tagSCB_BFAR tSCB_BFAR;

  // AFSR register (not implemented).
  union tagSCB_AFSR {
    __IO uint32_t AFSR;
    __IO uint32_t ADDRESS;
  } __attribute__ ((packed));

  typedef __IO union tagSCB_AFSR tSCB_AFSR;

  // class SCB device.
  class SCB : public DEVICE::device {
  public:
    SCB(const uint32_t &base = 0);
    SCB(const SCB &);
    ~SCB();

  public:
    SCB &operator=(const SCB &);

  public:
    tSCB_ACTLR *getACTLR(void);
    tSCB_CPUID *getCPUID(void);
    tSCB_ICSR *getICSR(void);
    tSCB_VTOR *getVTOR(void);
    tSCB_AIRCR *getAIRCR(void);
    tSCB_SCR *getSCR(void);
    tSCB_CCR *getCCR(void);
    tSCB_SHPR1 *getSHPR1(void);
    tSCB_SHPR2 *getSHPR2(void);
    tSCB_SHPR3 *getSHPR3(void);
    tSCB_SHCSR *getSHCSR(void);
    tSCB_CFSR *getCFSR(void);
    bool getMMFSR(tSCB_MMFSR &);
    bool getBFSR(tSCB_BFSR &);
    bool getUFSR(tSCB_UFSR &);
    tSCB_HFSR *getHFSR(void);
    tSCB_MMFAR *getMMFAR(void);
    tSCB_BFAR *getBFAR(void);
    tSCB_AFSR *getAFSR(void);
    void enableSystemException(const int &);
    void disableSystemException(const int &);

  private:
    tSCB_ACTLR *m_pACTLR;
    tSCB_CPUID *m_pCPUID;
    tSCB_ICSR *m_pICSR;
    tSCB_VTOR *m_pVTOR;
    tSCB_AIRCR *m_pAIRCR;
    tSCB_SCR *m_pSCR;
    tSCB_CCR *m_pCCR;
    tSCB_SHPR1 *m_pSHPR1;
    tSCB_SHPR2 *m_pSHPR2;
    tSCB_SHPR3 *m_pSHPR3;
    tSCB_SHCSR *m_pSHCSR;
    tSCB_CFSR *m_pCFSR;
    tSCB_HFSR *m_pHFSR;
    tSCB_MMFAR *m_pMMFAR;
    tSCB_BFAR *m_pBFAR;
    tSCB_AFSR *m_pAFSR;
  };

  //
  // System timer core peripheral.
  //

  // SysTick clock source.
  enum tagSYSTICKClockSources {
    SYSTICK_SOURCE_EXTERNAL = 0x00,
    SYSTICK_SOURCE_CPU
  };

#define IS_SYSTICK_CLK_SOURCE(SOURCE) (((SOURCE) == SYSTICK_SOURCE_EXTERNAL) || \
                                       ((SOURCE) == SYSTICK_SOURCE_CPU))

  typedef enum tagSYSTICKClockSources tSYSTICKClockSources;

  // SysTick Registers Offsets.
  enum tagSYSTICKOffsets {
    SYST_CSR = 0x00,
    SYST_RVR = 0x04,
    SYST_CVR = 0x08,
    SYST_CALIB = 0x0c
  };

  // CSR register.
  union tagSYST_CSR {
    __IO uint32_t CSR;
    __IO struct {
      uint32_t ENABLE : 1;
      uint32_t TICKINT : 1;
      uint32_t CLKSOURCE : 1;
      uint32_t : 13;
      uint32_t COUNTFLAG : 1;
      uint32_t : 15;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagSYST_CSR tSYST_CSR;

  // RVR register.
  union tagSYST_RVR {
    __IO uint32_t RVR;
    __IO struct {
      uint32_t RELOAD : 24;
      uint32_t : 8;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagSYST_RVR tSYST_RVR;

  // CVR register.
  union tagSYST_CVR {
    __IO uint32_t CVR;
    __IO struct {
      uint32_t CURRENT : 24;
      uint32_t : 8;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagSYST_CVR tSYST_CVR;

  // CALIB register.
  union tagSTK_CALIB {
    __IO uint32_t CALIB;
    __IO struct {
      uint32_t TENMS : 24;
      uint32_t : 6;
      uint32_t SKEW : 1;
      uint32_t NOREF : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagSYST_CALIB tSYST_CALIB;

  // SYSTICK class definition.
  class SYSTICK : public DEVICE::device {
  public:
    SYSTICK(const uint32_t &nBase = 0);
    SYSTICK(const SYSTICK &);
    ~SYSTICK();

  public:
    SYSTICK &operator=(const SYSTICK &);

  public:
    tSYST_CSR *getCSR(void);
    tSYST_RVR *getRVR(void);
    tSYST_CVR *getCVR(void);
    tSYST_CALIB *getCALIB(void);
    bool enable(void);
    bool disable(void);
    bool reload(const uint32_t &);
    bool enableInterrupt(void);
    uint32_t getClockSourceConfig(void);
    bool setClockSourceConfig(const tSYSTICKClockSources &);

  private:
    tSYST_CSR *m_pCSR;
    tSYST_RVR *m_pRVR;
    tSYST_CVR *m_pCVR;
    tSYST_CALIB *m_pCALIB;
  };

  //
  // CPU core peripheral.
  //

  // Cache sizes.
  enum tagDataCacheSizes {
    DATA_CACHE_4K  = ((uint32_t) 0xf003e019),
    DATA_CACHE_8K  = ((uint32_t) 0xf007e019),
    DATA_CACHE_16K = ((uint32_t) 0xf00fe019),
    DATA_CACHE_32K = ((uint32_t) 0xf01fe019),
    DATA_CACHE_64K = ((uint32_t) 0xf03de019)
  };

  enum tagInstructionCacheSizes  {
    INSTRUCTION_CACHE_4K  = ((uint32_t) 0xf007e009),
    INSTRUCTION_CACHE_8K  = ((uint32_t) 0xf00fe009),
    INSTRUCTION_CACHE_16K = ((uint32_t) 0xf01fe009),
    INSTRUCTION_CACHE_32K = ((uint32_t) 0xf03fe009),
    INSTRUCTION_CACHE_64K = ((uint32_t) 0xf07fe009)
  };

  // Processor features registers
  enum tagCPUFeaturesOffsets {
    CPU_CLIDR  = 0x08,
    CPU_CTR    = 0x0c,
    CPU_CCSIDR = 0x10,
    CPU_CSSELR = 0x14
  };

  // CLIDR register.
  union tagCPU_CLIDR {
    __IO uint32_t CLIDR;
    __IO struct {
      uint32_t CL1 : 3;
      uint32_t CL2 : 3;
      uint32_t CL3 : 3;
      uint32_t CL4 : 3;
      uint32_t CL5 : 3;
      uint32_t CL6 : 3;
      uint32_t CL7 : 3;
      uint32_t LOUIS : 3;
      uint32_t LOC : 3;
      uint32_t LOU : 3;
      uint32_t : 2;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagCPU_CLIDR tCPU_CLIDR;

  // CTR register.
  union tagCPU_CTR {
    __IO uint32_t CTR;
    __IO struct {
      uint32_t IMINLINE : 4;
      uint32_t : 12;
      uint32_t DMINLINE : 4;
      uint32_t ERG : 4;
      uint32_t CWG : 4;
      uint32_t : 1;
      uint32_t FORMAT : 3;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagCPU_CTR tCPU_CTR;

  // CCSIDR register.
  union tagCPU_CCSIDR {
    __IO uint32_t CCSDIR;
    __IO struct {
      uint32_t LINESIZE : 3;
      uint32_t ASSOCIATIVITY : 10;
      uint32_t NUMSETS : 15;
      uint32_t WA : 1;
      uint32_t RA : 1;
      uint32_t WB : 1;
      uint32_t WT : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagCPU_CCSIDR tCPU_CCSIDR;

  // CSSELR register.
  union tagCPU_CSSELR {
    __IO uint32_t CSSELR;
    __IO struct {
      uint32_t IND : 1;
      uint32_t LEVEL : 3;
      uint32_t : 28;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagCPU_CSSELR tCPU_CSSELR;

  // CPU device class.
  class CPU : public DEVICE::device {
  public:
    CPU(const uint32_t &nBase = 0);
    CPU(const CPU &);
    ~CPU();

  public:
    CPU &operator=(const CPU &);

  public:
    tCPU_CLIDR *getCLIDR(void);
    tCPU_CTR *getCTR(void);
    tCPU_CCSIDR *getCCSIDR(void);
    tCPU_CSSELR *getCSSELR(void);

  private:
    tCPU_CLIDR *m_pCLIDR;
    tCPU_CTR *m_pCTR;
    tCPU_CCSIDR *m_pCCSIDR;
    tCPU_CSSELR *m_pCSSELR;
  };

  //
  // MPU core peripheral.
  //

  // Constants.
  enum tagRegionModes {
    MPU_UNIFIED_REGIONS = 0x00,
    MPU_SEPARATED_REGIONS
  };

  typedef enum tagRegionModes tRegionModes;

  // MPU Registers Offsets.
  enum tagMPUOffsets {
    MPU_TYPE    = 0x00,
    MPU_CTRL    = 0x04,
    MPU_RNR     = 0x08,
    MPU_RBAR    = 0x0c,
    MPU_RASR    = 0x10,
    MPU_RBAR_A1 = 0x14,
    MPU_RASR_A1 = 0x18,
    MPU_RBAR_A2 = 0x1c,
    MPU_RASR_A2 = 0x20,
    MPU_RBAR_A3 = 0x24,
    MPU_RASR_A3 = 0x28
  };

  // MPU_TYPE register.
  union tagMPU_TYPE {
    __IO uint32_t TYPE;
    __IO struct {
      uint32_t SEPARATE : 1;
      uint32_t : 7;
      uint32_t DREGION : 8;
      uint32_t IREGION : 8;
      uint32_t : 8;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagMPU_TYPE tMPU_TYPE;

  // MPU_CTRL register.
  union tagMPU_CTRL {
    __IO uint32_t CTRL;
    __IO struct {
      uint32_t ENABLE : 1;
      uint32_t HFNMIENA : 1;
      uint32_t PRIVDEFENA : 1;
      uint32_t : 29;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagMPU_CTRL tMPU_CTRL;

  // MPU_RNR register.
  union tagMPU_RNR {
    __IO uint32_t RNR;
    __IO struct {
      uint32_t REGION : 8;
      uint32_t : 24;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagMPU_RNR tMPU_RNR;

  // MPU_RBAR register.
  union tagMPU_RBAR {
    __IO uint32_t RBAR;
    __IO struct {
      uint32_t REGION : 4;
      uint32_t VALID : 1;
      uint32_t ADDR : 27;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO tagMPU_RBAR tMPU_RBAR;

  // MPU_RASR register.
  union tagMPU_RASR {
    __IO uint32_t RASR;
    __IO struct {
      uint32_t ENABLE : 1;
      uint32_t SIZE : 5;
      uint32_t : 2;
      uint32_t SRD : 8;
      uint32_t B : 1;
      uint32_t C : 1;
      uint32_t S : 1;
      uint32_t TEX : 3;
      uint32_t : 2;
      uint32_t AP : 3;
      uint32_t : 1;
      uint32_t XN : 1;
      uint32_t : 3;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagMPU_RASR tMPU_RASR;

  // MPU class definition.
  class MPU : public DEVICE::device {
  public:
    MPU(const uint32_t &nBase = 0);
    MPU(const MPU &);
    ~MPU();

  public:
    MPU &operator=(const MPU &);

  public:
    tMPU_TYPE *getTYPE(void);
    tMPU_CTRL *getCTRL(void);
    tMPU_RNR *getRNR(void);
    tMPU_RBAR *getRBAR(const size_t &);
    std::array< tMPU_RBAR *, 4 > getRBARArray(void);
    tMPU_RASR *getRASR(const size_t &);
    std::array< tMPU_RASR *, 4 > getRASRArray(void);
    bool enable(void);
    bool disable(void);
    bool getDataRegions(uint8_t &);
    bool getInstructionRegions(uint8_t &);
    bool getRegionsMode(tRegionModes &);

  private:
    tMPU_TYPE *m_pTYPE;
    tMPU_CTRL *m_pCTRL;
    tMPU_RNR *m_pRNR;
    std::array< tMPU_RBAR *, 4> m_sRBAR;
    std::array< tMPU_RASR *, 4> m_sRASR;
  };

  //
  // FPU core peripheral.
  //

  // FPU Registers Offsets.
  enum tagFPUOffsets {
    FPU_CPACR  = -0x01a8,
    FPU_FPCCR  = 0x0004,
    FPU_FPCAR  = 0x0008,
    FPU_FPDSCR = 0x000c
  };

  // FPU_CPACR register.
  union tagFPU_CPACR {
    __IO uint32_t CPACR;
    __IO struct {
      uint32_t : 20;
      uint32_t CP10 : 2;
      uint32_t CP11 : 2;
      uint32_t : 8;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagFPU_CPACR tFPU_CPACR;

  // FPU_FPCCR register.
  union tagFPU_FPCCR {
    __IO uint32_t FPCCR;
    __IO struct {
      uint32_t LSPACT : 1;
      uint32_t USER : 1;
      uint32_t : 1;
      uint32_t THREAD : 1;
      uint32_t HFRDY : 1;
      uint32_t MMRDY : 1;
      uint32_t BFRDY : 1;
      uint32_t : 1;
      uint32_t MONRDY : 1;
      uint32_t : 21;
      uint32_t LSPEN : 1;
      uint32_t ASPEN : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagFPU_FPCCR tFPU_FPCCR;

  // FPU_FPCAR register.
  union tagFPU_FPCAR {
    __IO uint32_t FPCAR;
    __IO struct {
      uint32_t : 3;
      uint32_t ADDRESS : 29;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagFPU_FPCAR tFPU_FPCAR;

  // FPU_FPSCR register.
  union tagFPU_FPSCR {
    __IO uint32_t FPSCR;
    __IO struct {
      uint32_t IOC : 1;
      uint32_t DZC : 1;
      uint32_t OFC : 1;
      uint32_t UFC : 1;
      uint32_t IXC : 1;
      uint32_t : 2;
      uint32_t IDC : 1;
      uint32_t : 14;
      uint32_t RMODE : 2;
      uint32_t FZ : 1;
      uint32_t DN : 1;
      uint32_t AHP : 1;
      uint32_t : 1;
      uint32_t V : 1;
      uint32_t C : 1;
      uint32_t Z : 1;
      uint32_t N : 1;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagFPU_FPSCR tFPU_FPSCR;

  // FPU_FPDSCR register.
  union tagFPU_FPDSCR {
    __IO uint32_t FPDSCR;
    __IO struct {
      uint32_t : 22;
      uint32_t RMODE : 2;
      uint32_t FZ : 1;
      uint32_t DN : 1;
      uint32_t AHP : 1;
      uint32_t : 5;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagFPU_FPDSCR tFPU_FPDSCR;

  class FPU : public DEVICE::device {
  public:
    FPU(const uint32_t &nBase = 0);
    FPU(const FPU &);
    ~FPU();

    FPU &operator=(const FPU &);

  public:
    tFPU_CPACR *getCPACR(void);
    tFPU_FPCCR *getFPCCR(void);
    tFPU_FPCAR *getFPCAR(void);
    tFPU_FPSCR *getFPSCR(void);
    tFPU_FPDSCR *getFPDSCR(void);
    void enable(void);
    void disable(void);
    uint32_t getCoprocessorsMode(const uint32_t &);
    void setCoprocessorsMode(const uint32_t &, const uint32_t &);

  private:
    tFPU_CPACR *m_pCPACR;
    tFPU_FPCCR *m_pFPCCR;
    tFPU_FPCAR *m_pFPCAR;
    tFPU_FPSCR m_sFPSCR;
    tFPU_FPDSCR *m_pFPDSCR;
  };

  //
  // Cache maintenance device
  //

  // Cache maintenance registers
  enum tagCPUCacheOffsets {
    CACHE_ICIALLU  = 0x00,
    CACHE_ICIMVAU  = 0x08,
    CACHE_DCIMVAC  = 0x0c,
    CACHE_DCISW    = 0x10,
    CACHE_DCCMVAU  = 0x14,
    CACHE_DCCMVAC  = 0x18,
    CACHE_DCCSW    = 0x1c,
    CACHE_DCCIMVAC = 0x20,
    CACHE_DCCISW   = 0x24,
    CACHE_BPIALL   = 0x28
  };

  // ICIALLU register.
  union tagCACHE_ICIALLU {
    __IO uint32_t ICIALLU;
    __IO struct {
      ;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagCACHE_ICIALLU tCACHE_ICIALLU;

  // ICIMVAU register.
  union tagCACHE_ICIMVAU {
    __IO uint32_t ICIMVAU;
    __IO struct {
      ;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagCACHE_ICIMVAU tCACHE_ICIMVAU;

  // DCIMVAC register.
  union tagCACHE_DCIMVAC {
    __IO uint32_t DCIMVAC;
    __IO struct {
      ;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagCACHE_DCIMVAC tCACHE_DCIMVAC;

  // DCISW register.
  union tagCACHE_DCISW {
    __IO uint32_t DCISW;
    __IO struct {
      uint32_t : 5;
      uint32_t SET : 9;
      uint32_t : 16;
      uint32_t WAY : 2;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagCACHE_DCISW tCACHE_DCISW;

    // DCCMVAU register.
  union tagCACHE_DCCMVAU {
    __IO uint32_t DCCMVAU;
    __IO struct {
      ;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagCACHE_DCCMVAU tCACHE_DCCMVAU;

  // DCCMVAC register.
  union tagCACHE_DCCMVAC {
    __IO uint32_t DCCMVAC;
    __IO uint32_t MVA : 32;
  } __attribute__ ((packed));

  typedef __IO union tagCACHE_DCCMVAC tCACHE_DCCMVAC;

  // DCCIMVAC register.
  union tagCACHE_DCCIMVAC {
    __IO uint32_t DCCIMVAC;
    __IO uint32_t MVA : 32;
  } __attribute__ ((packed));

  typedef __IO union tagCACHE_DCCIMVAC tCACHE_DCCIMVAC;

  // DCCSW register.
  union tagCACHE_DCCSW {
    __IO uint32_t DCCSW;
    __IO struct {
      uint32_t : 1;
      uint32_t : 4;
      uint32_t Set : 9;
      uint32_t : 16;
      uint32_t Way : 2;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagCACHE_DCCSW tCACHE_DCCSW;

  // DCCISW register.
  union tagCACHE_DCCISW {
    __IO uint32_t DCCISW;
    __IO struct {
      uint32_t : 5;
      uint32_t SET : 9;
      uint32_t : 16;
      uint32_t WAY : 2;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagCACHE_DCCISW tCACHE_DCCISW;

  // BPIALL register.
  union tagCACHE_BPIALL {
    __IO uint32_t BPIALL;
    __IO struct {
      ;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagCACHE_BPIALL tCACHE_BPIALL;

  // CACHE class device.
  class CACHE : public DEVICE::device {
  public:
    CACHE(const uint32_t &);
    CACHE(const CACHE &);
    ~CACHE();

  public:
    CACHE &operator=(const CACHE &);

  public:
    tCACHE_ICIALLU *getICIALLU(void);
    tCACHE_ICIMVAU *getICIMVAU(void);
    tCACHE_DCIMVAC *getDCIMVAC(void);
    tCACHE_DCISW *getDCISW(void);
    tCACHE_DCCMVAU *getDCCMVAU(void);
    tCACHE_DCCMVAC *getDCCMVAC(void);
    tCACHE_DCCSW *getDCCSW(void);
    tCACHE_DCCIMVAC *getDCCIMVAC(void);
    tCACHE_DCCISW *getDCCISW(void);
    tCACHE_BPIALL *getBPIALL(void);
    void enable(void);
    void disable(void);

  private:
    tCACHE_ICIALLU *m_pICIALLU;
    tCACHE_ICIMVAU *m_pICIMVAU;
    tCACHE_DCIMVAC *m_pDCIMVAC;
    tCACHE_DCISW *m_pDCISW;
    tCACHE_DCCMVAU *m_pDCCMVAU;
    tCACHE_DCCMVAC *m_pDCCMVAC;
    tCACHE_DCCSW *m_pDCCSW;
    tCACHE_DCCIMVAC *m_pDCCIMVAC;
    tCACHE_DCCISW *m_pDCCISW;
    tCACHE_BPIALL *m_pBPIALL;
  };

  //
  // ACCESS device.
  //

  // TCM sizes.
  enum tagTCMSizes {
    NO_TCM = 0b0000,
    TCM_4KB = 0b0011,
    TCM_8KB = 0b0100,
    TCM_16KB = 0b0101,
    TCM_32KB = 0b0110,
    TCM_64KB = 0b0111,
    TCM_128KB = 0b1000,
    TCM_256Kb = 0b1001,
    TCM_512KB = 0b1010,
    TCM_1MB = 0b1011,
    TCM_2MB = 0b1100,
    TCM_4MB = 0b1101,
    TCM_8MB = 0b1110,
    TCM_16MB = 0b1111
  };

  // Registers offsets.
  enum tagAccessControlOffsets {
    ACCESS_ITCMCR = 0x00,
    ACCESS_DTCMCR = 0x04,
    ACCESS_AHBPCR = 0x08,
    ACCESS_CACR = 0x0c,
    ACCESS_AHBSCR = 0x10,
    ACCESS_ABFSR = 0x18
  };

  // ITCMCR register.
  union tagACCESS_ITCMCR {
    __IO uint32_t  ITCMCR;
    __IO struct {
      uint32_t EN : 1;
      uint32_t RMW : 1;
      uint32_t RETEN : 1;
      uint32_t SZ : 4;
      uint32_t : 25;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagACCESS_ITCMCR tACCESS_ITCMCR;

  // DTCMCR register.
  union tagACCESS_DTCMCR {
    __IO uint32_t  DTCMCR;
    __IO struct {
      uint32_t EN : 1;
      uint32_t RMW : 1;
      uint32_t RETEN : 1;
      uint32_t SZ : 4;
      uint32_t : 25;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagACCESS_DTCMCR tACCESS_DTCMCR;

  // AHBPCR register.
  union tagACCESS_AHBPCR {
    __IO uint32_t AHBPCR;
    __IO struct {
      uint32_t EN : 1;
      uint32_t SZ : 3;
      uint32_t : 28;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagACCESS_AHBPCR tACCESS_AHBPCR;

  // CACR register.
  union tagACCESS_CACR {
    __IO uint32_t CACR;
    __IO struct {
      uint32_t SIWT : 1;
      uint32_t ECCEN : 1;
      uint32_t FORCEWT : 1;
      uint32_t : 29;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagACCESS_CACR tACCESS_CACR;

  // AHBSCR register.
  union tagACCESS_AHBSCR {
    __IO uint32_t AHBSCR;
    __IO struct {
      uint32_t CTL : 2;
      uint32_t TPRI : 9;
      uint32_t INITCOUNT : 5;
      uint32_t : 16;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagACCESS_AHBSCR tACCESS_AHBSCR;

    // ABFSR register.
  union tagACCESS_ABFSR {
    __IO uint32_t ABFSR;
    __IO struct {
      uint32_t ITCM : 1;
      uint32_t DTCM : 1;
      uint32_t AHBP : 1;
      uint32_t AXIM : 1;
      uint32_t EPPB : 1;
      uint32_t : 3;
      uint32_t AXIMTYPE : 2;
      uint32_t : 22;
    } __attribute__ ((packed));
  } __attribute__ ((packed));

  typedef __IO union tagACCESS_ABFSR tACCESS_ABFSR;

  class ACCESS : public DEVICE::device
  {
  public:
    ACCESS(const uint32_t &nBase = 0);
    ACCESS(const ACCESS &);
    ~ACCESS();

  public:
    ACCESS &operator=(const ACCESS &);

  public:
    tACCESS_ITCMCR *getITCMCR(void);
    tACCESS_DTCMCR *getDTCMR(void);
    tACCESS_AHBPCR *getAHBPCR(void);
    tACCESS_CACR *getCACR(void);
    tACCESS_AHBSCR *getAHBSCR(void);
    tACCESS_ABFSR *getABFSR(void);

  private:
    tACCESS_ITCMCR *m_pITCMCR;
    tACCESS_DTCMCR *m_pDTCMCR;
    tACCESS_AHBPCR *m_pAHBPCR;
    tACCESS_CACR *m_pCACR;
    tACCESS_AHBSCR *m_pAHBSCR;
    tACCESS_ABFSR *m_pABFSR;
  };

}

#ifdef __cplusplus
}
#endif

#endif // __CORE_CM7_HPP

// end of core_cm7.hpp file.
