//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_it.cpp
//
// Copyright 2022-2026 Angelo Rossi <angelo.rossi.homelab@gmail.com>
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

#include "stm32h7xx_it.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  // These locations are provided by the linker file
  extern uint32_t _etext;
  extern uint32_t _sdata;
  extern uint32_t _edata;
  extern uint32_t _bss_start;
  extern uint32_t _bss_end;
  extern uint32_t _sstack;
  extern uint32_t _estack;

  // External objects.
  extern CORE::SCB sSCB_Device;

  /*
  extern tSoftwareStackFrame *pCurrentTCB;
  extern tTasksList *pTasksList;
  extern tTasksList *pCurrentTask;
  extern bool bSchedulerRunning;
  */

  extern KERNEL::tKernel sKernel;
  extern uint32_t nTicks;
  extern uint32_t nMSecs;
  extern uint32_t nLocalTime;


  // External functions.
  //extern void exitRun0Mode(void);
  extern void __libc_init_array(void);
  extern void __libc_fini_array(void);
  extern void Default_Handler(void);
  extern int main(void);

  void Reset_Handler(void)
  {
    //exitRun0Mode();
    //
    unsigned long *src = &_etext;
    unsigned long *dest = &_sdata;
    unsigned long *limit = &_edata;

    // initialize .data
    while (dest < limit)
      *dest++ = *src++;
    dest = &_bss_start;
    limit = &_bss_end;

    // initialize .bss
    while (dest < limit)
      *dest++ = 0;
    __libc_init_array();
    main();
    __libc_fini_array();
    Default_Handler();
  }

  void UsageFault_Handler(void)
  {
    FOREVER {
      ;
    }
  }

  void BusFault_Handler(void)
  {
    FOREVER {
      ;
    }
  }

  void MemManage_Handler(void)
  {
    FOREVER {
      ;
    }
  }

  void HardFault_Handler(void)
  {
    FOREVER {
      ;
    }
  }

  void SVCall_Handler(void)
  {
    FOREVER {
      ;
    }
  }

  void PendSV_Handler(void)
  {
    SAVE_CONTEXT(&sKernel);
    nextTask(&sKernel);
    setCurrentTCB(&sKernel, &sKernel.m_pCurrentTask -> m_sTask.m_sSoftwareStackFrame);
    LOAD_CONTEXT(&sKernel);
  }

  void SysTick_Handler(void)
  {
    //
    if(nMSecs == 999) {
      ++nLocalTime;
      nMSecs = 0;
    } else
      ++nMSecs;
    ++nTicks;
    if(isSchedulerRunning(&sKernel)) {
      CORE::tSCB_ICSR sTempICSR;
      sTempICSR.ICSR = sSCB_Device.getICSR() -> ICSR;
      sTempICSR.PENDSVSET = 1;
      sSCB_Device.getICSR() -> ICSR = sTempICSR.ICSR;
    }
  }

#ifdef __cplusplus
}
#endif

// end of stm32h7xx_it.cpp file.
