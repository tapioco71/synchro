//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// kernel.cpp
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

#include "kernel.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  namespace KERNEL {

    // Globals.
    extern uint32_t _estack;
    extern uint32_t _sstack;
    extern uint32_t nTicks;
    extern uint32_t nLocalTime;
    extern LOG::log< LOG_QUEUE_DEPTH > sSystemLogs;

    //
    void init(tKernel *pKernel, tTasksList *pTasks)
    {
      if(pKernel) {
        pKernel -> m_pTasksList = pTasks;
        pKernel -> m_bSchedulerRunning = false;
      }
    }

    tTasksList *getCurrentTask(tKernel *pKernel)
    {
      tTasksList *pReturnValue = nullptr;
      //
      if(pKernel)
        pReturnValue = pKernel -> m_pCurrentTask;
      return pReturnValue;
    }

    void setCurrentTask(tKernel *pKernel, tTasksList *pTask)
    {
      if(pKernel)
        pKernel -> m_pCurrentTask = pTask;
    }

    tTasksList *getTasksList(tKernel *pKernel)
    {
      tTasksList *pReturnValue = nullptr;
      //
      if(pKernel)
        pReturnValue = pKernel -> m_pTasksList;
      return pReturnValue;
    }

    void setTasksList(tKernel *pKernel, tTasksList *pTasksList)
    {
      if(pKernel)
        pKernel -> m_pTasksList = pTasksList;
    }

    tSoftwareStackFrame *getCurrentTCB(tKernel *pKernel)
    {
      tSoftwareStackFrame *pReturnValue = nullptr;
      //
      if(pKernel)
        pReturnValue = pKernel -> m_pCurrentTCB;
      return pReturnValue;
    }

    void setCurrentTCB(tKernel *pKernel, tSoftwareStackFrame *pCurrentTCB)
    {
      if(pKernel) {
        pKernel -> m_pCurrentTCB = pCurrentTCB;
      }
    }

    bool isSchedulerRunning(tKernel *pKernel)
    {
      bool bReturnValue = false;
      //
      if(pKernel)
        bReturnValue = pKernel -> m_bSchedulerRunning;
      return bReturnValue;
    }

    void startScheduler(tKernel *pKernel)
    {
      tTasksList *pTemp;
      //
      if(pKernel) {
        pKernel -> m_bSchedulerRunning = false;
        if(pKernel -> m_pTasksList) {
          pTemp = pKernel -> m_pTasksList;
          while(pTemp) {
            setTCB(&pTemp -> m_sTask);
            pTemp = pTemp -> m_pNext;
          }
          pKernel -> m_pCurrentTask = pKernel -> m_pTasksList;
          pKernel -> m_pCurrentTCB = &pKernel -> m_pCurrentTask -> m_sTask.m_sSoftwareStackFrame;
          __set_PSP((uint32_t) &pKernel -> m_pCurrentTask -> m_sTask.m_pStack[ TASK_STACK_SIZE - sizeof(tHardwareStackFrame) ]);
          pKernel -> m_bSchedulerRunning = true;
        }
      }
    }

    void stopScheduler(tKernel *pKernel)
    {
      if(pKernel)
        pKernel -> m_bSchedulerRunning = false;
    }

    void setTCB(tTask *pTask)
    {
      tHardwareStackFrame *pHardwareStackFrame;
      //
      if(pTask) {
	pHardwareStackFrame = (tHardwareStackFrame *) &pTask -> m_pStack[ TASK_STACK_SIZE - sizeof(tHardwareStackFrame) ];
	pHardwareStackFrame -> R0 = 0;
	pHardwareStackFrame -> R1 = 0;
	pHardwareStackFrame -> R2 = 0;
	pHardwareStackFrame -> R3 = 0;
	pHardwareStackFrame -> R12 = 0;
	pHardwareStackFrame -> LR = (uint32_t) 0xfffffffd;
	pHardwareStackFrame -> PC = (uint32_t) pTask -> m_pFunction;
	pHardwareStackFrame -> xPSR = (uint32_t) 0x21000000;
	pTask -> m_sSoftwareStackFrame.R4 = 0;
	pTask -> m_sSoftwareStackFrame.R5 = 0;
	pTask -> m_sSoftwareStackFrame.R6 = 0;
	pTask -> m_sSoftwareStackFrame.R7 = 0;
	pTask -> m_sSoftwareStackFrame.R8 = 0;
	pTask -> m_sSoftwareStackFrame.R9 = 0;
	pTask -> m_sSoftwareStackFrame.R10 = 0;
	pTask -> m_sSoftwareStackFrame.R11 = 0;
	pTask -> m_sSoftwareStackFrame.PSP = (uint32_t) pHardwareStackFrame;
      }
    }

    void nextTask(tKernel *pKernel)
    {
      if(pKernel) {
        pKernel -> m_pCurrentTask = pKernel -> m_pCurrentTask -> m_pNext;
        if (pKernel -> m_pCurrentTask == nullptr)
          pKernel -> m_pCurrentTask = pKernel -> m_pTasksList;
      }
    }

  }

#ifdef __cplusplus
}
#endif

// end of file kernel.cpp
