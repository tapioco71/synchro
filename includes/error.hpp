//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// error.hpp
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

#ifndef __ERROR_HPP
#define __ERROR_HPP

#include <exception>
#include <cinttypes>
#include <cstring>

#include "utilities.hpp"
#include "queue.hpp"

#define NAME_LENGTH 16
#define MESSAGE_LENGTH 64
#ifndef ERRORS_QUEUE_DEPTH
#define ERRORS_QUEUE_DEPTH 16
#endif

#ifdef __cplusplus
extern "C" {
#endif

  enum tagErrorCode {
    NO_ERROR = 0x00000000,
    ERROR_NO_POINTER = 0x00000001,
    ERROR_IO_WRONG_TYPE = 0x00000002,
    ERROR_IO_DEVICE = 0x80000000
  };

  typedef enum tagErrorCode tErrorCode;

  struct tagError {
    char m_pName[ NAME_LENGTH ];
    char m_pMessage[ MESSAGE_LENGTH ];
    void (*m_pWhere)(void);
    tErrorCode m_nCode;
    uint32_t m_nTimeStamp;
    void (*m_pHandler)(void);
  };

  typedef struct tagError tError;

  class error : public std::exception
  {
  public:
    error(const char *pName = nullptr,	      \
	  const char *pMessage = nullptr,     \
	  void (*pWhere)(void) = nullptr,     \
	  const tErrorCode &nCode = NO_ERROR, \
	  const uint32_t &nTimestamp = 0,     \
	  void (*handler)(void) = nullptr);
    error(const error &);
    ~error();

  public:
    error &operator=(const error &);

  public:
    tError getError(void);
    void (*getWhere(void))(void);
    void setWhere(void (*pWhere)(void) = nullptr);
    void yield(void);

  private:
    tError m_sError;
  };

#ifdef __cplusplus
}
#endif

#endif // __ERROR_HPP

// end of error.hpp file.
