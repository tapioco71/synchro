//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// core_cm7_func.cpp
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

#ifndef CORE_CM7_FUNC_HPP
#define CORE_CM7_FUNC_HPP

#include "core_cm7_types.hpp"

#ifdef __cplusplus
extern "C" {
#endif

/* GNU gcc specific functions */

/*
 *   Enable IRQ Interrupts
 *
 *  This function enables IRQ interrupts by clearing the I-bit in the CPSR.
 *  Can only be executed in Privileged modes.
 */
__attribute__ ((always_inline)) static __INLINE void __enable_irq(void)
{
  __ASM __VOLATILE ("cpsie i");
}

/*
 *   Disable IRQ Interrupts
 *
 *  This function disables IRQ interrupts by setting the I-bit in the CPSR.
 *  Can only be executed in Privileged modes.
 */
__attribute__ ((always_inline)) static __INLINE void __disable_irq(void)
{
  __ASM volatile ("cpsid i");
}

/*
 *   Get Control Register
 *
 *  This function returns the content of the Control Register.
 *
 *  return:               Control Register value
 */
__attribute__ ((always_inline)) static __INLINE uint32_t __get_CONTROL(void)
{
  uint32_t result;

  __ASM volatile ("mrs %0, control" : "=r" (result) );
  return(result);
}

/*
 *   Set Control Register
 *
 *  This function writes the given value to the Control Register.
 *
 *  param [in]:    control  Control Register value to set
 */
__attribute__ ((always_inline)) static __INLINE void __set_CONTROL(uint32_t control)
{
  __ASM volatile ("MSR control, %0" : : "r" (control) );
}

/*
 *   Get ISPR Register
 *
 *  This function returns the content of the ISPR Register.
 *
 *  return:               ISPR Register value
 */
__attribute__ ((always_inline)) static __INLINE uint32_t __get_IPSR(void)
{
  uint32_t result;

  __ASM volatile ("mrs %0, ipsr" : "=r" (result) );
  return(result);
}

/*
 *   Get APSR Register
 *
 *  This function returns the content of the APSR Register.
 *
 *  return:               APSR Register value
 */
__attribute__ ((always_inline)) static __INLINE uint32_t __get_APSR(void)
{
  uint32_t result;

  __ASM volatile ("mrs %0, apsr" : "=r" (result) );
  return(result);
}

/*
 *   Get xPSR Register
 *
 *  This function returns the content of the xPSR Register.
 *
 *  return:               xPSR Register value
 */
__attribute__ ((always_inline)) static __INLINE uint32_t __get_xPSR(void)
{
  uint32_t result;

  __ASM volatile ("mrs %0, xpsr" : "=r" (result) );
  return(result);
}

/*
 *   Get Process Stack Pointer
 *
 *  This function returns the current value of the Process Stack Pointer (PSP).
 *
 *  return:               PSP Register value
 */
__attribute__ ((always_inline)) static __INLINE uint32_t __get_PSP(void)
{
  //register uint32_t result;
  uint32_t result;

  __ASM volatile ("mrs %0, psp\n"  : "=r" (result) );
  return(result);
}

/*
 *   Set Process Stack Pointer
 *
 *  This function assigns the given value to the Process Stack Pointer (PSP).
 *
 *  param [in]:    topOfProcStack  Process Stack Pointer value to set
 */
__attribute__ ((always_inline)) static __INLINE void __set_PSP(uint32_t topOfProcStack)
{
  __ASM volatile ("msr psp, %0\n" : : "r" (topOfProcStack) );
}

/*
 *   Get Main Stack Pointer
 *
 *  This function returns the current value of the Main Stack Pointer (MSP).
 *
 *  return:               MSP Register value
 */
__attribute__ ((always_inline)) static __INLINE uint32_t __get_MSP(void)
{
  //register uint32_t result;
  uint32_t result;

  __ASM volatile ("mrs %0, msp\n" : "=r" (result) );
  return(result);
}

/*
 *   Set Main Stack Pointer
 *
 *  This function assigns the given value to the Main Stack Pointer (MSP).
 *
 *  param [in]:    topOfMainStack  Main Stack Pointer value to set
 */
__attribute__ ((always_inline)) static __INLINE void __set_MSP(uint32_t topOfMainStack)
{
  __ASM volatile ("msr msp, %0\n" : : "r" (topOfMainStack) );
}

/*
 *   Get Priority Mask
 *
 *  This function returns the current state of the priority mask bit from the
 *  Priority Mask Register.
 *
 *  return:               Priority Mask value
 */
__attribute__ ((always_inline)) static __INLINE uint32_t __get_PRIMASK(void)
{
  uint32_t result;

  __ASM volatile ("mrs %0, primask" : "=r" (result) );
  return(result);
}

/*
 *   Set Priority Mask
 *
 *  This function assigns the given value to the Priority Mask Register.
 *
 *  param [in]:    priMask  Priority Mask
 */
__attribute__ ((always_inline)) static __INLINE void __set_PRIMASK(uint32_t priMask)
{
  __ASM volatile ("msr primask, %0" : : "r" (priMask) );
}

#if (__CORTEX_M >= 0x03)

/*
 *   Enable FIQ
 *
 *  This function enables FIQ interrupts by clearing the F-bit in the CPSR.
 *  Can only be executed in Privileged modes.
 */
__attribute__ ((always_inline)) static __INLINE void __enable_fault_irq(void)
{
  __ASM volatile ("cpsie f");
}

/*
 *   Disable FIQ
 *
 *  This function disables FIQ interrupts by setting the F-bit in the CPSR.
 *  Can only be executed in Privileged modes.
 */
__attribute__ ((always_inline)) static __INLINE void __disable_fault_irq(void)
{
  __ASM volatile ("cpsid f");
}

/*
 *   Get Base Priority
 *
 *  This function returns the current value of the Base Priority register.
 *
 *  return:               Base Priority register value
 */
__attribute__ ((always_inline)) static __INLINE uint32_t __get_BASEPRI(void)
{
  uint32_t result;

  __ASM volatile ("mrs %0, basepri_max" : "=r" (result) );
  return(result);
}

/*
 *   Set Base Priority
 *
 *  This function assigns the given value to the Base Priority register.
 *
 *  param [in]:    basePri  Base Priority value to set
 */
__attribute__ ((always_inline)) static __INLINE void __set_BASEPRI(uint32_t value)
{
  __ASM volatile ("msr basepri, %0" : : "r" (value) );
}

/*
 *   Get Fault Mask
 *
 *  This function returns the current value of the Fault Mask register.
 *
 *  return:               Fault Mask register value
 */
__attribute__ ((always_inline)) static __INLINE uint32_t __get_FAULTMASK(void)
{
  uint32_t result;

  __ASM volatile ("mrs %0, faultmask" : "=r" (result) );
  return(result);
}

/*
 *   Set Fault Mask
 *
 *  This function assigns the given value to the Fault Mask register.
 *
 *  param [in]:    faultMask  Fault Mask value to set
 */
__attribute__ ((always_inline)) static __INLINE void __set_FAULTMASK(uint32_t faultMask)
{
  __ASM volatile ("msr faultmask, %0" : : "r" (faultMask) );
}

#endif // (__CORTEX_M >= 0x03)

#if (__CORTEX_M == 0x07)

/*
 *   Get FPSCR
 *
 *  This function returns the current value of the Floating Point Status/Control register.
 *
 *  return:               Floating Point Status/Control register value
 */
__attribute__ ((always_inline)) static __INLINE uint32_t __get_FPSCR(void)
{

#if (__FPU_PRESENT == 1) && (__FPU_USED == 1)

  uint32_t result;

  __ASM volatile ("vmrs %0, fpscr" : "=r" (result) );
  return(result);

#else

  return(0);

#endif

}

/*
 *   Set FPSCR
 *
 *  This function assigns the given value to the Floating Point Status/Control register.
 *
 *  param [in]:    fpscr  Floating Point Status/Control value to set
*/
__attribute__ ((always_inline)) static __INLINE void __set_FPSCR(uint32_t fpscr)
{

#if (__FPU_PRESENT == 1) && (__FPU_USED == 1)

  __ASM volatile ("vmsr fpscr, %0" : : "r" (fpscr) );

#endif

}

#endif // (__CORTEX_M == 0x07)

#ifdef __cplusplus
}
#endif

#endif // CORE_CM7_FUNC_HPP

// end of core_cm7_func.hpp file.
