//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// kernel.hpp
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

#ifndef __KERNEL_HPP
#define __KERNEL_HPP

#include "core_cm7.hpp"
#include "task.hpp"
#include "queue.hpp"
#include "error.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  namespace KERNEL {

    // Globals.
    extern uint32_t _estack;
    extern uint32_t _sstack;
    extern LOG::log< LOG_QUEUE_DEPTH > sSystemLogs;

    // Types.
    struct tagKernel {
      tTasksList *m_pCurrentTask;
      tTasksList *m_pTasksList;
      tSoftwareStackFrame *m_pCurrentTCB;
      bool m_bSchedulerRunning;
    };

    typedef struct tagKernel tKernel;

    void init(tKernel *pKernel = nullptr, tTasksList *pTasks = nullptr);
    tTasksList *getCurrentTask(tKernel *pKernel = nullptr);
    void setCurrentTask(tKernel *pKernel = nullptr, tTasksList *pTask = nullptr);
    tTasksList *getTasksList(tKernel *pKernel = nullptr);
    void setTasksList(tKernel *pKernel = nullptr, tTasksList *pTasksList = nullptr);
    tSoftwareStackFrame *getCurrentTCB(tKernel *pKernel = nullptr);
    void setCurrentTCB(tKernel *pKernel = nullptr, tSoftwareStackFrame *pCurrentTCP = nullptr);
    bool isSchedulerRunning(tKernel *pKernel = nullptr);
    void startScheduler(tKernel *pKernel = nullptr);
    void stopScheduler(tKernel *pKernel = nullptr);
    void setTCB(tTask *pTask = nullptr);
    void nextTask(tKernel *pKernel = nullptr);

#define DECLARE_STRUCT_OFFSET(Type, Member)     \
    [Member] "i" (offsetof(Type, Member))

#define SAVE_CONTEXT(k)                                                 \
    __ASM __VOLATILE ("cpsid i\n\t"					\
		      "ldr r12, =%0\n\t"				\
		      "ldr r12, [ r12, %1 ]\n\t"			\
		      "mrs r0, psp\n\t"					\
		      "stmia r12!, { r0, r4-r11 }\n"			\
		      :							\
		      : "i" (k),					\
		      DECLARE_STRUCT_OFFSET(KERNEL::tKernel, m_pCurrentTCB));
#define LOAD_CONTEXT(k)							\
    __ASM __VOLATILE ("ldr r12, =%0\n\t"				\
		      "ldr r12, [ r12, %1 ]\n\t"			\
		      "ldmia r12!, { r0, r4-r11 }\n\t"			\
		      "msr psp, r0\n\t"					\
		      "mov lr, #0xffffffed\n\t"				\
		      "cpsie i\n\t"					\
		      "bx lr\n"						\
		      :							\
		      : "i" (k),					\
		      DECLARE_STRUCT_OFFSET(KERNEL::tKernel, m_pCurrentTCB));

  }

#ifdef __cplusplus
}
#endif

#endif // __KERNEL_HPP

// end of kernel.hpp file.
