//-*- mode: c++; indent-tabs-mode: nil; coding: utf-8; show-trailing-whitespace: t -*-
// task.hpp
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

#ifndef __TASK_HPP
#define __TASK_HPP

#include <cstdlib>
#include <cstdint>
#include <cinttypes>

#define TASKS_QUEUE_DEPTH 32
#define TASK_STACK_SIZE 0x00000200
#define TASK_NAME_LENGTH 64

using namespace std;

enum tagSignal {
  TASK_STOP = 0x00,
  TASK_RUN = 0x01,
  TASK_WAIT = 0x02
};

typedef enum tagSignal tSignal;

struct tagHardwareStackFrame {
  uint32_t R0;
  uint32_t R1;
  uint32_t R2;
  uint32_t R3;
  uint32_t R12;
  union {
    uint32_t LR;
    uint32_t R14;
  };
  union {
    uint32_t PC;
    uint32_t R15;
  };
  uint32_t xPSR;
  uint32_t D0;
  uint32_t D1;
  uint32_t D2;
  uint32_t D3;
  uint32_t D4;
  uint32_t D5;
  uint32_t D6;
  uint32_t D7;
  uint32_t D8;
  uint32_t D9;
  uint32_t D10;
  uint32_t D11;
  uint32_t D12;
  uint32_t D13;
  uint32_t D14;
  uint32_t D15;
  uint32_t FPSCR;
} __attribute__ ((aligned(8)));

typedef struct tagHardwareStackFrame tHardwareStackFrame;

struct tagSoftwareStackFrame {
  union {
    uint32_t R13;
    uint32_t PSP;
  };
  uint32_t R4;
  uint32_t R5;
  uint32_t R6;
  uint32_t R7;
  uint32_t R8;
  uint32_t R9;
  uint32_t R10;
  uint32_t R11;
  uint32_t D0;
  uint32_t D1;
  uint32_t D2;
  uint32_t D3;
  uint32_t D4;
  uint32_t D5;
  uint32_t D6;
  uint32_t D7;
  uint32_t D8;
  uint32_t D9;
  uint32_t D10;
  uint32_t D11;
  uint32_t D12;
  uint32_t D13;
  uint32_t D14;
  uint32_t D15;
} __attribute__ ((aligned(8)));

typedef struct tagSoftwareStackFrame tSoftwareStackFrame;

struct tagTask {
  char m_pName[ TASK_NAME_LENGTH ];
  uint16_t m_uiID;
  uint16_t m_uiSignals;
  uint8_t m_uiPriority;
  void (*m_pFunction)(void *);
  uint8_t m_pStack[ TASK_STACK_SIZE ];
  tSoftwareStackFrame m_sSoftwareStackFrame;
};

typedef struct tagTask tTask;

struct tagTasksList {
  tTask m_sTask;
  struct tagTasksList *m_pNext;
};

typedef struct tagTasksList tTasksList;

#endif // __TASK_HPP

// end of task.hpp file.
