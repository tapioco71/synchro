//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// file core_cm7_instr.hpp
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

#ifndef __CORE_CM7_INSTR_HPP
#define __CORE_CM7_INSTR_HPP

#ifdef __cplusplus
extern "C" {
#endif

  /*
   * No Operation
   *
   *  No Operation does nothing. This instruction can be used for code alignment purposes.
   */
  __attribute__ ((always_inline)) static __INLINE void __NOP(void)
  {
    __ASM __VOLATILE ("nop");
  }

  /*
   *   Wait For Interrupt
   *
   *  Wait For Interrupt is a hint instruction that suspends execution
   *  until one of a number of events occurs.
   */
  __attribute__ ((always_inline)) static __INLINE void __WFI(void)
  {
    __ASM __VOLATILE ("wfi");
  }

  /*
   *   Wait For Event
   *
   *  Wait For Event is a hint instruction that permits the processor to enter
   *  a low-power state until one of a number of events occurs.
   */
  __attribute__ ((always_inline)) static __INLINE void __WFE(void)
  {
    __ASM __VOLATILE ("wfe");
  }

  /*
   *   Send Event
   *
   *  Send Event is a hint instruction. It causes an event to be signaled to the CPU.
   */
  __attribute__ ((always_inline)) static __INLINE void __SEV(void)
  {
    __ASM __VOLATILE ("sev");
  }

  /*
   *   Supervisor Call
   *
   *  The SVC instruction causes the SVC exception.  imm is ignored by the
   *  processor. If required, it can be retrieved by the exception handler to
   *  determine what service is being requested.
   */
#define __SVC(code) __ASM __VOLATILE ("svc %0" : : "I" (code))

  /*
   *   Instruction Synchronization Barrier
   *
   *  Instruction Synchronization Barrier flushes the pipeline in the processor,
   *  so that all instructions following the ISB are fetched from cache or
   *  memory, after the instruction has been completed.
   */
  __attribute__ ((always_inline)) static __INLINE void __ISB(void)
  {
    __ASM __VOLATILE ("isb");
  }

  /*
   *   Data Synchronization Barrier
   *
   *  This function acts as a special kind of Data Memory Barrier.
   *  It completes when all explicit memory accesses before this instruction complete.
   */
  __attribute__ ((always_inline)) static __INLINE void __DSB(void)
  {
    __ASM __VOLATILE ("dsb");
  }

  /*
   *   Data Memory Barrier
   *
   *  This function ensures the apparent order of the explicit memory operations before
   *  and after the instruction, without ensuring their completion.
   */
  __attribute__ ((always_inline)) static __INLINE void __DMB(void)
  {
    __ASM __VOLATILE ("dmb");
  }

  /*
   *   Reverse byte order (32 bit)
   *
   *  This function reverses the byte order in integer value.
   *
   *  param [in]:    value  Value to reverse
   *  return:               Reversed value
   */
  __attribute__ ((always_inline)) static __INLINE uint32_t __REV(uint32_t value)
  {
    uint32_t result;

    __ASM __VOLATILE ("rev %0, %1" : "=r" (result) : "r" (value) );
    return(result);
  }

  /*
   *   Reverse byte order (16 bit)
   *
   *  This function reverses the byte order in two unsigned short values.
   *
   *  param [in]:    value  Value to reverse
   *  return:               Reversed value
   */
  __attribute__ ((always_inline)) static __INLINE uint32_t __REV16(uint32_t value)
  {
    uint32_t result;

    __ASM __VOLATILE ("rev16 %0, %1" : "=r" (result) : "r" (value) );
    return(result);
  }

  /*
   *   Reverse byte order in signed short value
   *
   *  This function reverses the byte order in a signed short value with sign extension to integer.
   *
   *  param [in]:    value  Value to reverse
   *  return:               Reversed value
   */
  __attribute__ ((always_inline)) static __INLINE int32_t __REVSH(int32_t value)
  {
    uint32_t result;

    __ASM __VOLATILE ("revsh %0, %1" : "=r" (result) : "r" (value) );
    return(result);
  }

#if (__CORTEX_M >= 0x03)

  /*
   *   Reverse bit order of value
   *
   *  This function reverses the bit order of the given value.
   *
   *  param [in]:    value  Value to reverse
   *  return:               Reversed value
   */
  __attribute__ ((always_inline)) static __INLINE uint32_t __RBIT(uint32_t value)
  {
    uint32_t result;

    __ASM __VOLATILE ("rbit %0, %1" : "=r" (result) : "r" (value) );
    return(result);
  }

  /*
   *   LDR Exclusive (8 bit)
   *
   *  This function performs a exclusive LDR command for 8 bit value.
   *
   *  param [in]:    ptr  Pointer to data
   *  return:             value of type uint8_t at (*ptr)
   */
  __attribute__ ((always_inline)) static __INLINE uint8_t __LDREXB(volatile uint8_t *addr)
  {
    uint8_t result;

    __ASM __VOLATILE ("ldrexb %0, [ %1 ]" : "=r" (result) : "r" (addr) );
    return(result);
  }

  /*
   *   LDR Exclusive (16 bit)
   *
   *  This function performs a exclusive LDR command for 16 bit values.
   *
   *  param [in]:    ptr  Pointer to data
   *  return:        value of type uint16_t at (*ptr)
   */
  __attribute__ ((always_inline)) static __INLINE uint16_t __LDREXH(volatile uint16_t *addr)
  {
    uint16_t result;

    __ASM __VOLATILE ("ldrexh %0, [ %1 ]" : "=r" (result) : "r" (addr) );
    return(result);
  }

  /*
   *   LDR Exclusive (32 bit)
   *
   *  This function performs a exclusive LDR command for 32 bit values.
   *
   *  param [in]:    ptr  Pointer to data
   *  return:        value of type uint32_t at (*ptr)
   */
  __attribute__ ((always_inline)) static __INLINE uint32_t __LDREXW(volatile uint32_t *addr)
  {
    uint32_t result;

    __ASM __VOLATILE ("ldrex %0, [ %1 ]" : "=r" (result) : "r" (addr) );
    return(result);
  }

  /*
   *   STR Exclusive (8 bit)
   *
   *  This function performs a exclusive STR command for 8 bit values. Rember that destination
   *  register must be different from the store and offset ones.
   *
   *  param [in]:  value  Value to store
   *  param [in]:    ptr  Pointer to location
   *  return:          0  Function succeeded
   *  return:          1  Function failed
   */
  __attribute__ ((always_inline)) static __INLINE uint32_t __STREXB(uint8_t value, volatile uint8_t *addr)
  {
    uint32_t result;

    __ASM __VOLATILE ("strexb %0, %2, [ %1 ]" : "=&r" (result) : "r" (addr), "r" (value) );
    return(result);
  }

  /*
   *   STR Exclusive (16 bit)
   *
   *  This function performs a exclusive STR command for 16 bit values. Rember that destination
   *  register must be different from the store and offset ones.
   *
   *  param [in]:  value  Value to store
   *  param [in]:    ptr  Pointer to location
   *  return:          0  Function succeeded
   *  return:          1  Function failed
   */
  __attribute__ ((always_inline)) static __INLINE uint32_t __STREXH(uint16_t value, volatile uint16_t *addr)
  {
    uint32_t result;

    __ASM __VOLATILE ("strexh %0, %2, [ %1 ]" : "=&r" (result) : "r" (addr), "r" (value) );
    return(result);
  }

  /*
   *   STR Exclusive (32 bit)
   *
   *  This function performs a exclusive STR command for 32 bit values. Rember that destination
   *  register must be different from the store and offset ones.
   *
   *  \param [in]  value  Value to store
   *  \param [in]    ptr  Pointer to location
   *  \return          0  Function succeeded
   *  \return          1  Function failed
   */
  __attribute__ ((always_inline)) static __INLINE uint32_t __STREXW(uint32_t value, volatile uint32_t *addr)
  {
    uint32_t result;

    __ASM __VOLATILE ("strex %0, %2, [%1]" : "=&r" (result) : "r" (addr), "r" (value) );
    return(result);
  }

  /*
   *   Remove the exclusive lock
   *
   *  This function removes the exclusive lock which is created by LDREX.
   *
   */
  __attribute__ ((always_inline)) static __INLINE void __CLREX(void)
  {
    __ASM __VOLATILE ("clrex");
  }

  /*
   *   Signed Saturate
   *
   *  This function saturates a signed value.
   *
   *  param [in]:  value  Value to be saturated
   *  param [in]:    sat  Bit position to saturate to (1..32)
   *  return:             Saturated value
   */
#define __SSAT(ARG1,ARG2)                                               \
  ({                                                                    \
    uint32_t __RES, __ARG1 = (ARG1);                                    \
    __ASM ("ssat %0, %1, %2" : "=r" (__RES) :  "I" (ARG2), "r" (__ARG1) ); \
    __RES;                                                              \
  })

  /*
   *   Unsigned Saturate
   *
   *  This function saturates an unsigned value.
   *
   *  param [in]:  value  Value to be saturated
   *  param [in]:    sat  Bit position to saturate to (0..31)
   *  return:             Saturated value
   */
#define __USAT(ARG1,ARG2)                                               \
  ({                                                                    \
    uint32_t __RES, __ARG1 = (ARG1);                                    \
    __ASM ("usat %0, %1, %2" : "=r" (__RES) :  "I" (ARG2), "r" (__ARG1) ); \
    __RES;                                                              \
  })

  /*
   *   Count leading zeros
   *
   *  This function counts the number of leading zeros of a data value.
   *
   *  param [in]:  value  Value to count the leading zeros
   *  return:             number of leading zeros in value
   */
  __attribute__ ((always_inline)) static __INLINE uint8_t __CLZ(uint32_t value)
  {
    uint8_t result;

    __ASM __VOLATILE ("clz %0, %1" : "=r" (result) : "r" (value) );
    return(result);
  }

#endif // (__CORTEX_M >= 0x03)

#ifdef __cplusplus
}
#endif

#endif // __CORE_CM7_INSTR_HPP

// end of core_cm7_instr.hpp file.
