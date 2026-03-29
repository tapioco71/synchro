//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// lock.cpp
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

#include "lock.hpp"

#ifndef __cplusplus
extern "C" {
#endif

  lock::lock()
  {
    __CLREX();
    m_nLock = LOCK_FREE;
    m_nTimeout = 0;
  }

  lock::~lock()
  {
  }

  bool lock::acquire(const uint32_t &nTimeout)
  {
    bool acquired = false;
    //
    m_nTimeout = nTimeout;
    FOREVER {
      if (__LDREXB((uint8_t *) &this -> m_nLock) == LOCK_FREE)
        acquired = (__STREXB((uint8_t) LOCK_ACQUIRED, (uint8_t *) &this -> m_nLock) == 0 ? true : false);
      if (!acquired) {
        if ((nTimeout > 0) && (m_nTimeout-- <= 0))
          break;
      } else
        break;
    }
    __DMB();
    return acquired;
  }

  void lock::release(void)
  {
    __DMB();
    m_nLock = 0;
  }

#ifndef __cplusplus
}
#endif

// end of lock.cpp file.
