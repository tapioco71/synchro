//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_crs.cpp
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

#include "stm32h7xx_crs.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  //
  extern uint32_t nLocalTime;
  extern LOG::log< LOG_QUEUE_DEPTH > sSystemLogs;

  //
  extern void HardFault_Handler(void);

  namespace CRS {

    CRS::CRS(const uint32_t &nBase)
    {
      if(nBase != 0)
        this -> setBase(nBase);
      else
        this -> setBase(CRS_BASE);
      if(this -> getBase()) {
        this -> m_pCR = reinterpret_cast<tCRS_CR *>((*this)[ CRS_CR ]);
        this -> m_pCFGR = reinterpret_cast<tCRS_CFGR *>((*this)[ CRS_CFGR ]);
        this -> m_pISR = reinterpret_cast<tCRS_ISR *>((*this)[ CRS_ISR ]);
        this -> m_pICR = reinterpret_cast<tCRS_ICR *>((*this)[ CRS_ICR ]);
      } else {
        this -> m_pCR = nullptr;
        this -> m_pCFGR = nullptr;
        this -> m_pISR = nullptr;
        this -> m_pICR = nullptr;
      }
    }

    CRS::CRS(const CRS &sCRS)
    {
      *this = sCRS;
    }

    CRS::~CRS()
    {
      this -> m_pCR = nullptr;
      this -> m_pCFGR = nullptr;
      this -> m_pISR = nullptr;
      this -> m_pICR = nullptr;
    }

    CRS &CRS::operator=(const CRS &sCRS)
    {
      this -> m_pCR = sCRS.m_pCR;
      this -> m_pCFGR = sCRS.m_pCFGR;
      this -> m_pISR = sCRS.m_pISR;
      this -> m_pICR = sCRS.m_pICR;
      return *this;
    }

    tCRS_CR *CRS::getCR(void)
    {
      tCRS_CR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pCR;
      }
      return pReturnValue;
    }

    tCRS_CFGR *CRS::getCFGR(void)
    {
      tCRS_CFGR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pCFGR;
      }
      return pReturnValue;
    }

    tCRS_ISR *CRS::getISR(void)
    {
      tCRS_ISR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pISR;
      }
      return pReturnValue;
    }

    tCRS_ICR *CRS::getICR(void)
    {
      tCRS_ICR *pReturnValue = nullptr;
      //
      if(this -> getBase()) {
	pReturnValue = this -> m_pICR;
      }
      return pReturnValue;
    }

    void CRS::init(void)
    {
      if (this -> getBase()) {
	;
      }
    }

    /*
     * brief:  Deinitializes the CRS peripheral registers to their default reset values.
     * param:  None
     * retval: None
     */
    void CRS::deInit(void)
    {
      if(this -> getBase()) {
          ;
      }
    }

  }

#ifdef __cplusplus
}
#endif


// end of stm32h7xx_crs.cpp file.
