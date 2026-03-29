//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// log.hpp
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

#ifndef __LOG_HPP
#define __LOG_HPP

#include <exception>
#include <cinttypes>
#include <cstring>
#include <algorithm>
#include <array>
#include <iterator>

#include "utilities.hpp"
#include "queue.hpp"

#define NAME_LENGTH 16
#define MESSAGE_LENGTH 64
#ifndef LOG_QUEUE_DEPTH
#define LOG_QUEUE_DEPTH 128
#endif

namespace LOG {

  enum tagLogLevels {
    LOG_GENERIC = 0x00000000,
    LOG_INFO,
    LOG_MESSAGE,
    LOG_WARNING,
    LOG_ERROR
  };

  typedef enum tagLogLevels tLogLevels;

  struct tagLog {
    uint32_t m_nSerial;
    uint32_t m_nTimestamp;
    char m_pName[ NAME_LENGTH ];
    char m_pMessage[ MESSAGE_LENGTH ];
    void (*m_pWhere)(void);
    tLogLevels m_sLogLevel;
  };

  typedef struct tagLog tLog;

  template < size_t N > class log
  {
  public:
    log(void);
    log(const log &);
    ~log(void);

  public:
    log &operator=(const log &);

  public:
    bool init(void);
    bool push(const tLog &);
    bool pull(tLog &);

  private:
    QUEUE::queue< tLog, N > m_sQueue;
  };

  template < size_t N > log<N>::log(void)
  {
  }

  template < size_t N > log<N>::log(const log &sLog)
  {
    *this = sLog;
  }

  template < size_t N > log<N>::~log(void)
  {
  }

  template < size_t N > log<N> &log<N>::operator=(const log &sLog)
  {
    this -> m_sQueue = sLog.m_sQueue;
    return *this;
  }

  template < size_t N > bool log<N>::init(void)
  {
    return this -> m_sQueue.init();
  }

  template < size_t N > bool log<N>::push(const tLog &sLog)
  {
    return this -> m_sQueue.push(sLog);
  }

  template < size_t N > bool log<N>::pull(tLog &sLog)
  {
    return this -> m_sQueue.pull(sLog);
  }

}

#endif // __LOG_HPP

// end of log.hpp file.
