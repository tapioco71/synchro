//-*- mode: c++; indent-tabs-mode: nil; coding: utf-8; show-trailing-whitespace: t -*-
// stm32f7xx_usart.hpp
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

#ifndef __STM32F7XX_USART_HPP
#define __STM32F7XX_USART_HPP

#include <cstdint>
#include <cinttypes>

#include "utilities.hpp"
#include "queue.hpp"
#include "error.hpp"
#include "stm32f7xx.hpp"
#include "core_cm4.hpp"
#include "stm32f7xx_it.hpp"
#include "stm32f7xx_rcc.hpp"

#define USART1_BASE ((uint32_t) (APB2BUS_BASE + 0x1000))
#define USART6_BASE ((uint32_t) (APB2BUS_BASE + 0x1400))

/* Exported constants --------------------------------------------------------*/

#ifdef __cplusplus
extern "C" {
#endif

  namespace USART {

    //
    // USART Peripheral.
    //

    enum tagUSARTRegistersOffsets {
      USART_SR = 0x000,
      USART_DR = 0x004,
      USART_BRR = 0x008,
      USART_CR1 = 0x00c,
      USART_CR2 = 0x010,
      USART_CR3 = 0x014,
      USART_GTPR = 0x018
    };

    union tagUSART_SR {
      __IO uint32_t SR;
      __IO struct {
        uint32_t PE : 1;
        uint32_t FE : 1;
        uint32_t NF : 1;
        uint32_t ORE : 1;
        uint32_t IDLE : 1;
        uint32_t RXNE : 1;
        uint32_t TC : 1;
        uint32_t TXE : 1;
        uint32_t LBD : 1;
        uint32_t CTS : 1;
        uint32_t : 22;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagUSART_SR tUSART_SR;

    // OTG FS class
    class USART : public device {
    public:
      USART(const uint32_t &base = 0)
      {
        if (base != 0)
          setBase(base);
        else
          setBase(USART_BASE);
        this -> m_pRCC = nullptr;
        this -> m_pSCB = nullptr;
      }

      ~USART()
      {
      }

    public:
      PWR &operator=(const USART &a)
      {
        this -> m_pRCC = a.m_pRCC;
        this -> m_pSCB = a.m_pSCB;
        return *this;
      }

    private:
      CORE::SCB *m_pSCB;
      RCC::RCC *m_pRCC;

    public:

      // Function used to set the PWR configuration to the enable state
      void init(RCC::RCC *, CORE::SCB *);

      // Function used to set the PWR configuration to the default reset state
      void deInit(void);

    };

  }

#ifdef __cplusplus
}
#endif

#endif // __STM32F7XX_USART_HPP

// end of stm32f7xx_usart.hpp file.
