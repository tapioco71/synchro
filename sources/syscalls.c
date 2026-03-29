//-*- mode: c; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// syscalls.c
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

#include "syscalls.h"

#ifdef __cplusplus
extern "C" {
#endif

  void *__dso_handle = 0;

#ifdef HAVE_INITFINI_ARRAY

  /* These magic symbols are provided by the linker.  */
  extern void (*__preinit_array_start []) (void) __attribute__ ((weak));
  extern void (*__preinit_array_end []) (void) __attribute__ ((weak));
  extern void (*__init_array_start []) (void) __attribute__ ((weak));
  extern void (*__init_array_end []) (void) __attribute__ ((weak));
  extern void (*__fini_array_start []) (void) __attribute__ ((weak));
  extern void (*__fini_array_end []) (void) __attribute__ ((weak));

  /* Iterate over all the init routines.  */
  void __libc_init_array (void)
  {
    size_t count;
    size_t i;

    count = __preinit_array_end - __preinit_array_start;
    for (i = 0; i < count; i++)
      __preinit_array_start[ i ] ();

#ifdef HAVE_INIT_FINI
    _init ();
#endif

    count = __init_array_end - __init_array_start;
    for (i = 0; i < count; i++)
      __init_array_start[ i ] ();
  }

  /* Run all the cleanup routines.  */
  void __libc_fini_array (void)
  {
    size_t count;
    size_t i;

    count = __fini_array_end - __fini_array_start;
    for (i = count; i > 0; i--)
      __fini_array_start[i-1] ();

#ifdef HAVE_INIT_FINI
    _fini ();
#endif
  }

#endif

  extern int _sheap;

  caddr_t _sbrk (int incr)
  {
    static unsigned char *heap = NULL;
    unsigned char *prev_heap;

    if (heap == NULL) {
      heap = (unsigned char *) &_sheap;
    }
    prev_heap = heap;
    /* check removed to show basic approach */

    heap += incr;
    return (caddr_t) prev_heap;
  }

  int _read_r (struct _reent *r, int file, char * ptr, int len)
  {
    r = r;
    file = file;
    ptr = ptr;
    len = len;

    errno = EINVAL;
    return -1;
  }

  int _lseek_r (struct _reent *r, int file, int ptr, int dir)
  {
    r = r;
    file = file;
    ptr = ptr;
    dir = dir;
    return 0;
  }

  int _write_r (struct _reent *r, int file, char * ptr, int len)
  {
    r = r;
    file = file;
    ptr = ptr;

#if 0

    int index;

    /* For example, output string by UART */

    for (index = 0; index<len; index++) {
      if (ptr[index] == '\n') {
        __putchar('\r');
      }
      __putchar(ptr[index]);
    }

#endif

    return len;
  }

  int _close_r (struct _reent *r, int file)
  {
    return 0;
  }

  int _fstat_r (struct _reent *r, int file, struct stat * st)
  {
    r = r;
    file = file;
    memset (st, 0, sizeof (* st));
    st -> st_mode = S_IFCHR;
    return 0;
  }

  int _isatty_r (struct _reent *r, int fd)
  {
    r = r;
    fd = fd;
    return 1;
  }

  void _exit (int a)
  {
    a = a;
    while(1)
      ;
  }

  int _kill (int a, int b)
  {
    a = a;
    b = b;
    return 0;
  }

  int _getpid(int a)
  {
    a = a;
    return 0;
  }

  void __tzset(void)
  {
  }

  void __tz_lock(void)
  {
  }

  void __tz_unlock(void)
  {
  }

  void _tzset_unlocked(void)
  {
  }

#ifdef __cplusplus
}
#endif

/*
 * end of syscalls.c file.
 */
