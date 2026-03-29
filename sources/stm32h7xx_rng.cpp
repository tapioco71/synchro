//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_rng.cpp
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

#include "stm32h7xx_rng.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  // Globals
  extern uint32_t nLocalTime;
  extern LOG::log< LOG_QUEUE_DEPTH > sSystemLogs;

  //
  extern void HardFault_Handler(void);

  namespace RNG {

    RNG::RNG(const uint32_t &nBase)
    {
      if(nBase != 0)
        this -> setBase(nBase);
      else
        this -> setBase(RNG_BASE);
      if(this -> getBase()) {
        this -> m_pCR = reinterpret_cast< tRNG_CR * >((*this)[ RNG_CR ]);
        this -> m_pSR = reinterpret_cast< tRNG_SR * >((*this)[ RNG_SR ]);
        this -> m_pDR = reinterpret_cast< tRNG_DR * >((*this)[ RNG_DR ]);
        this -> m_pHTCR = reinterpret_cast< tRNG_HTCR * >((*this)[ RNG_HTCR ]);
      } else {
        this -> m_pCR = nullptr;
        this -> m_pSR = nullptr;
        this -> m_pDR = nullptr;
        this -> m_pHTCR = nullptr;
      }
    }

    RNG::RNG(const RNG &sRNG)
    {
      *this = sRNG;
    }

    RNG::~RNG(void)
    {
      this -> m_pCR = nullptr;
      this -> m_pSR = nullptr;
      this -> m_pDR = nullptr;
      this -> m_pHTCR = nullptr;
    }

    RNG &RNG::operator=(const RNG &sRNG)
    {
      this -> m_pCR = sRNG.m_pCR;
      this -> m_pSR = sRNG.m_pSR;
      this -> m_pDR = sRNG.m_pDR;
      this -> m_pHTCR = sRNG.m_pHTCR;
      return *this;
    }

    tRNG_CR *RNG::getCR(void)
    {
      return  this -> m_pCR;
    }

    tRNG_SR *RNG::getSR(void)
    {
      return this -> m_pSR;
    }

    tRNG_DR *RNG::getDR(void)
    {
      return this -> m_pDR;
    }

    tRNG_HTCR *RNG::getHTCR(void)
    {
      return this -> m_pHTCR;
    }

    int RNG::init(const tFunctionalState &sEnable,			\
		  const tFunctionalState &sIRQEnable,			\
		  const tFunctionalState &sClockErrorDetection,		\
		  const uint8_t &nConfig3,				\
		  const bool &bNISTMode,				\
		  const uint8_t &nConfig2,				\
		  const tClockDividerFactor &sClockDividerFactor,	\
		  const uint8_t &nConfig1,				\
		  const bool &bSoftReset,				\
		  const tFunctionalState &sConfigLock)
    {
      int nReturnValue = -1;
      tRNG_CR sTempCR;

      /*
       * 1. The analog  noise source  is  enabled,  and by default the RNG waits  16  cycles  of  RNG
       *    clock cycles (befor divider)  before starting to sample analog output and fulling 128-bit
       *    conditioning shift register;
       * 2. The conditioning hardware initializes, automatically triggering start-up behavior test on
       *    the raw data samples and known-answer tests;
       * 3. When start-up  health  tests  are completed.  During this time three 128-bit noise source
       *    samples are used;
       * 4. The  conditioning  stage  internal  input  data buffer is filled again with 128-bit and a
       *    number  of  conditioning  rounds  defined  by the RNG configuration (NIST or non-NIST) is
       *    performed.  The output buffer is the filled with the post processing result;
       * 5. The output buffer is refilled  automatically according to the RNG usage.
       */
      if(this -> getBase()) {

	// Disabling the peripheral so we can set the clock prescaler.
	sTempCR.CR = this -> m_pCR -> CR;
	sTempCR.RNGEN = 0;
	this -> m_pCR -> CR = sTempCR.CR;

	//
	sTempCR.CR = this -> m_pCR -> CR;
	sTempCR.CLKDIV = sClockDividerFactor;
	this -> m_pCR -> CR = sTempCR.CR;

	nReturnValue = 0;
      }
      return nReturnValue;
    }

    /*
     * brief:  Deinitializes the RNG peripheral registers to their default reset values.
     * param:  None
     * retval: None
     */
    int RNG::deInit(void)
    {
      int nReturnValue = -1;

      //
      if(this -> getBase()) {
	this -> m_pCR -> CR = 0x00800000;
	this -> m_pSR -> SR = 0x00000000;
	this -> m_pDR -> DR = 0x00000000;
	this -> m_pHTCR -> HTCR = 0x00005a4e;
	nReturnValue = 0;
      }
      return nReturnValue;
    }

    int RNG::healthCheck(void)
    {
      int nReturnValue = -1;

      //

      return nReturnValue;
    }

  } // namespace RNG.

#ifdef __cplusplus
}
#endif

// end of stm32h7xx_rng.cpp file.
