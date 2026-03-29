//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_hsem.cpp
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

#include "system.hpp"
#include "stm32h7xx_hsem.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  // Globals.
  extern uint32_t nLocalTime;
  extern LOG::log< LOG_QUEUE_DEPTH > sSystemLogs;

  //
  extern void HardFault_Handler(void);

namespace HSEM {

  HSEM::HSEM(const uint32_t &nBase)
  {
    if(nBase != 0)
      setBase(nBase);
    else
      setBase(HSEM_BASE);
    if(this -> getBase()) {
      size_t i = 0;
      for(uint32_t j = HSEM_R0; j <= HSEM_R31; j += 4)
        this -> m_sR[ i++ ] = reinterpret_cast< tHSEM_R * >((*this)[ j ]);
      i = 0;
      for(uint32_t j = HSEM_RLR0; j <= HSEM_RLR31; j += 4)
        this -> m_sRLR[ i++ ] = reinterpret_cast< tHSEM_RLR * >((*this)[ j ]);
      this -> m_pIER = reinterpret_cast< tHSEM_IER * >((*this)[ HSEM_IER ]);
      this -> m_pICR = reinterpret_cast< tHSEM_ICR * >((*this)[ HSEM_ICR ]);
      this -> m_pISR = reinterpret_cast< tHSEM_ISR * >((*this)[ HSEM_ISR ]);
      this -> m_pMISR = reinterpret_cast< tHSEM_MISR * >((*this)[ HSEM_MISR ]);
      this -> m_pCR = reinterpret_cast< tHSEM_CR * >((*this)[ HSEM_CR ]);
      this -> m_pKEYR = reinterpret_cast< tHSEM_KEYR * >((*this)[ HSEM_KEYR ]);
    } else {
      size_t i = 0;
      for(uint32_t j = HSEM_R0; j <= HSEM_R31; j += 4)
        this -> m_sR[ i++ ] = nullptr;
      i = 0;
      for(uint32_t j = HSEM_RLR0; j <= HSEM_RLR31; j += 4)
        this -> m_sRLR[ i++ ] = nullptr;
      this -> m_pIER = nullptr;
      this -> m_pICR = nullptr;
      this -> m_pISR = nullptr;
      this -> m_pMISR = nullptr;
      this -> m_pCR = nullptr;
      this -> m_pKEYR = nullptr;
    }
  }

  HSEM::HSEM(const HSEM &sHSEM)
  {
    *this = sHSEM;
  }

  HSEM::~HSEM()
  {
  }

  HSEM &HSEM::operator=(const HSEM &sHSEM)
  {
    std::copy(sHSEM.m_sR.begin(), sHSEM.m_sR.end(), this -> m_sR.begin());
    std::copy(sHSEM.m_sRLR.begin(), sHSEM.m_sRLR.end(), this -> m_sRLR.begin());
    this -> m_pIER = sHSEM.m_pIER;
    this -> m_pICR = sHSEM.m_pICR;
    this -> m_pISR = sHSEM.m_pISR;
    this -> m_pMISR = sHSEM.m_pMISR;
    this -> m_pCR = sHSEM.m_pCR;
    this -> m_pKEYR = sHSEM.m_pKEYR;
    return *this;
  }

  tHSEM_R *HSEM::getR(const size_t &nIndex)
  {
    tHSEM_R *pReturnValue = nullptr;
    //
    if(getBase()) {
      if(nIndex < this -> m_sR.size()) {
	pReturnValue = this -> m_sR[ nIndex ];
      }
    }
    return pReturnValue;
  }

  tHSEM_RLR *HSEM::getRLR(const size_t &nIndex)
  {
    tHSEM_RLR *pReturnValue = nullptr;
    //
    if(this -> getBase()) {
      if(nIndex < this -> m_sRLR.size()) {
	pReturnValue = this -> m_sRLR[ nIndex ];
      }
    }
    return pReturnValue;
  }

  tHSEM_IER *HSEM::getIER(void)
  {
    tHSEM_IER *pReturnValue = nullptr;
    //
    if(this -> getBase()) {
      pReturnValue = this -> m_pIER;
    }
    return pReturnValue;
  }

  tHSEM_ICR *HSEM::getICR(void)
  {
    tHSEM_ICR *pReturnValue = nullptr;
    //
    if(this -> getBase()) {
      pReturnValue = this -> m_pICR;
    }
    return pReturnValue;
  }

  tHSEM_ISR *HSEM::getISR(void)
  {
    tHSEM_ISR *pReturnValue = nullptr;
    //
    if(this -> getBase()) {
      pReturnValue = this -> m_pISR;
    }
    return pReturnValue;
  }

  tHSEM_MISR *HSEM::getMISR(void)
  {
    tHSEM_MISR *pReturnValue = nullptr;
    //
    if(this -> getBase()) {
      pReturnValue = this -> m_pMISR;
    }
    return pReturnValue;
  }

  tHSEM_CR *HSEM::getCR(void)
  {
    tHSEM_CR *pReturnValue = nullptr;
    //
    if(this -> getBase()) {
      pReturnValue = this -> m_pCR;
    }
    return pReturnValue;
  }

  tHSEM_KEYR *HSEM::getKEYR(void)
  {
    tHSEM_KEYR *pReturnValue = nullptr;
    //
    if(this -> getBase()) {
      pReturnValue = this -> m_pKEYR;
    }
    return pReturnValue;
  }

  bool HSEM::init(void)
  {
    bool bReturnValue = false;
    //
    if(this -> getBase()) {
      ;
      bReturnValue = true;
    }
    return bReturnValue;
  }

  bool HSEM::deInit(void)
  {
    bool bReturnValue = false;
    //
    if(this -> getBase()) {
      ;
      bReturnValue = true;
    }
    return bReturnValue;
  }

  bool HSEM::writeLock(const size_t &nLock,		\
                       const uint8_t &nProcID,		\
                       const uint8_t &nMasterID)
  {
    bool bReturnValue = false;
    //
    if(this -> getBase()) {
      assert_param(IS_HSEM_LOCK_NAME(nLock));
      assert_param(IS_HSEM_PROCID_VALUE(nProcID));
      assert_param(IS_HSEM_MASTERID_VALUE(nMasterID));
      tHSEM_R sTempR;
      sTempR.R = this -> m_sR[ nLock ] -> R;
      sTempR.PROCID = (nProcID & 0b1111);
      sTempR.MASTERID = (nMasterID & 0b11111111);
      sTempR.LOCK = 1;
      this -> m_sR[ nLock ] -> R = sTempR.R;
      bReturnValue = (sTempR.LOCK == 1);
    }
    return bReturnValue;
  }

  bool HSEM::readLock(const size_t &nLock,	\
                      const uint8_t &nMasterID)
  {
    bool bReturnValue = false;
    //
    if(this -> getBase()) {
      assert_param(IS_HSEM_LOCK_NAME(nLock));
      assert_param(IS_HSEM_MASTERID_VALUE(nMasterID));
      tHSEM_RLR sTempRLR;
      sTempRLR.RLR = this -> m_sRLR[ nLock ] -> RLR;
      bReturnValue = (sTempRLR.MASTERID == (nMasterID & 0b11111111));
    }
    return bReturnValue;
  }

}

#ifdef __cplusplus
}
#endif

// end of stm32f7xx_hsem.cpp file.
