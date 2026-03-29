//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_octospim.hpp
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

#include "stm32h7xx_octospim.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  namespace OCTOSPIM {

    OCTOSPIM::OCTOSPIM(const uint32_t &nBase)
    {
      if(nBase != 0)
	this -> setBase(nBase);
      else
	this -> setBase(OCTOSPIM_BASE);
      if(this -> getBase() != 0) {
	this -> m_pCR = reinterpret_cast< tOCTOSPIM_CR *>((*this)[ OCTOSPIM_CR ]);
	for(size_t i = 0; i < this -> m_sPxCR.size(); i++)
	  this -> m_sPxCR[ i ] = reinterpret_cast< tOCTOSPIM_PxCR * >((*this)[ OCTOSPIM_P1CR + (i << 2) ]);
      } else {
	this -> m_pCR = nullptr;
	for(auto pI = this -> m_sPxCR.begin(); pI != this -> m_sPxCR.end(); pI++)
	  *pI = nullptr;
      }
    }

    OCTOSPIM::OCTOSPIM(const OCTOSPIM &sSPI)
    {
      *this = sSPI;
    }

    OCTOSPIM::~OCTOSPIM(void)
    {
      ;
    }

    OCTOSPIM &OCTOSPIM::operator=(const OCTOSPIM &sSPI)
    {
      this -> m_pCR = sSPI.m_pCR;
      std::copy(sSPI.m_sPxCR.begin(), sSPI.m_sPxCR.end(), this -> m_sPxCR.begin());
      return *this;
    }

    tOCTOSPIM_CR *OCTOSPIM::getCR(void)
    {
      return this -> m_pCR;
    }

    tOCTOSPIM_PxCR *OCTOSPIM::getPxCR(const size_t &nIndex)
    {
      tOCTOSPIM_PxCR *pReturnValue = nullptr;
      //
      if(nIndex < this -> m_sPxCR.size())
	pReturnValue = this -> m_sPxCR[ nIndex ];
      return pReturnValue;
    }

  }

#ifdef __cplusplus
}
#endif

// end of stm32h7xx_octospim.cpp file.
