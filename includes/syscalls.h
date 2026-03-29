//-*- mode: c; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// syscalls.h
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

#ifndef __SYSCALLS_H
#define __SYSCALLS_H

#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <errno.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifdef HAVE_INITFINI_ARRAY

  void __libc_init_array (void) __attribute__ ((naked));
  void __libc_fini_array (void) __attribute__ ((naked));

#ifdef HAVE_INIT_FINI

  extern void _init (void);
  extern void _fini (void);

#endif
#endif

  caddr_t _sbrk (int);
  int _lseek_r (struct _reent *, int, int, int);
  int _write_r (struct _reent *, int, char *, int);
  int _read_r (struct _reent *, int, char *, int);
  int _lseek_r (struct _reent *, int, int, int);
  int _close_r (struct _reent *, int);
  int _fstat_r (struct _reent *, int, struct stat *);
  int _isatty_r (struct _reent *, int);
  void _exit (int);
  void __tzset(void);
  void __tz_lock(void);
  void __tz_unlock(void);
  void _tzset_unlocked(void);

#ifdef __cplusplus
}
#endif

#endif /* __SYSCALLS_H */

/*
 * end of syscalls.h file.
 */
