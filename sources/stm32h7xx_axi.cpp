//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_axi.hpp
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

#include "stm32h7xx_axi.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  // Globals.
  extern uint32_t nLocalTime;
  extern LOG::log< LOG_QUEUE_DEPTH > sSystemLogs;

  //
  extern void HardFault_Handler(void);

  namespace AXI {

    AXI::AXI(const uint32_t &nBase)
    {
      setBase(nBase);
      if(getBase()) {
	this -> m_pPERIPH_ID_4 = reinterpret_cast<tAXI_PERIPH_ID_4 *>((*this)[ AXI_PERIPH_ID_4 ]);
	this -> m_pPERIPH_ID_0 = reinterpret_cast<tAXI_PERIPH_ID_0 *>((*this)[ AXI_PERIPH_ID_0 ]);
	this -> m_pPERIPH_ID_1 = reinterpret_cast<tAXI_PERIPH_ID_1 *>((*this)[ AXI_PERIPH_ID_1 ]);
	this -> m_pPERIPH_ID_2 = reinterpret_cast<tAXI_PERIPH_ID_2 *>((*this)[ AXI_PERIPH_ID_2 ]);
	this -> m_pPERIPH_ID_3 = reinterpret_cast<tAXI_PERIPH_ID_3 *>((*this)[ AXI_PERIPH_ID_3 ]);
	this -> m_pCOMP_ID_0 = reinterpret_cast<tAXI_COMP_ID_0 *>((*this)[ AXI_COMP_ID_0 ]);
	this -> m_pCOMP_ID_1 = reinterpret_cast<tAXI_COMP_ID_1 *>((*this)[ AXI_COMP_ID_1 ]);
	this -> m_pCOMP_ID_2 = reinterpret_cast<tAXI_COMP_ID_23 *>((*this)[ AXI_COMP_ID_2 ]);
	this -> m_pCOMP_ID_3 = reinterpret_cast<tAXI_COMP_ID_23 *>((*this)[ AXI_COMP_ID_3 ]);
	for(int i = 1; i <= 8; i++) {
	  this -> m_sTARGx_FN_MOD_ISS_BM[ i - 1 ] = reinterpret_cast< tAXI_TARG_FN_MOD_ISS_BM * >((*this)[ AXI_TARG1_FN_MOD_ISS_BM + 0x1000 * i ]);
	  if((i == 1) || (i == 2) || (i == 7) || (i == 8)) {
	    this -> m_sTARGx_FN_MOD2[ i - 1 ] = reinterpret_cast< tAXI_TARG_FN_MOD2 * >((*this)[ AXI_TARG1_FN_MOD2 + 0x1000 * i ]);
	    this -> m_sTARGx_FN_MOD[ i - 1 ] = reinterpret_cast< tAXI_TARG_FN_MOD * >((*this)[ AXI_TARG1_FN_MOD + 0x1000 * i ]);
	  }
	  if((i == 1) || (i == 2)) {
	    this -> m_sTARGx_FN_MOD_LB[ i - 1 ] = reinterpret_cast< tAXI_TARG_FN_MOD_LB * >((*this)[ AXI_TARG1_FN_MOD_LB + 0x1000 * i ]);
	  }
	  if((i == 1) || (i == 3)) {
	    this -> m_sINIx_FN_MOD2[ i - 1 ] = reinterpret_cast< tAXI_INI_FN_MOD2 * >((*this)[ AXI_INI1_FN_MOD2 + 0x1000 * i ]);
	    this -> m_sINIx_FN_MOD_AHB[ i - 1 ] = reinterpret_cast< tAXI_INI_FN_MOD_AHB * >((*this)[ AXI_INI1_FN_MOD_AHB + 0x1000 * i ]);
	  }
	}
	for(int i = 1; i <= 76; i++) {
	  this -> m_sINIx_READ_QOS[ i - 1 ] = reinterpret_cast< tAXI_INI_READ_QOS * >((*this)[ AXI_INI1_READ_QOS + 0x1000 * i ]);
	  this -> m_sINIx_WRITE_QOS[ i - 1 ] = reinterpret_cast< tAXI_INI_WRITE_QOS * >((*this)[ AXI_INI1_WRITE_QOS + 0x1000 * i ]);
	  this -> m_sINIx_FN_MOD[ i - 1 ] = reinterpret_cast< tAXI_INI_FN_MOD * >((*this)[ AXI_INI1_FN_MOD + 0x1000 * i ]);
	}
      } else {
	this -> m_pPERIPH_ID_4 = nullptr;
	this -> m_pPERIPH_ID_0 = nullptr;
	this -> m_pPERIPH_ID_1 = nullptr;
	this -> m_pPERIPH_ID_2 = nullptr;
	this -> m_pPERIPH_ID_3 = nullptr;
	this -> m_pCOMP_ID_0 = nullptr;
	this -> m_pCOMP_ID_1 = nullptr;
	this -> m_pCOMP_ID_2 = nullptr;
	this -> m_pCOMP_ID_3 = nullptr;
	for(int i = 1; i <= 8; i++) {
	  this -> m_sTARGx_FN_MOD_ISS_BM[ i - 1 ] = nullptr;
	  if((i == 1) || (i == 2) || (i == 7) || (i == 8)) {
	    this -> m_sTARGx_FN_MOD2[ i - 1 ] = nullptr;
	    this -> m_sTARGx_FN_MOD[ i - 1 ] = nullptr;
	  }
	  if((i == 1) || (i == 2)) {
	    this -> m_sTARGx_FN_MOD_LB[ i - 1 ] = nullptr;
	  }
	  if((i == 1) || (i == 3)) {
	    this -> m_sINIx_FN_MOD2[ i - 1 ] = nullptr;
	    this -> m_sINIx_FN_MOD_AHB[ i - 1 ] = nullptr;
	  }
	}
	for(int i = 1; i <= 76; i++) {
	  this -> m_sINIx_READ_QOS[ i - 1 ] = nullptr;
	  this -> m_sINIx_WRITE_QOS[ i - 1 ] = nullptr;
	  this -> m_sINIx_FN_MOD[ i - 1 ] = nullptr;
	}
      }
    }

    AXI::AXI(const AXI &sAXI)
    {
      *this = sAXI;
    }

    AXI::~AXI()
    {
      this -> m_pPERIPH_ID_4 = nullptr;
      this -> m_pPERIPH_ID_0 = nullptr;
      this -> m_pPERIPH_ID_1 = nullptr;
      this -> m_pPERIPH_ID_2 = nullptr;
      this -> m_pPERIPH_ID_3 = nullptr;
      this -> m_pCOMP_ID_0 = nullptr;
      this -> m_pCOMP_ID_1 = nullptr;
      this -> m_pCOMP_ID_2 = nullptr;
      this -> m_pCOMP_ID_3 = nullptr;
      for(int i = 1; i <= 8; i++) {
	this -> m_sTARGx_FN_MOD_ISS_BM[ i - 1 ] = nullptr;
	if((i == 1) || (i == 2) || (i == 7) || (i == 8)) {
	  this -> m_sTARGx_FN_MOD2[ i - 1 ] = nullptr;
	  this -> m_sTARGx_FN_MOD[ i - 1 ] = nullptr;
	}
	if((i == 1) || (i == 2)) {
	  this -> m_sTARGx_FN_MOD_LB[ i - 1 ] = nullptr;
	}
	if((i == 1) || (i == 3)) {
	  this -> m_sINIx_FN_MOD2[ i - 1 ] = nullptr;
	  this -> m_sINIx_FN_MOD_AHB[ i - 1 ] = nullptr;
	}
      }
      for(int i = 1; i <= 76; i++) {
	this -> m_sINIx_READ_QOS[ i - 1 ] = nullptr;
	this -> m_sINIx_WRITE_QOS[ i - 1 ] = nullptr;
	this -> m_sINIx_FN_MOD[ i - 1 ] = nullptr;
      }
    }

    AXI &AXI::operator=(const AXI &sAXI)
    {
      this -> m_pPERIPH_ID_4 = sAXI.m_pPERIPH_ID_4;
      this -> m_pPERIPH_ID_0 = sAXI.m_pPERIPH_ID_0;
      this -> m_pPERIPH_ID_1 = sAXI.m_pPERIPH_ID_1;
      this -> m_pPERIPH_ID_2 = sAXI.m_pPERIPH_ID_2;
      this -> m_pPERIPH_ID_3 = sAXI.m_pPERIPH_ID_3;
      this -> m_pCOMP_ID_0 = sAXI.m_pCOMP_ID_0;
      this -> m_pCOMP_ID_1 = sAXI.m_pCOMP_ID_1;
      this -> m_pCOMP_ID_2 = sAXI.m_pCOMP_ID_2;
      this -> m_pCOMP_ID_3 = sAXI.m_pCOMP_ID_3;
      for(int i = 1; i <= 8; i++) {
	this -> m_sTARGx_FN_MOD_ISS_BM[ i - 1 ] = sAXI.m_sTARGx_FN_MOD_ISS_BM[ i - 1 ];
	if((i == 1) || (i == 2) || (i == 7) || (i == 8)) {
	  this -> m_sTARGx_FN_MOD2[ i - 1 ] = sAXI.m_sTARGx_FN_MOD2[ i - 1 ];
	  this -> m_sTARGx_FN_MOD[ i - 1 ] = sAXI.m_sTARGx_FN_MOD[ i - 1 ];
	}
	if((i == 1) || (i == 2)) {
	  this -> m_sTARGx_FN_MOD_LB[ i - 1 ] = sAXI.m_sTARGx_FN_MOD_LB[ i - 1 ];
	}
	if((i == 1) || (i == 3)) {
	  this -> m_sINIx_FN_MOD2[ i - 1 ] = sAXI.m_sINIx_FN_MOD2[ i - 1 ];
	  this -> m_sINIx_FN_MOD_AHB[ i - 1 ] = sAXI.m_sINIx_FN_MOD_AHB[ i - 1 ];
	}
      }
      for(int i = 1; i <= 76; i++) {
	this -> m_sINIx_READ_QOS[ i - 1 ] = sAXI.m_sINIx_READ_QOS[ i - 1 ];
	this -> m_sINIx_WRITE_QOS[ i - 1 ] = sAXI.m_sINIx_WRITE_QOS[ i - 1 ];
	this -> m_sINIx_FN_MOD[ i - 1 ] = sAXI.m_sINIx_FN_MOD[ i - 1 ];
      }
      return *this;
    }

    tAXI_PERIPH_ID_4 *AXI::getPERIPH_ID_4(void)
    {
      tAXI_PERIPH_ID_4 *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pPERIPH_ID_4;
      }
      return pReturnValue;
    }

    tAXI_PERIPH_ID_0 *AXI::getPERIPH_ID_0(void)
    {
      tAXI_PERIPH_ID_0 *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pPERIPH_ID_0;
      }
      return pReturnValue;
    }

    tAXI_PERIPH_ID_1 *AXI::getPERIPH_ID_1(void)
    {
      tAXI_PERIPH_ID_1 *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pPERIPH_ID_1;
      }
      return pReturnValue;
    }

    tAXI_PERIPH_ID_2 *AXI::getPERIPH_ID_2(void)
    {
      tAXI_PERIPH_ID_2 *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pPERIPH_ID_2;
      }
      return pReturnValue;
    }

    tAXI_PERIPH_ID_3 *AXI::getPERIPH_ID_3(void)
    {
      tAXI_PERIPH_ID_3 *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pPERIPH_ID_3;
      }
      return pReturnValue;
    }

    tAXI_COMP_ID_0 *AXI::getCOMP_ID_0(void)
    {
      tAXI_COMP_ID_0 *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pCOMP_ID_0;
      }
      return pReturnValue;
    }

    tAXI_COMP_ID_1 *AXI::getCOMP_ID_1(void)
    {
      tAXI_COMP_ID_1 *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pCOMP_ID_1;
      }
      return pReturnValue;
    }

    tAXI_COMP_ID_23 *AXI::getCOMP_ID_2(void)
    {
      tAXI_COMP_ID_23 *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pCOMP_ID_2;
      }
      return pReturnValue;
    }

    tAXI_COMP_ID_23 *AXI::getCOMP_ID_3(void)
    {
      tAXI_COMP_ID_23 *pReturnValue = nullptr;
      //
      if(getBase()) {
	pReturnValue = this -> m_pCOMP_ID_3;
      }
      return pReturnValue;
    }

    tAXI_TARG_FN_MOD_ISS_BM *AXI::getTARGx_FN_MOD_ISS_BM(const size_t &nIndex)
    {
      tAXI_TARG_FN_MOD_ISS_BM *pReturnValue = nullptr;
      //
      if(getBase())
	if((nIndex >= 1) && (nIndex <= 8))
	  pReturnValue = this -> m_sTARGx_FN_MOD_ISS_BM[ nIndex - 1 ];
      return pReturnValue;
    }

    std::array< tAXI_TARG_FN_MOD_ISS_BM *, 8 > AXI::getTARGx_FN_MOD_ISS_BMArray(void)
    {
      return this -> m_sTARGx_FN_MOD_ISS_BM;
    }

    tAXI_TARG_FN_MOD2 *AXI::getTARGx_FN_MOD2(const size_t &nIndex)
    {
      tAXI_TARG_FN_MOD2 *pReturnValue = nullptr;
      //
      if(getBase())
	if((nIndex == 1) || (nIndex == 2) || (nIndex == 7) || (nIndex == 8))
	  pReturnValue = this -> m_sTARGx_FN_MOD2[ nIndex - 1 ];
      return pReturnValue;
    }

    std::array< tAXI_TARG_FN_MOD2 *, 8 > AXI::getTARGx_FN_MOD2Array(void)
    {
      return this -> m_sTARGx_FN_MOD2;
    }

    tAXI_TARG_FN_MOD_LB *AXI::getTARGx_FN_MOD_LB(const size_t &nIndex)
    {
      tAXI_TARG_FN_MOD_LB *pReturnValue = nullptr;
      //
      if(getBase())
	if((nIndex == 1) || (nIndex == 2))
	  pReturnValue = this -> m_sTARGx_FN_MOD_LB[ nIndex - 1 ];
      return pReturnValue;
    }

    std::array< tAXI_TARG_FN_MOD_LB *, 2 > AXI::getTARGx_FN_MOD_LBArray(void)
    {
      return this -> m_sTARGx_FN_MOD_LB;
    }

    tAXI_TARG_FN_MOD *AXI::getTARGx_FN_MOD(const size_t &nIndex)
    {
      tAXI_TARG_FN_MOD *pReturnValue = nullptr;
      //
      if(getBase())
	if((nIndex == 1) || (nIndex == 2) || (nIndex == 7) || (nIndex == 8))
	  pReturnValue = this -> m_sTARGx_FN_MOD[ nIndex - 1 ];
      return pReturnValue;
    }

    std::array< tAXI_TARG_FN_MOD *, 8 > AXI::getTARGx_FN_MODArray(void)
    {
      return this -> m_sTARGx_FN_MOD;
    }

    tAXI_INI_FN_MOD2 *AXI::getINIx_FN_MOD2(const size_t &nIndex)
    {
      tAXI_INI_FN_MOD2 *pReturnValue = nullptr;
      //
      if(getBase())
	if((nIndex == 1) || (nIndex == 3))
	  pReturnValue = this -> m_sINIx_FN_MOD2[ nIndex - 1 ];
      return pReturnValue;
    }

    std::array< tAXI_INI_FN_MOD2 *, 3 > AXI::getINIx_FN_MOD2Array(void)
    {
      return this -> m_sINIx_FN_MOD2;
    }

    tAXI_INI_FN_MOD_AHB *AXI::getINIx_FN_MOD_AHB(const size_t &nIndex)
    {
      tAXI_INI_FN_MOD_AHB *pReturnValue = nullptr;
      //
      if(getBase())
	if((nIndex == 1) || (nIndex == 3))
	  pReturnValue = this -> m_sINIx_FN_MOD_AHB[ nIndex - 1 ];
      return pReturnValue;
    }

    std::array< tAXI_INI_FN_MOD_AHB *, 3 > AXI::getINIx_FN_MOD_AHBArray(void)
    {
      return this -> m_sINIx_FN_MOD_AHB;
    }

    tAXI_INI_READ_QOS *AXI::getINIx_READ_QOS(const size_t &nIndex)
    {
      tAXI_INI_READ_QOS *pReturnValue = nullptr;
      //
      if(getBase())
	if((nIndex >= 1) && (nIndex <= 76))
	  pReturnValue = this -> m_sINIx_READ_QOS[ nIndex - 1 ];
      return pReturnValue;
    }

    std::array< tAXI_INI_READ_QOS *, 76 > AXI::getINIx_READ_QOSArray(void)
    {
      return this -> m_sINIx_READ_QOS;
    }

    tAXI_INI_WRITE_QOS *AXI::getINIx_WRITE_QOS(const size_t &nIndex)
    {
      tAXI_INI_WRITE_QOS *pReturnValue = nullptr;
      //
      if(getBase())
	if((nIndex >= 1) && (nIndex <= 76))
	  pReturnValue = this -> m_sINIx_WRITE_QOS[ nIndex - 1 ];
      return pReturnValue;
    }

    std::array< tAXI_INI_WRITE_QOS *, 76 > AXI::getINIx_WRITE_QOSArray(void)
    {
      return this -> m_sINIx_WRITE_QOS;
    }

    tAXI_INI_FN_MOD *AXI::getINIx_FN_MOD(const size_t &nIndex)
    {
      tAXI_INI_FN_MOD *pReturnValue = nullptr;
      //
      if(getBase())
	if((nIndex >= 1) && (nIndex <= 76))
	  pReturnValue = this -> m_sINIx_FN_MOD[ nIndex - 1 ];
      return pReturnValue;
    }

    std::array< tAXI_INI_FN_MOD *, 76 > AXI::getINIx_FN_MODArray(void)
    {
      return this -> m_sINIx_FN_MOD;
    }

    bool AXI::init()
    {
      bool bReturnValue = false;
      //
      return bReturnValue;
    }

  }

#ifdef __cplusplus
}
#endif

// end of stm32h7xx_axi.cpp file.
