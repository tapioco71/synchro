//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// core_cm7.cpp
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

#include "core_cm7.hpp"

#ifdef __cplusplus
extern "C" {
#endif

  // Globals.
  extern uint32_t nLocalTime;
  extern LOG::log< LOG_QUEUE_DEPTH > sSystemLogs;

  //
  extern void HardFault_Handler(void);

  namespace CORE {

    //
    // NVIC core peripheral.
    //

    NVIC::NVIC(const uint32_t &nBase)
    {
      if(nBase != 0)
        setBase(nBase);
      else
        setBase(NVIC_BASE);
      m_pSCB = nullptr;
      if(getBase() != nullptr) {
	size_t j = 0;
	//
	for(int32_t i = NVIC_ISER0; i <= NVIC_ISER7; i += 4)
	  this -> m_sISER[ j++ ] = reinterpret_cast< tNVIC_ISER * >((*this)[ i ]);
	j = 0;
	for(int32_t i = NVIC_ICER0; i <= NVIC_ICER7; i += 4)
	  this -> m_sICER[ j++ ] = reinterpret_cast< tNVIC_ICER * >((*this)[ i ]);
	j = 0;
	for(int32_t i = NVIC_ISPR0; i <= NVIC_ISPR7; i += 4)
	  this -> m_sISPR[ j++ ] = reinterpret_cast< tNVIC_ISPR * >((*this)[ i ]);
	j = 0;
	for(int32_t i = NVIC_ICPR0; i <= NVIC_ICPR7; i += 4)
	  this -> m_sICPR[ j++ ] = reinterpret_cast< tNVIC_ICPR * >((*this)[ i ]);
	j = 0;
	for (int32_t i = NVIC_IABR0; i <= NVIC_IABR7; i += 4)
	  this -> m_sIABR[ j++ ] = reinterpret_cast< tNVIC_IABR * >((*this)[ i ]);
	j = 0;
	for(int32_t i = NVIC_IPR0; i <= NVIC_IPR59; i += 4)
	  this -> m_sIPR[ j++ ] = reinterpret_cast< tNVIC_IPR * >((*this)[ i ]);
	this -> m_pSTIR = reinterpret_cast< tNVIC_STIR * >((*this)[ NVIC_STIR ]);
      } else {
	for(auto p = this -> m_sISER.begin(); p != this -> m_sISER.end(); p++)
	  (*p) = nullptr;
	for(auto p = this -> m_sICER.begin(); p != this -> m_sICER.end(); p++)
	  (*p) = nullptr;
	for(auto p = this -> m_sISPR.begin(); p != this -> m_sISPR.end(); p++)
	  (*p) = nullptr;
	for(auto p = this -> m_sICPR.begin(); p != this -> m_sICPR.end(); p++)
	  (*p) = nullptr;
	for(auto p = this -> m_sIABR.begin(); p != this -> m_sIABR.end(); p++)
	  (*p) = nullptr;
	for(auto p = this -> m_sIPR.begin(); p != this -> m_sIPR.end(); p++)
	  (*p) = nullptr;
	this -> m_pSTIR = nullptr;
      }
    }

    NVIC::NVIC(const NVIC &a)
    {
      *this = a;
    }

    NVIC::~NVIC()
    {
    }

    NVIC &NVIC::operator=(const NVIC &a)
    {
      this -> m_pSCB = a.m_pSCB;
      std::copy(std::begin(a.m_sISER), std::end(a.m_sISER), std::begin(this -> m_sISER));
      std::copy(std::begin(a.m_sICER), std::end(a.m_sICER), std::begin(this -> m_sICER));
      std::copy(std::begin(a.m_sISPR), std::end(a.m_sISPR), std::begin(this -> m_sISPR));
      std::copy(std::begin(a.m_sICPR), std::end(a.m_sICPR), std::begin(this -> m_sICPR));
      std::copy(std::begin(a.m_sIABR), std::end(a.m_sIABR), std::begin(this -> m_sIABR));
      std::copy(std::begin(a.m_sIPR), std::end(a.m_sIPR), std::begin(this -> m_sIPR));
      this -> m_pSTIR = a.m_pSTIR;
      return *this;
    }

    tNVIC_ISER *NVIC::getISER(const size_t &nIndex)
    {
      tNVIC_ISER *pReturnValue = nullptr;
      //
      if(getBase())
	if(nIndex < this -> m_sISER.size())
	  pReturnValue = this -> m_sISER[ nIndex ];
      return pReturnValue;
    }

    std::array< tNVIC_ISER *, 8 > NVIC::getISERArray(void)
    {
      return this -> m_sISER;
    }

    tNVIC_ICER *NVIC::getICER(const size_t &nIndex)
    {
      tNVIC_ICER *pReturnValue = nullptr;
      //
      if(getBase())
	if(nIndex < this -> m_sICER.size())
	  pReturnValue = this -> m_sICER[ nIndex ];
      return pReturnValue;
    }

    std::array< tNVIC_ICER *, 8 > NVIC::getICERArray(void)
    {
      return this -> m_sICER;
    }

    tNVIC_ISPR *NVIC::getISPR(const size_t &nIndex)
    {
      tNVIC_ISPR *pReturnValue = nullptr;
      //
      if(getBase())
	if(nIndex < this -> m_sISPR.size())
	   pReturnValue = this -> m_sISPR[ nIndex ];
      return pReturnValue;
    }

    std::array< tNVIC_ISPR *, 8 > NVIC::getISPRArray(void)
    {
      return this -> m_sISPR;
    }

    tNVIC_IABR *NVIC::getIABR(const size_t &nIndex)
    {
      tNVIC_IABR *pReturnValue = nullptr;
      //
      if(getBase())
        if(nIndex < this -> m_sIABR.size())
          pReturnValue = this -> m_sIABR[ nIndex ];
      return pReturnValue;
    }

    std::array< tNVIC_IABR *, 8 > NVIC::getIABRArray(void)
    {
      return this -> m_sIABR;
    }

    tNVIC_IPR *NVIC::getIPR(const size_t &nIndex)
    {
      tNVIC_IPR *pReturnValue = nullptr;
      //
      if(getBase())
        if(nIndex < this -> m_sIPR.size())
          pReturnValue = this -> m_sIPR[ nIndex ];
      return pReturnValue;
    }

    std::array< tNVIC_IPR *, 60 > NVIC::getIPRArray(void)
    {
      return this -> m_sIPR;
    }

    tNVIC_STIR *NVIC::getSTIR(void)
    {
      tNVIC_STIR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pSTIR;
      }
      return pReturnValue;
    }

    void NVIC::init(SCB *pSCB = nullptr)
    {
      m_pSCB = pSCB;
    }

    void NVIC::setVectorTable(const uint32_t &nBase, const uint32_t &nOffset)
    {
      // Check the parameters
      assert_param(IS_NVIC_VECTTAB(VectTab));
      assert_param(IS_NVIC_OFFSET(Offset));
      if(getBase()) {
        if(m_pSCB) {
          this -> m_pSCB -> getVTOR() -> VTOR = (nBase | nOffset);
        }
      }
    }

    void NVIC::systemLPConfig(const uint8_t &LowPowerMode, const tFunctionalState &NewState)
    {
      // Check the parameters
      assert_param(IS_NVIC_LP(LowPowerMode));
      assert_param(IS_FUNCTIONAL_STATE(NewState));
      if(getBase()) {
        if(m_pSCB) {
          if(NewState != DISABLE)
            this -> m_pSCB -> getSCR() -> SLEEPDEEP = (LowPowerMode & 0x01);
          else
            this -> m_pSCB -> getSCR() -> SLEEPDEEP = (~LowPowerMode & 0x01);
        }
      }
    }

    void NVIC::systemReset(void)
    {
      tSCB_AIRCR tempSCB_AIRCR;
      //
      if(getBase()) {
        if(m_pSCB) {
          __DSB();
          tempSCB_AIRCR.VECTKEY = (uint32_t) 0x5fa;
          tempSCB_AIRCR.SYSRESETREQ = (uint32_t) 1;
          this -> m_pSCB -> getAIRCR() -> AIRCR = tempSCB_AIRCR.AIRCR;
          __DSB();
          while(1)
            ;
        }
      }
    }

    bool NVIC::setPriorityGrouping(const uint32_t &PriorityGroup)
    {
      bool bReturnValue = false;
      uint32_t PriorityGroupTmp = (PriorityGroup & (uint32_t) 0x07); // only values 0..7 are used
      tSCB_AIRCR tempSCB_AIRCR;
      //
      if(getBase()) {
        if(m_pSCB) {
          // read old register configuration
          tempSCB_AIRCR.VECTKEY = 0;
          tempSCB_AIRCR.PRIGROUP = 0;
          this -> m_pSCB -> getAIRCR() -> AIRCR = tempSCB_AIRCR.AIRCR;

          // Insert write key and priorty group
          tempSCB_AIRCR.VECTKEY = 0x5fa;
          tempSCB_AIRCR.PRIGROUP = PriorityGroupTmp;
          this -> m_pSCB -> getAIRCR() -> AIRCR = tempSCB_AIRCR.AIRCR;
          bReturnValue = true;
        }
      }
      return bReturnValue;
    }

    bool NVIC::getPriorityGrouping(uint32_t *pGrouping)
    {
      bool bReturnValue = false;
      //
      if(getBase())
        if(m_pSCB) {
          if(pGrouping) {
            *pGrouping = this -> m_pSCB -> getAIRCR() -> PRIGROUP;
            bReturnValue = true;
          }
        }
      return bReturnValue;
    }

    bool NVIC::enableIRQ(const tIRQn &sIRQ)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
        size_t nWord;
        tNVIC_ISER sTempISER;
        nWord = (size_t) (sIRQ >> 5);
        sTempISER.ISER = this -> m_sISER[ nWord ] -> ISER;
        sTempISER.ISER |= ((uint32_t) (1 << (sIRQ - (nWord << 5))));
        this -> m_sISER[ nWord ] -> ISER = sTempISER.ISER;
        bReturnValue = true;
      }
      return bReturnValue;
    }

    bool NVIC::disableIRQ(const tIRQn &sIRQ)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
        size_t nWord;
        tNVIC_ISER sTempISER;
        nWord = (size_t) (sIRQ >> 5);
        sTempISER.ISER = this -> m_sISER[ nWord ] -> ISER;
        sTempISER.ISER &= ~((uint32_t) (1 << (sIRQ - (nWord << 5))));
        this -> m_sISER[ nWord ] -> ISER = sTempISER.ISER;
        bReturnValue = true;
      }
      return bReturnValue;
    }

    bool NVIC::getPendingIRQ(const tIRQn &sIRQ, tFlagStatus *pPending)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
        if(pPending) {
          size_t nWord;
          tNVIC_ISPR sTempISPR;
          nWord = (size_t) (sIRQ >> 5);
          sTempISPR.ISPR = this -> m_sISPR[ nWord ] -> ISPR;
          *pPending = (tFlagStatus) ((sTempISPR.ISPR >> (1 << (sIRQ - (nWord << 5)))) & 0x01);
          bReturnValue = true;
        }
      }
      return bReturnValue;
    }

    bool NVIC::setPendingIRQ(const tIRQn &sIRQ)
    {
      bool bReturnValue;
      //
      if(getBase()) {
        size_t nWord;
        tNVIC_ISPR sTempISPR;
        nWord = (size_t) (sIRQ >> 5);
        sTempISPR.ISPR = this -> m_sISPR[ nWord ] -> ISPR;
        sTempISPR.ISPR |= ((uint32_t) (1 << (sIRQ - (nWord << 5))));
        this -> m_sISPR[ nWord ] -> ISPR = sTempISPR.ISPR;
        bReturnValue = true;
      }
      return bReturnValue;
    }

    bool NVIC::clearPendingIRQ(const tIRQn &sIRQ)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
        size_t nWord;
        tNVIC_ICPR sTempICPR;
        nWord = (size_t) (sIRQ >> 5);
        sTempICPR.ICPR = this -> m_sICPR[ nWord ] -> ICPR;
        sTempICPR.ICPR |= ((uint32_t) (1 << (sIRQ - (nWord << 5))));
        this -> m_sICPR[ nWord ] -> ICPR = sTempICPR.ICPR;
        bReturnValue = true;
      }
      return bReturnValue;
    }

    bool NVIC::getActive(const tIRQn &sIRQ, tFlagStatus *pActive)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
        if(pActive) {
          size_t nWord;
          tNVIC_IABR sTempIABR;
          nWord = (size_t) (sIRQ >> 5);
          sTempIABR.IABR = this -> m_sIABR[ nWord ] -> IABR;
          *pActive = (tFlagStatus) ((sTempIABR.IABR >> (1 << (sIRQ - (nWord << 5)))) & 0x01);
          bReturnValue = true;
        }
      }
      return bReturnValue;
    }

    bool NVIC::setPriority(const tIRQn &sIRQ, const uint8_t &nPriority)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
        if(this -> m_pSCB) {
          if((sIRQ < WWDG1_IRQn) && (sIRQ > HardFault_IRQn)) {
            uint32_t nWord;
            uint32_t nBit;
            tSCB_SHPR1 sTempSHPR1;
            tSCB_SHPR2 sTempSHPR2;
            tSCB_SHPR3 sTempSHPR3;
            // set Priority for Cortex-M7  System Interrupts
            nWord = ((sIRQ & 0x0f) >> 2);
            nBit = (((sIRQ & 0x0f) - (nWord << 2)) << 3) + (8 - __NVIC_PRIO_BITS);
            switch(nWord) {
            case 1:
              sTempSHPR1.SHPR1 = this -> m_pSCB -> getSHPR1() -> SHPR1;
              sTempSHPR1.SHPR1 &= ~((uint32_t) (0x0f << nBit));
              sTempSHPR1.SHPR1 |= (nPriority << nBit);
              this -> m_pSCB -> getSHPR1() -> SHPR1 = sTempSHPR1.SHPR1;
              break;

            case 2:
              sTempSHPR2.SHPR2 = this -> m_pSCB -> getSHPR2() -> SHPR2;
              sTempSHPR2.SHPR2 &= ~((uint32_t) (0x0f << nBit));
              sTempSHPR2.SHPR2 |= (nPriority << nBit);
              this -> m_pSCB -> getSHPR2() -> SHPR2 = sTempSHPR2.SHPR2;
              break;

            case 3:
              sTempSHPR3.SHPR3 = this -> m_pSCB -> getSHPR3() -> SHPR3;
              sTempSHPR3.SHPR3 &= ~((uint32_t) (0x0f << nBit));
              sTempSHPR3.SHPR3 |= (nPriority << nBit);
              this -> m_pSCB -> getSHPR3() -> SHPR3 = sTempSHPR3.SHPR3;
              break;
            }
          } else {
            tNVIC_IPR sTempIPR;
            size_t nPriorityWord;
            size_t nPriorityBit;
            nPriorityWord = (sIRQ >> 2);
            nPriorityBit = ((sIRQ - (nPriorityWord << 2)) << 3);
            sTempIPR.IPR = this -> m_sIPR[ nPriorityWord ] -> IPR;
            sTempIPR.IPR &= ~((uint32_t) (0x0f << (nPriorityBit + (8 - __NVIC_PRIO_BITS))));
            sTempIPR.IPR |= ((nPriority & 0x0f) << (nPriorityBit + (8 - __NVIC_PRIO_BITS)));
            this -> m_sIPR[ nPriorityWord ] -> IPR = sTempIPR.IPR;
          }
          bReturnValue = true;
        }
      }
      return bReturnValue;
    }

    bool NVIC::getPriority(const tIRQn &sIRQn, uint8_t *pPriority)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
        if(this -> m_pSCB) {
          if(pPriority) {
            if(sIRQn < 0) {
              switch(sIRQn) {
              case SysTick_IRQn:
                *pPriority = ((this -> m_pSCB -> getSHPR3() -> SYSTICK_PRI >> (8 - __NVIC_PRIO_BITS)) & 0x0f);
                break;

              case PendSV_IRQn:
                *pPriority = ((this -> m_pSCB -> getSHPR3() -> PENDSV_PRI >> (8 - __NVIC_PRIO_BITS)) & 0x0f);
                break;

              case DebugMonitor_IRQn:
                *pPriority = ((this -> m_pSCB -> getSHPR2() -> DEBUG_PRI >> (8 - __NVIC_PRIO_BITS)) & 0x0f);
                break;

              case SVCall_IRQn:
                *pPriority = ((this -> m_pSCB -> getSHPR2() -> SVCALL_PRI >> (8 - __NVIC_PRIO_BITS)) & 0x0f);
                break;

              case UsageFault_IRQn:
                *pPriority = ((this -> m_pSCB -> getSHPR1() -> USAGEFAULT_PRI >> (8 - __NVIC_PRIO_BITS)) & 0x0f);
                break;

              case BusFault_IRQn:
                *pPriority = ((this -> m_pSCB -> getSHPR1() -> BUSFAULT_PRI >> (8 - __NVIC_PRIO_BITS)) & 0x0f);
                break;

              case MemManage_IRQn:
                *pPriority = ((this -> m_pSCB -> getSHPR1() -> MEMMANAGE_PRI >> (8 - __NVIC_PRIO_BITS)) & 0x0f);
                break;

              default:
                ;
                break;
              }
            } else {
              tNVIC_IPR sTempIPR;
              size_t nPriorityWord;
              nPriorityWord = (sIRQn >> 2);
              sTempIPR.IPR = this -> m_sIPR[ nPriorityWord ] -> IPR;
              *pPriority = ((sTempIPR.IPR >> ((sIRQn - (nPriorityWord << 2)) + (8 - __NVIC_PRIO_BITS))) & 0x0f);
            }
            bReturnValue = true;
          }
        }
      }
      return bReturnValue;
    }

    uint32_t NVIC::encodePriority (const uint32_t &PriorityGroup, const uint32_t &PreemptPriority, const uint32_t &SubPriority)
    {
      uint32_t PriorityGroupTmp = (PriorityGroup & 0x07); // only values 0..7 are used
      uint32_t PreemptPriorityBits;
      uint32_t SubPriorityBits;
      //
      PreemptPriorityBits = ((7 - PriorityGroupTmp) > __NVIC_PRIO_BITS) ? __NVIC_PRIO_BITS : 7 - PriorityGroupTmp;
      SubPriorityBits = ((PriorityGroupTmp + __NVIC_PRIO_BITS) < 7) ? 0 : PriorityGroupTmp - 7 + __NVIC_PRIO_BITS;
      return (((PreemptPriority & ((1 << (PreemptPriorityBits)) - 1)) << SubPriorityBits) | ((SubPriority & ((1 << (SubPriorityBits    )) - 1))));
    }

    void NVIC::decodePriority (const uint32_t &Priority, const uint32_t &PriorityGroup, uint32_t *pPreemptPriority, uint32_t *pSubPriority)
    {
      uint32_t PriorityGroupTmp = (PriorityGroup & 0x07); // only values 0..7 are used
      uint32_t PreemptPriorityBits;
      uint32_t SubPriorityBits;
      //
      if(pPreemptPriority) {
        if(pSubPriority) {
          PreemptPriorityBits = ((7 - PriorityGroupTmp) > __NVIC_PRIO_BITS) ? __NVIC_PRIO_BITS : 7 - PriorityGroupTmp;
          SubPriorityBits = ((PriorityGroupTmp + __NVIC_PRIO_BITS) < 7) ? 0 : PriorityGroupTmp - 7 + __NVIC_PRIO_BITS;
          *pPreemptPriority = (Priority >> SubPriorityBits) & ((1 << (PreemptPriorityBits)) - 1);
          *pSubPriority = (Priority) & ((1 << (SubPriorityBits)) - 1);
        }
      }
    }

    //
    // SCB core peripheral.
    //

    SCB::SCB(const uint32_t &nBase)
    {
      if (nBase != 0)
        setBase(nBase);
      else
        setBase(SCB_BASE);
      if (getBase() != nullptr) {
	m_pACTLR = reinterpret_cast<tSCB_ACTLR *>((*this)[ SCB_ACTLR ]);
	m_pCPUID = reinterpret_cast<tSCB_CPUID *>((*this)[ SCB_CPUID ]);
	m_pICSR = reinterpret_cast<tSCB_ICSR *>((*this)[ SCB_ICSR ]);
	m_pVTOR = reinterpret_cast<tSCB_VTOR *>((*this)[ SCB_VTOR ]);
	m_pAIRCR = reinterpret_cast<tSCB_AIRCR *>((*this)[ SCB_AIRCR ]);
	m_pSCR = reinterpret_cast<tSCB_SCR *>((*this)[ SCB_SCR ]);
	m_pCCR = reinterpret_cast<tSCB_CCR *>((*this)[ SCB_CCR ]);
	m_pSHPR1 = reinterpret_cast<tSCB_SHPR1 *>((*this)[ SCB_SHPR1 ]);
	m_pSHPR2 = reinterpret_cast<tSCB_SHPR2 *>((*this)[ SCB_SHPR2 ]);
	m_pSHPR3 = reinterpret_cast<tSCB_SHPR3 *>((*this)[ SCB_SHPR3 ]);
	m_pSHCSR = reinterpret_cast<tSCB_SHCSR *>((*this)[ SCB_SHCSR ]);
	m_pCFSR = reinterpret_cast<tSCB_CFSR *>((*this)[ SCB_CFSR ]);
	m_pHFSR = reinterpret_cast<tSCB_HFSR *>((*this)[ SCB_HFSR ]);
	m_pMMFAR = reinterpret_cast<tSCB_MMFAR *>((*this)[ SCB_MMFAR ]);
	m_pBFAR = reinterpret_cast<tSCB_BFAR *>((*this)[ SCB_BFAR ]);
	m_pAFSR = reinterpret_cast<tSCB_AFSR *>((*this)[ SCB_AFSR ]);
      } else {
	m_pACTLR = nullptr;
	m_pCPUID = nullptr;
	m_pICSR = nullptr;
	m_pVTOR = nullptr;
	m_pAIRCR = nullptr;
	m_pSCR = nullptr;
	m_pCCR = nullptr;
	m_pSHPR1 = nullptr;
	m_pSHPR2 = nullptr;
	m_pSHPR3 = nullptr;
	m_pSHCSR = nullptr;
	m_pCFSR = nullptr;
	m_pHFSR = nullptr;
	m_pMMFAR = nullptr;
	m_pBFAR = nullptr;
	m_pAFSR = nullptr;
      }
    }

    SCB::SCB(const SCB &a)
    {
      *this = a;
    }

    SCB::~SCB()
    {
    }

    SCB &SCB::operator=(const SCB& sSCB)
    {
      this -> m_pACTLR = sSCB.m_pACTLR;
      this -> m_pCPUID = sSCB.m_pCPUID;
      this -> m_pICSR = sSCB.m_pICSR;
      this -> m_pVTOR = sSCB.m_pVTOR;
      this -> m_pAIRCR = sSCB.m_pAIRCR;
      this -> m_pSCR = sSCB.m_pSCR;
      this -> m_pCCR = sSCB.m_pCCR;
      this -> m_pSHPR1 = sSCB.m_pSHPR1;
      this -> m_pSHPR2 = sSCB.m_pSHPR2;
      this -> m_pSHPR3 = sSCB.m_pSHPR3;
      this -> m_pSHCSR = sSCB.m_pSHCSR;
      this -> m_pCFSR = sSCB.m_pCFSR;
      this -> m_pHFSR = sSCB.m_pHFSR;
      this -> m_pMMFAR = sSCB.m_pMMFAR;
      this -> m_pBFAR = sSCB.m_pBFAR;
      this -> m_pAFSR = sSCB.m_pAFSR;
      return *this;
    }

    tSCB_ACTLR *SCB::getACTLR(void)
    {
      tSCB_ACTLR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pACTLR;
      }
      return pReturnValue;
    }

    tSCB_CPUID *SCB::getCPUID(void)
    {
      tSCB_CPUID *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pCPUID;
      }
      return pReturnValue;
    }

    tSCB_ICSR *SCB::getICSR(void)
    {
      tSCB_ICSR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pICSR;
      }
      return pReturnValue;
    }

    tSCB_VTOR *SCB::getVTOR(void)
    {
      tSCB_VTOR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pVTOR;
      }
      return pReturnValue;
    }

    tSCB_AIRCR *SCB::getAIRCR(void)
    {
      tSCB_AIRCR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pAIRCR;
      }
      return pReturnValue;
    }

    tSCB_SCR *SCB::getSCR(void)
    {
      tSCB_SCR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pSCR;
      }
      return pReturnValue;
    }

    tSCB_CCR *SCB::getCCR(void)
    {
      tSCB_CCR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pCCR;
      }
      return pReturnValue;
    }

    tSCB_SHPR1 *SCB::getSHPR1(void)
    {
      tSCB_SHPR1 *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pSHPR1;
      }
      return pReturnValue;
    }

    tSCB_SHPR2 *SCB::getSHPR2(void)
    {
      tSCB_SHPR2 *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pSHPR2;
      }
      return pReturnValue;
    }

    tSCB_SHPR3 *SCB::getSHPR3(void)
    {
      tSCB_SHPR3 *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pSHPR3;
      }
      return pReturnValue;
    }

    tSCB_SHCSR *SCB::getSHCSR(void)
    {
      tSCB_SHCSR *pReturnValue = nullptr;
      //
      if (getBase()) {
        pReturnValue = this -> m_pSHCSR;
      }
      return pReturnValue;
    }

    tSCB_CFSR *SCB::getCFSR(void)
    {
      tSCB_CFSR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pCFSR;
      }
      return pReturnValue;
    }

    bool SCB::getMMFSR(tSCB_MMFSR &sMMFSR)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
        sMMFSR.MMFSR = this -> m_pCFSR -> MMFSR.MMFSR;
        bReturnValue = true;
      }
      return bReturnValue;
    }

    bool SCB::getBFSR(tSCB_BFSR &sBFSR)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
        sBFSR.BFSR = this -> m_pCFSR -> BFSR.BFSR;
        bReturnValue = true;
      }
      return bReturnValue;
    }

    bool SCB::getUFSR(tSCB_UFSR &sUFSR)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
        sUFSR.UFSR = this -> m_pCFSR -> UFSR.UFSR;
        bReturnValue = true;
      }
      return bReturnValue;
    }

    tSCB_HFSR *SCB::getHFSR(void)
    {
      tSCB_HFSR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pHFSR;
      }
      return pReturnValue;
    }

    tSCB_MMFAR *SCB::getMMFAR(void)
    {
      tSCB_MMFAR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pMMFAR;
      }
      return pReturnValue;
    }

    tSCB_BFAR *SCB::getBFAR(void)
    {
      tSCB_BFAR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pBFAR;
      }
      return pReturnValue;
    }

    tSCB_AFSR *SCB::getAFSR(void)
    {
      tSCB_AFSR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pAFSR;
      }
      return pReturnValue;
    }


    void SCB::enableSystemException(const int &IRQn)
    {
      if(getBase()) {
        this -> m_pSHCSR -> SHCSR |= (uint32_t) (1 << ((IRQn & 0x0f) - 4));
      }
    }

    void SCB::disableSystemException(const int &IRQn)
    {
      if(getBase()) {
        this -> m_pSHCSR -> SHCSR &= ~((uint32_t) (1 << ((IRQn & 0x0f) - 4)));
      }
    }

    //
    // System timer core peripheral (SYSTICK).
    //

    SYSTICK::SYSTICK(const uint32_t &nBase)
    {
      if (nBase != 0)
        setBase(nBase);
      else
        setBase(SYSTICK_BASE);
      if (getBase()) {
	this -> m_pCSR = reinterpret_cast<tSYST_CSR *>((*this)[ SYST_CSR ]);
	this -> m_pRVR = reinterpret_cast<tSYST_RVR *>((*this)[ SYST_RVR ]);
	this -> m_pCVR = reinterpret_cast<tSYST_CVR *>((*this)[ SYST_CVR ]);
	this -> m_pCALIB = reinterpret_cast<tSYST_CALIB *>((*this)[ SYST_CALIB ]);
      } else {
	this -> m_pCSR = nullptr;
	this -> m_pRVR = nullptr;
	this -> m_pCVR = nullptr;
	this -> m_pCALIB = nullptr;
      }
    }

    SYSTICK::SYSTICK(const SYSTICK &a)
    {
      *this = a;
    }

    SYSTICK::~SYSTICK()
    {
    }

    SYSTICK &SYSTICK::operator=(const SYSTICK &sSYSTICK)
    {
      this -> m_pCSR = sSYSTICK.m_pCSR;
      this -> m_pRVR = sSYSTICK.m_pRVR;
      this -> m_pCVR = sSYSTICK.m_pCVR;
      this -> m_pCALIB = sSYSTICK.m_pCALIB;
      return *this;
    }

    tSYST_CSR *SYSTICK::getCSR(void)
    {
      tSYST_CSR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pCSR;
      }
      return pReturnValue;
    }

    tSYST_RVR *SYSTICK::getRVR(void)
    {
      tSYST_RVR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pRVR;
      }
      return pReturnValue;
    }

    tSYST_CVR *SYSTICK::getCVR(void)
    {
      tSYST_CVR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pCVR;
      }
      return pReturnValue;
    }

    tSYST_CALIB *SYSTICK::getCALIB(void)
    {
      tSYST_CALIB *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pCALIB;
      }
      return pReturnValue;
    }

    bool SYSTICK::enable(void)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
        this -> m_pCSR -> CSR |= 1;
        bReturnValue = true;
      }
      return bReturnValue;
    }

    bool SYSTICK::disable(void)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
        this -> m_pCSR -> CSR &= ~((uint32_t) 0x01);
        bReturnValue = true;
      }
      return bReturnValue;
    }

    bool SYSTICK::reload(const uint32_t &nTicks)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
        if(nTicks <= 0x00ffffff) {
          this -> m_pCSR -> CSR &= ~((uint32_t) 0x01);
          this -> m_pRVR -> RVR = nTicks - 1;
          this -> m_pCVR -> CVR = 1;
          bReturnValue = true;
        }
      }
      return bReturnValue;
    }

    bool SYSTICK::enableInterrupt(void)
    {
      bool bReturnValue = false;
      //
      if(getBase()) {
        this -> m_pCSR -> CSR |= (uint32_t) (1 << 1);
        bReturnValue = true;
      }
      return bReturnValue;
    }

    bool SYSTICK::setClockSourceConfig(const tSYSTICKClockSources &sSource)
    {
      bool bReturnValue = false;
      /* Check the parameters */
      assert_param(IS_SYSTICK_CLK_SOURCE(sSource));
      if(getBase()) {
        CORE::tSYST_CSR sTempCSR;
        sTempCSR.CSR = this -> m_pCSR -> CSR;
        sTempCSR.CLKSOURCE = (uint32_t) sSource;
        this -> m_pCSR -> CSR = sTempCSR.CSR;
        bReturnValue = true;
      }
      return bReturnValue;
    }

    uint32_t SYSTICK::getClockSourceConfig(void)
    {
      uint32_t nReturnValue = 0;
      //
      if(getBase()) {
        nReturnValue = this -> m_pCSR -> CLKSOURCE;
      }
      return nReturnValue;
    }

    //
    // CPU features.
    //

    CPU::CPU(const uint32_t &nBase)
    {
      if (nBase != 0)
        setBase(nBase);
      else
        setBase(CPU_BASE);
      if(getBase()) {
	this -> m_pCLIDR = reinterpret_cast<tCPU_CLIDR *>((*this)[ CPU_CLIDR ]);
	this -> m_pCTR = reinterpret_cast<tCPU_CTR *>((*this)[ CPU_CTR ]);
	this -> m_pCCSIDR = reinterpret_cast<tCPU_CCSIDR *>((*this)[ CPU_CCSIDR ]);
	this -> m_pCSSELR = reinterpret_cast<tCPU_CSSELR *>((*this)[ CPU_CSSELR ]);
      } else {
	this -> m_pCLIDR = nullptr;
	this -> m_pCTR = nullptr;
	this -> m_pCCSIDR = nullptr;
	this -> m_pCSSELR = nullptr;
      }
    }

    CPU::CPU(const CPU &c)
    {
      *this = c;
    }

    CPU::~CPU()
    {
    }

    CPU &CPU::operator=(const CPU &sCPU)
    {
      this -> m_pCLIDR = sCPU.m_pCLIDR;
      this -> m_pCTR = sCPU.m_pCTR;
      this -> m_pCCSIDR = sCPU.m_pCCSIDR;
      this -> m_pCSSELR = sCPU.m_pCSSELR;
      return *this;
    }

    tCPU_CLIDR *CPU::getCLIDR(void)
    {
      tCPU_CLIDR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pCLIDR;
      }
      return pReturnValue;
    }

    tCPU_CTR *CPU::getCTR(void)
    {
      tCPU_CTR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pCTR;
      }
      return pReturnValue;
    }

    tCPU_CCSIDR *CPU::getCCSIDR(void)
    {
      tCPU_CCSIDR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pCCSIDR;
      }
      return pReturnValue;
    }

    tCPU_CSSELR *CPU::getCSSELR(void)
    {
      tCPU_CSSELR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pCSSELR;
      }
      return pReturnValue;
    }

    //
    // MPU core peripheral.
    //

    MPU::MPU(const uint32_t &nBase)
    {
      if(nBase != 0)
        setBase(nBase);
      else
        setBase(MPU_BASE);
      if(getBase()) {
	size_t j;
	this -> m_pTYPE = reinterpret_cast<tMPU_TYPE *>((*this)[ MPU_TYPE ]);
	this -> m_pCTRL = reinterpret_cast<tMPU_CTRL *>((*this)[ MPU_CTRL ]);
	this -> m_pRNR = reinterpret_cast<tMPU_RNR *>((*this)[ MPU_RNR ]);
	j = 0;
	for (int32_t i = MPU_RBAR; i <= MPU_RBAR_A3; i += 8)
	  this -> m_sRBAR[ j++ ] = reinterpret_cast< tMPU_RBAR * >((*this)[ i ]);
	j = 0;
	for (int32_t i = MPU_RASR; i <= MPU_RASR_A3; i += 8)
	  this -> m_sRASR[ j++ ] = reinterpret_cast< tMPU_RASR * >((*this)[ i ]);
      } else {
	this -> m_pTYPE = nullptr;
	this -> m_pCTRL = nullptr;
	this -> m_pRNR = nullptr;
	for(auto p = this -> m_sRBAR.begin(); p != this -> m_sRBAR.end(); p++)
	  (*p) = nullptr;
	for(auto p = this -> m_sRASR.begin(); p != this -> m_sRASR.end(); p++)
	  (*p) = nullptr;
      }
    }

    MPU::MPU(const MPU &a)
    {
      *this = a;
    }

    MPU::~MPU()
    {
    }

    MPU &MPU::operator=(const MPU &sMPU)
    {
      this -> m_pTYPE = sMPU.m_pTYPE;
      this -> m_pCTRL = sMPU.m_pCTRL;
      this -> m_pRNR = sMPU.m_pRNR;
      std::copy(std::begin(sMPU.m_sRBAR), std::end(sMPU.m_sRBAR), std::begin(this -> m_sRBAR));
      std::copy(std::begin(sMPU.m_sRASR), std::end(sMPU.m_sRASR), std::begin(this -> m_sRASR));
      return *this;
    }

    tMPU_TYPE *MPU::getTYPE(void)
    {
      tMPU_TYPE *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pTYPE;
      }
      return pReturnValue;
    }

    tMPU_CTRL *MPU::getCTRL(void)
    {
      tMPU_CTRL *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pCTRL;
      }
      return pReturnValue;
    }

    tMPU_RNR *MPU::getRNR(void)
    {
      tMPU_RNR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pRNR;
      }
      return pReturnValue;
    }

    tMPU_RBAR *MPU::getRBAR(const size_t &nIndex)
    {
      tMPU_RBAR *pReturnValue = nullptr;
      //
      if(getBase())
        if(nIndex < this -> m_sRBAR.size())
          pReturnValue = this -> m_sRBAR[ nIndex ];
      return pReturnValue;
    }

    std::array< tMPU_RBAR *, 4 > MPU::getRBARArray(void)
    {
      return this -> m_sRBAR;
    }

    tMPU_RASR *MPU::getRASR(const size_t &nIndex)
    {
      tMPU_RASR *pReturnValue = nullptr;
      //
      if(getBase())
        if(nIndex < this -> m_sRASR.size())
          pReturnValue = this -> m_sRASR[ nIndex ];
      return pReturnValue;
    }

    std::array< tMPU_RASR *, 4 > MPU::getRASRArray(void)
    {
      return this -> m_sRASR;
    }

    bool MPU::enable(void)
    {
      bool bReturnValue = false;
      tMPU_CTRL sCTRL;
      //
      if(getBase()) {
        sCTRL.CTRL = this -> m_pCTRL -> CTRL;
        sCTRL.ENABLE = 1;
        this -> m_pCTRL -> CTRL = sCTRL.CTRL;
        bReturnValue = true;
      }
      return bReturnValue;
    }

    bool MPU::disable(void)
    {
      bool bReturnValue = false;
      tMPU_CTRL sCTRL;
      //
      if(getBase()) {
        sCTRL.CTRL = m_pCTRL -> CTRL;
        sCTRL.ENABLE = 0;
        this -> m_pCTRL -> CTRL = sCTRL.CTRL;
        bReturnValue = true;
      }
      return bReturnValue;
    }

    bool MPU::getDataRegions(uint8_t &sData)
    {
      bool bReturnValue = false;
      tMPU_TYPE sTYPE;
      //
      if(getBase()) {
        sTYPE.TYPE = this -> m_pTYPE -> TYPE;
        sData = sTYPE.DREGION;
        bReturnValue = true;
      }
      return bReturnValue;
    }

    bool MPU::getInstructionRegions(uint8_t &sData)
    {
      bool bReturnValue = false;
      tMPU_TYPE sTYPE;
      //
      if(getBase()) {
        sTYPE.TYPE = this -> m_pTYPE -> TYPE;
        sData = sTYPE.IREGION;
        bReturnValue = true;
      }
      return bReturnValue;
    }

    bool MPU::getRegionsMode(tRegionModes &sMode)
    {
      bool bReturnValue = false;
      tMPU_TYPE sTYPE;
      //
      if(getBase()) {
        sTYPE.TYPE = this -> m_pTYPE -> TYPE;
        sMode = (tRegionModes) sTYPE.SEPARATE;
        bReturnValue = true;
      }
      return bReturnValue;
    }

    //
    // FPU core peripheral.
    //

    FPU::FPU(const uint32_t &nBase)
    {
      if (nBase != 0)
        setBase(nBase);
      else
        setBase(FPU_BASE);
      if (getBase()) {
	this -> m_pCPACR = reinterpret_cast<tFPU_CPACR *>((*this)[ FPU_CPACR ]);
	this -> m_pFPCCR = reinterpret_cast<tFPU_FPCCR *>((*this)[ FPU_FPCCR ]);
	this -> m_pFPCAR = reinterpret_cast<tFPU_FPCAR *>((*this)[ FPU_FPCAR ]);
	this -> m_pFPDSCR = reinterpret_cast<tFPU_FPDSCR *>((*this)[ FPU_FPDSCR ]);
      } else {
	this -> m_pCPACR = nullptr;
	this -> m_pFPCCR = nullptr;
	this -> m_pFPCAR = nullptr;
	this -> m_pFPDSCR = nullptr;
      }
    }

    FPU::FPU(const FPU &a)
    {
      *this = a;
    }

    FPU::~FPU()
    {
    }

    FPU &FPU::operator=(const FPU &sFPU)
    {
      this -> m_pCPACR = sFPU.m_pCPACR;
      this -> m_pFPCCR = sFPU.m_pFPCCR;
      this -> m_pFPCAR = sFPU.m_pFPCAR;
      //this -> m_sFPSCR = sFPU.m_sFPSCR;
      this -> m_pFPDSCR = sFPU.m_pFPDSCR;
      return *this;
    }

    tFPU_CPACR *FPU::getCPACR(void)
    {
      tFPU_CPACR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pCPACR;
      }
      return pReturnValue;
    }

    tFPU_FPCCR *FPU::getFPCCR(void)
    {
      tFPU_FPCCR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pFPCCR;
      }
      return pReturnValue;
    }

    tFPU_FPCAR *FPU::getFPCAR(void)
    {
      tFPU_FPCAR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pFPCAR;
      }
      return pReturnValue;
    }

    tFPU_FPDSCR *FPU::getFPDSCR(void)
    {
      tFPU_FPDSCR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pFPDSCR;
      }
      return pReturnValue;
    }

    tFPU_FPSCR *FPU::getFPSCR(void)
    {
      tFPU_FPSCR *pReturnValue = nullptr;
      //
      if(getBase()) {
        this -> m_sFPSCR.FPSCR = __get_FPSCR();
        pReturnValue = &this -> m_sFPSCR;
      }
      return pReturnValue;
    }

    void FPU::enable(void)
    {
      if(getBase()) {
        this -> m_pCPACR -> CPACR |= (0x0f << 20);
        __DSB();
        __ISB();
      }
    }

    void FPU::disable(void)
    {
      if(getBase()) {
        __DSB();
        __ISB();
        this -> m_pCPACR -> CPACR &= ~(0x0f << 20);
      }
    }

    uint32_t FPU::getCoprocessorsMode(const uint32_t &coprocessor)
    {
      uint32_t returnvalue = 0;
      //
      assert_param(IS_FPU_COPROCESSOR_NUMBER(coprocessor));
      if(getBase()) {
        switch(coprocessor) {
        case FPU_COPROCESSOR_0:
          returnvalue = this -> m_pCPACR -> CP10;
          break;

        case FPU_COPROCESSOR_1:
          returnvalue = this -> m_pCPACR -> CP11;
          break;

        case FPU_COPROCESSORS_BOTH:
          returnvalue = this -> m_pCPACR -> CP10;
          returnvalue |= (this -> m_pCPACR -> CP11 << 2);
          break;
        }
      }
      return returnvalue;
    }

    void FPU::setCoprocessorsMode(const uint32_t &coprocessor, const uint32_t &mode)
    {
      uint32_t tempMode = mode;
      //
      assert_param(IS_FPU_COPROCESSOR_NUMBER(coprocessor));
      assert_param(IS_FPU_COPROCESSOR_ACCESS_FLAG(tempMode));
      if(getBase()) {
        switch(coprocessor) {
        case FPU_COPROCESSOR_0:
          this -> m_pCPACR -> CP10 = tempMode;
          break;

        case FPU_COPROCESSOR_1:
          this -> m_pCPACR -> CP11 = tempMode;
          break;

        case FPU_COPROCESSORS_BOTH:
          tempMode &= 0x03;
          this -> m_pCPACR -> CP10 = tempMode;
          this -> m_pCPACR -> CP11 = tempMode;
          break;
        }
      }
    }

    //
    // Cache maintenance core device.
    //

    CACHE::CACHE(const uint32_t &nBase = 0)
    {
      if (nBase != 0)
	setBase(nBase);
      else
	setBase(CACHE_BASE);
      if(getBase()) {
	this -> m_pICIALLU = reinterpret_cast<tCACHE_ICIALLU *>((*this)[ CACHE_ICIALLU ]);
	this -> m_pICIMVAU = reinterpret_cast<tCACHE_ICIMVAU *>((*this)[ CACHE_ICIMVAU ]);
	this -> m_pDCIMVAC = reinterpret_cast<tCACHE_DCIMVAC *>((*this)[ CACHE_DCIMVAC ]);
	this -> m_pDCISW = reinterpret_cast<tCACHE_DCISW *>((*this)[ CACHE_DCISW ]);
	this -> m_pDCCMVAU = reinterpret_cast<tCACHE_DCCMVAU *>((*this)[ CACHE_DCCMVAU ]);
	this -> m_pDCCMVAC = reinterpret_cast<tCACHE_DCCMVAC *>((*this)[ CACHE_DCCMVAC ]);
	this -> m_pDCCSW = reinterpret_cast<tCACHE_DCCSW *>((*this)[ CACHE_DCCSW ]);
	this -> m_pDCCIMVAC = reinterpret_cast<tCACHE_DCCIMVAC *>((*this)[ CACHE_DCCIMVAC ]);
	this -> m_pDCCISW = reinterpret_cast<tCACHE_DCCISW *>((*this)[ CACHE_DCCISW ]);
	this -> m_pBPIALL = reinterpret_cast<tCACHE_BPIALL *>((*this)[ CACHE_BPIALL ]);
      } else {
	this -> m_pICIALLU = nullptr;
	this -> m_pICIMVAU = nullptr;
	this -> m_pDCIMVAC = nullptr;
	this -> m_pDCISW = nullptr;
	this -> m_pDCCMVAU = nullptr;
	this -> m_pDCCMVAC = nullptr;
	this -> m_pDCCSW = nullptr;
	this -> m_pDCCIMVAC = nullptr;
	this -> m_pDCCISW = nullptr;
	this -> m_pBPIALL = nullptr;
      }
    }

    CACHE::~CACHE()
    {
    }

    CACHE &CACHE::operator=(const CACHE &sCACHE)
    {
      this -> m_pICIALLU = sCACHE.m_pICIALLU;
      this -> m_pICIMVAU = sCACHE.m_pICIMVAU;
      this -> m_pDCIMVAC = sCACHE.m_pDCIMVAC;
      this -> m_pDCISW = sCACHE.m_pDCISW;
      this -> m_pDCCMVAU = sCACHE.m_pDCCMVAU;
      this -> m_pDCCMVAC = sCACHE.m_pDCCMVAC;
      this -> m_pDCCSW = sCACHE.m_pDCCSW;
      this -> m_pDCCIMVAC = sCACHE.m_pDCCIMVAC;
      this -> m_pDCCISW = sCACHE.m_pDCCISW;
      this -> m_pBPIALL = sCACHE.m_pBPIALL;
      return *this;
    }

    tCACHE_ICIALLU *CACHE::getICIALLU(void)
    {
      tCACHE_ICIALLU *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pICIALLU;
      }
      return pReturnValue;
    }

    tCACHE_ICIMVAU *CACHE::getICIMVAU(void)
    {
      tCACHE_ICIMVAU *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pICIMVAU;
      }
      return pReturnValue;
    }

    tCACHE_DCIMVAC *CACHE::getDCIMVAC(void)
    {
      tCACHE_DCIMVAC *pReturnValue = nullptr;
      //
      if(getBase()) {
	  pReturnValue = this -> m_pDCIMVAC;
      }
      return pReturnValue;
    }

    tCACHE_DCISW *CACHE::getDCISW(void)
    {
      tCACHE_DCISW *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pDCISW;
      }
      return pReturnValue;
    }

    tCACHE_DCCMVAU *CACHE::getDCCMVAU(void)
    {
      tCACHE_DCCMVAU *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pDCCMVAU;
      }
      return pReturnValue;
    }

    tCACHE_DCCMVAC *CACHE::getDCCMVAC(void)
    {
      tCACHE_DCCMVAC *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pDCCMVAC;
      }
      return pReturnValue;
    }

    tCACHE_DCCSW *CACHE::getDCCSW(void)
    {
      tCACHE_DCCSW *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pDCCSW;
      }
      return pReturnValue;
    }

    tCACHE_DCCIMVAC *CACHE::getDCCIMVAC(void)
    {
      tCACHE_DCCIMVAC *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pDCCIMVAC;
      }
      return pReturnValue;
    }

    tCACHE_DCCISW *CACHE::getDCCISW(void)
    {
      tCACHE_DCCISW *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pDCCISW;
      }
      return pReturnValue;
    }

    tCACHE_BPIALL *CACHE::getBPIALL(void)
    {
      tCACHE_BPIALL *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pBPIALL;
      }
      return pReturnValue;
    }

    //
    // Access control core device.
    //

    ACCESS::ACCESS(const uint32_t &nBase)
    {
      if(nBase != 0)
	setBase(nBase);
      else
	setBase(ACCESS_BASE);
      if(getBase()) {
	this -> m_pITCMCR = reinterpret_cast<tACCESS_ITCMCR *>((*this)[ ACCESS_ITCMCR ]);
	this -> m_pDTCMCR = reinterpret_cast<tACCESS_DTCMCR *>((*this)[ ACCESS_DTCMCR ]);
	this -> m_pAHBPCR = reinterpret_cast<tACCESS_AHBPCR *>((*this)[ ACCESS_AHBPCR ]);
	this -> m_pCACR = reinterpret_cast<tACCESS_CACR *>((*this)[ ACCESS_CACR ]);
	this -> m_pAHBSCR = reinterpret_cast<tACCESS_AHBSCR *>((*this)[ ACCESS_AHBSCR ]);
	this -> m_pABFSR = reinterpret_cast<tACCESS_ABFSR *>((*this)[ ACCESS_ABFSR ]);
      } else {
	this -> m_pITCMCR = nullptr;
	this -> m_pDTCMCR = nullptr;
	this -> m_pAHBPCR = nullptr;
	this -> m_pCACR = nullptr;
	this -> m_pAHBSCR = nullptr;
	this -> m_pABFSR = nullptr;
      }
    }

    ACCESS::ACCESS(const ACCESS &sACCESS)
    {
      *this = sACCESS;
    }

    ACCESS::~ACCESS()
    {
    }

    ACCESS &ACCESS::operator=(const ACCESS &sACCESS)
    {
      this -> m_pITCMCR = sACCESS.m_pITCMCR;
      this -> m_pDTCMCR = sACCESS.m_pDTCMCR;
      this -> m_pAHBPCR = sACCESS.m_pAHBPCR;
      this -> m_pCACR = sACCESS.m_pCACR;
      this -> m_pAHBSCR = sACCESS.m_pAHBSCR;
      this -> m_pABFSR = sACCESS.m_pABFSR;
      return *this;
    }

    tACCESS_ITCMCR *ACCESS::getITCMCR(void)
    {
      tACCESS_ITCMCR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pITCMCR;
      }
      return pReturnValue;
    }

    tACCESS_DTCMCR *ACCESS::getDTCMR(void)
    {
      tACCESS_DTCMCR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pDTCMCR;
      }
      return pReturnValue;
    }

    tACCESS_AHBPCR *ACCESS::getAHBPCR(void)
    {
      tACCESS_AHBPCR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pAHBPCR;
      }
      return pReturnValue;
    }

    tACCESS_CACR *ACCESS::getCACR(void)
    {
      tACCESS_CACR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pCACR;
      }
      return pReturnValue;
    }

    tACCESS_AHBSCR *ACCESS::getAHBSCR(void)
    {
      tACCESS_AHBSCR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pAHBSCR;
      }
      return pReturnValue;
    }

    tACCESS_ABFSR *ACCESS::getABFSR(void)
    {
      tACCESS_ABFSR *pReturnValue = nullptr;
      //
      if(getBase()) {
        pReturnValue = this -> m_pABFSR;
      }
      return pReturnValue;
    }

  }

#ifdef __cplusplus
}
#endif

// end of core_cm7.cpp file.
