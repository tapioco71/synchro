//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// error.cpp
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

#include "error.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  error::error(const char *pName,		\
	       const char *pMessage,		\
	       void (*pWhere)(void),		\
	       const tErrorCode &sCode,	\
	       const uint32_t &nTimeStamp,	\
	       void (*pHandler)(void))
  {
    if(pName) {
      strncpy(m_sError.m_pName, pName, NAME_LENGTH - 1);
      m_sError.m_pName[ NAME_LENGTH - 1 ] = '\0';
    }
    if(pMessage) {
      strncpy(m_sError.m_pMessage, pMessage, MESSAGE_LENGTH - 1);
      m_sError.m_pMessage[ MESSAGE_LENGTH - 1 ] = '\0';
    }
    m_sError.m_pWhere = pWhere;
    m_sError.m_nCode = sCode;
    m_sError.m_nTimeStamp = nTimeStamp;
    m_sError.m_pHandler = pHandler;
  }

  error::error(const error &e)
  {
    *this = e;
  }

  error::~error()
  {
  }

  error &error::operator=(const error &e)
  {
    this -> m_sError = e.m_sError;
    return *this;
  }

  tError error::getError(void)
  {
    return m_sError;
  }

  void (*error::getWhere(void))(void)
  {
    return m_sError.m_pWhere;
  }

  void error::setWhere(void (*pWhere)(void))
  {
    m_sError.m_pWhere = pWhere;
  }

  void error::yield(void)
  {
    if (m_sError.m_pHandler)
      (m_sError.m_pHandler)();
  }

#ifdef __cplusplus
}
#endif

// end of error.cpp file.
