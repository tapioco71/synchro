//-*- mode: c++-mode; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// stm32h7xx_axi.hpp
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

#ifndef __STM32H7XX_AXI_HPP
#define __STM32H7XX_AXI_HPP

#include <cstdint>
#include <cinttypes>
#include <ctime>
#include <algorithm>
#include <list>
#include <array>
#include <iterator>

#include "utilities.hpp"
#include "queue.hpp"
#include "error.hpp"
#include "stm32h7xx.hpp"
#include "core_cm7.hpp"
#include "stm32h7xx_it.hpp"

#define GVP_BASE ((uint32_t) (AHB3BUS_BASE + 0x00000000))
#define AXI_BASE GVP_BASE

#ifdef __cplusplus
extern "C" {
#endif

  namespace AXI {

    enum tagRegistersOffsets {
      AXI_PERIPH_ID_4 = 0x01fd0,
      AXI_PERIPH_ID_0 = 0x01fe0,
      AXI_PERIPH_ID_1 = 0x01fe4,
      AXI_PERIPH_ID_2 = 0x01fe8,
      AXI_PERIPH_ID_3 = 0x01fec,
      AXI_COMP_ID_0 = 0x01ff0,
      AXI_COMP_ID_1 = 0x01ff4,
      AXI_COMP_ID_2 = 0x01ff8,
      AXI_COMP_ID_3 = 0x01ffc,
      AXI_TARG1_FN_MOD = 0x01108,
      AXI_TARG1_FN_MOD_ISS_BM = 0x02008,
      AXI_TARG1_FN_MOD2 = 0x02024,
      AXI_TARG1_FN_MOD_LB = 0x0202c,
      AXI_TARG2_FN_MOD_ISS_BM = 0x03008,
      AXI_TARG2_FN_MOD2 = 0x03024,
      AXI_TARG2_FN_MOD_LB = 0x0302c,
      AXI_TARG2_FN_MOD = 0x03108,
      AXI_TARG3_FN_MOD_ISS_BM = 0x04008,
      AXI_TARG4_FN_MOD_ISS_BM = 0x05008,
      AXI_TARG5_FN_MOD_ISS_BM = 0x06008,
      AXI_TARG6_FN_MOD_ISS_BM = 0x07008,
      AXI_TARG7_FN_MOD_ISS_BM = 0x08008,
      AXI_TARG7_FN_MOD2 = 0x08024,
      AXI_TARG7_FN_MOD = 0x08108,
      AXI_TARG8_FN_MOD_ISS_BM = 0x09008,
      AXI_TARG8_FN_MOD2 = 0x09024,
      AXI_TARG8_FN_MOD = 0x09108,
      AXI_INI1_FN_MOD2 = 0x42024,
      AXI_INI1_FN_MOD_AHB = 0x42028,
      AXI_INI1_READ_QOS = 0x42100,
      AXI_INI1_WRITE_QOS = 0x42104,
      AXI_INI1_FN_MOD = 0x42108,
      AXI_INI2_READ_QOS = 0x43100,
      AXI_INI2_WRITE_QOS = 0x43104,
      AXI_INI2_FN_MOD = 0x43108,
      AXI_INI3_FN_MOD2 = 0x44024,
      AXI_INI3_FN_MOD_AHB = 0x44028,
      AXI_INI3_READ_QOS = 0x44100,
      AXI_INI3_WRITE_QOS = 0x44104,
      AXI_INI3_FN_MOD = 0x44108,
      AXI_INI4_READ_QOS = 0x45100,
      AXI_INI4_WRITE_QOS = 0x45104,
      AXI_INI4_FN_MOD = 0x45108,
      AXI_INI5_READ_QOS = 0x46100,
      AXI_INI5_WRITE_QOS = 0x46104,
      AXI_INI5_FN_MOD = 0x46108,
      AXI_INI6_READ_QOS = 0x47100,
      AXI_INI6_WRITE_QOS = 0x47104,
      AXI_INI6_FN_MOD = 0x47108,
    };

    typedef enum tagRegistersOffsets tRegisterOffsets;

    // AXI device registers.
    // AXI PERIPH ID 4 register.
    union tagAXI_PERIPH_ID_4 {
      __IO uint32_t PERIPH_ID_4;
      __IO struct {
	uint32_t JEP108CON : 4;
	uint32_t FR4KCOUNT : 4;
	uint32_t : 24;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagAXI_PERIPH_ID_4 tAXI_PERIPH_ID_4;

    // AXI PERIPH ID 0 register.
    union tagAXI_PERIPH_ID_0 {
      __IO uint32_t PERIPH_ID_0;
      __IO struct {
	uint32_t PARTNUM : 8;
	uint32_t : 24;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagAXI_PERIPH_ID_0 tAXI_PERIPH_ID_0;

    // AXI PERIPH ID 1 register.
    union tagAXI_PERIPH_ID_1 {
      __IO uint32_t PERIPH_ID_1;
      __IO struct {
	uint32_t PARTNUM : 4;
	uint32_t JEP106ID : 4;
	uint32_t AAW : 24;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagAXI_PERIPH_ID_1 tAXI_PERIPH_ID_1;

    // AXI PERIPH ID 2 register.
    union tagAXI_PERIPH_ID_2 {
      __IO uint32_t PERIPH_ID_2;
      __IO struct {
	uint32_t JEP106ID : 3;
	uint32_t JEDEC : 1;
	uint32_t REVISION  : 4;
	uint32_t : 24;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagAXI_PERIPH_ID_2 tAXI_PERIPH_ID_2;

    // AXI PERIPH ID 3 register.
    union tagAXI_PERIPH_ID_3 {
      __IO uint32_t PERIPH_ID_3;
      __IO struct {
	uint32_t CUST_MOD_NUM : 4;
	uint32_t REV_AND : 4;
	uint32_t : 24;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagAXI_PERIPH_ID_3 tAXI_PERIPH_ID_3;

    // AXI COMP ID 0 register.
    union tagAXI_COMP_ID_0 {
      __IO uint32_t COMP_ID_0;
      __IO struct {
	uint32_t PREAMBLE : 8;
	uint32_t : 24;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagAXI_COMP_ID_0 tAXI_COMP_ID_0;

    // AXI COMP ID 1 register.
    union tagAXI_COMP_ID_1 {
      __IO uint32_t COMP_ID_1;
      __IO struct {
	uint32_t PREAMBLE : 4;
	uint32_t CLASS : 4;
	uint32_t : 24;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagAXI_COMP_ID_1 tAXI_COMP_ID_1;

    // AXI COMP ID 2 and 3 registers.
    union tagAXI_COMP_ID_23 {
      __IO uint32_t COMP_ID_23;
      __IO struct {
	uint32_t PREAMBLE : 8;
	uint32_t : 24;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagAXI_COMP_ID_23 tAXI_COMP_ID_23;

    // AXI TARGx FN MOD ISS BM registers.
    union tagAXI_TARG_FN_MOD_ISS_BM {
      __IO uint32_t TARG_FN_MOD_ISS_BM;
      __IO struct {
	uint32_t READ_ISS_OVERRIDE : 1;
	uint32_t WRITE_ISS_OVERRIDE : 1;
	uint32_t : 30;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagAXI_TARG_FN_MOD_ISS_BM tAXI_TARG_FN_MOD_ISS_BM;

    // AXI TARGx FN MOD2 registers.
    union tagAXI_TARG_FN_MOD2 {
      __IO uint32_t TARG_FN_MOD2;
      __IO struct {
	uint32_t BYPASS_MERGE : 1;
	uint32_t : 31;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagAXI_TARG_FN_MOD2 tAXI_TARG_FN_MOD2;

    // AXI TARGx FN MOD LB registers.
    union tagAXI_TARG_FN_MOD_LB {
      __IO uint32_t TARG_FN_MOD_LB;
      __IO struct {
	uint32_t FN_MOD_LB : 1;
	uint32_t : 31;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagAXI_TARG_FN_MOD_LB tAXI_TARG_FN_MOD_LB;

    // AXI TARGx FN MOD registers.
    union tagAXI_TARG_FN_MOD {
      __IO uint32_t TARG_FN_MOD;
      __IO struct {
	uint32_t READ_ISS_OVERRIDE : 1;
	uint32_t WRITE_ISS_OVERRIDE : 1;
	uint32_t : 30;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagAXI_TARG_FN_MOD tAXI_TARG_FN_MOD;

    // AXI INIx FN MOD2 registers.
    union tagAXI_INI_FN_MOD2 {
      __IO uint32_t INI_FN_MOD2;
      __IO struct {
	uint32_t BYPASS_MERGE : 1;
	uint32_t : 31;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagAXI_INI_FN_MOD2 tAXI_INI_FN_MOD2;

    // AXI INIx FN MOD AHB registers.
    union tagAXI_INI_FN_MOD_AHB {
      __IO uint32_t INI_FN_MOD_AHB;
      __IO struct {
	uint32_t RD_INC_OVERRIDE : 1;
	uint32_t WR_INC_OVERRIDE : 1;
	uint32_t : 30;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagAXI_INI_FN_MOD_AHB tAXI_INI_FN_MOD_AHB;

    // AXI INIx READ QOS registers.
    union tagAXI_INI_READ_QOS {
      __IO uint32_t INI_READ_QOS;
      __IO struct {
	uint32_t AR_QOS : 4;
	uint32_t : 28;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagAXI_INI_READ_QOS tAXI_INI_READ_QOS;

    // AXI INIx WRITE QOS registers.
    union tagAXI_INI_WRITE_QOS {
      __IO uint32_t INI_WRITE_QOS;
      __IO struct {
	uint32_t AW_QOS : 4;
	uint32_t : 28;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagAXI_INI_WRITE_QOS tAXI_INI_WRITE_QOS;

    // AXI INIx FN MOD registers.
    union tagAXI_INI_FN_MOD {
      __IO uint32_t INI_FN_MOD;
      __IO struct {
	uint32_t READ_ISS_OVERRIDE : 1;
	uint32_t WRITE_ISS_OVERRIDE : 1;
	uint32_t : 30;
      } __attribute__ ((packed));
    } __attribute__ ((packed));

    typedef __IO union tagAXI_INI_FN_MOD tAXI_INI_FN_MOD;

    // AXI device class.
    class AXI : public DEVICE::device
    {
    public:
      AXI(const uint32_t &nBase = 0);
      AXI(const AXI &);
      ~AXI();

    public:
      AXI &operator=(const AXI &);

    public:
      tAXI_PERIPH_ID_4 *getPERIPH_ID_4(void);
      tAXI_PERIPH_ID_0 *getPERIPH_ID_0(void);
      tAXI_PERIPH_ID_1 *getPERIPH_ID_1(void);
      tAXI_PERIPH_ID_2 *getPERIPH_ID_2(void);
      tAXI_PERIPH_ID_3 *getPERIPH_ID_3(void);
      tAXI_COMP_ID_0 *getCOMP_ID_0(void);
      tAXI_COMP_ID_1 *getCOMP_ID_1(void);
      tAXI_COMP_ID_23 *getCOMP_ID_2(void);
      tAXI_COMP_ID_23 *getCOMP_ID_3(void);
      tAXI_TARG_FN_MOD_ISS_BM *getTARGx_FN_MOD_ISS_BM(const size_t &);
      std::array< tAXI_TARG_FN_MOD_ISS_BM *, 8 > getTARGx_FN_MOD_ISS_BMArray(void);
      tAXI_TARG_FN_MOD2 *getTARGx_FN_MOD2(const size_t &);
      std::array< tAXI_TARG_FN_MOD2 *, 8 > getTARGx_FN_MOD2Array(void);
      tAXI_TARG_FN_MOD_LB *getTARGx_FN_MOD_LB(const size_t &);
      std::array< tAXI_TARG_FN_MOD_LB *, 2 > getTARGx_FN_MOD_LBArray(void);
      tAXI_TARG_FN_MOD *getTARGx_FN_MOD(const size_t &);
      std::array< tAXI_TARG_FN_MOD *, 8 > getTARGx_FN_MODArray(void);
      tAXI_INI_FN_MOD2 *getINIx_FN_MOD2(const size_t &);
      std::array< tAXI_INI_FN_MOD2 *, 3 > getINIx_FN_MOD2Array(void);
      tAXI_INI_FN_MOD_AHB *getINIx_FN_MOD_AHB(const size_t &);
      std::array< tAXI_INI_FN_MOD_AHB *, 3 > getINIx_FN_MOD_AHBArray(void);
      tAXI_INI_READ_QOS *getINIx_READ_QOS(const size_t &);
      std::array< tAXI_INI_READ_QOS *, 76 > getINIx_READ_QOSArray(void);
      tAXI_INI_WRITE_QOS *getINIx_WRITE_QOS(const size_t &);
      std::array< tAXI_INI_WRITE_QOS *, 76 > getINIx_WRITE_QOSArray(void);
      tAXI_INI_FN_MOD *getINIx_FN_MOD(const size_t &);
      std::array< tAXI_INI_FN_MOD *, 76 > getINIx_FN_MODArray(void);

    public:
      bool init();
      int deinit(void);

    private:
      tAXI_PERIPH_ID_4 *m_pPERIPH_ID_4;
      tAXI_PERIPH_ID_0 *m_pPERIPH_ID_0;
      tAXI_PERIPH_ID_1 *m_pPERIPH_ID_1;
      tAXI_PERIPH_ID_2 *m_pPERIPH_ID_2;
      tAXI_PERIPH_ID_3 *m_pPERIPH_ID_3;
      tAXI_COMP_ID_0 *m_pCOMP_ID_0;
      tAXI_COMP_ID_1 *m_pCOMP_ID_1;
      tAXI_COMP_ID_23 *m_pCOMP_ID_2;
      tAXI_COMP_ID_23 *m_pCOMP_ID_3;
      std::array< tAXI_TARG_FN_MOD_ISS_BM *, 8 > m_sTARGx_FN_MOD_ISS_BM;
      std::array< tAXI_TARG_FN_MOD2 *, 8 > m_sTARGx_FN_MOD2;
      std::array< tAXI_TARG_FN_MOD_LB *, 2 > m_sTARGx_FN_MOD_LB;
      std::array< tAXI_TARG_FN_MOD *, 8 > m_sTARGx_FN_MOD;
      std::array< tAXI_INI_FN_MOD2 *, 3 > m_sINIx_FN_MOD2;
      std::array< tAXI_INI_FN_MOD_AHB *, 3 > m_sINIx_FN_MOD_AHB;
      std::array< tAXI_INI_READ_QOS *, 76 > m_sINIx_READ_QOS;
      std::array< tAXI_INI_WRITE_QOS *, 76 > m_sINIx_WRITE_QOS;
      std::array< tAXI_INI_FN_MOD *, 76 > m_sINIx_FN_MOD;
    };

  }

#ifdef __cplusplus
}
#endif

#endif // __STM32H7XX_AXI_HPP

// end of stm32h7xx_axi.hpp file.
