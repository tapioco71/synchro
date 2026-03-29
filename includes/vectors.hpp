//-*- mode: c++; -*-
// vector.cpp
//
// Copyright 2024 Angelo Rossi <angelo.rossi.homelab@gmail.com>
//
// Redistribution and use in source and binary forms, with or without
// modification, are permitted provided that the following conditions are met:
//
//     1. Redistributions of source code must retain the above copyright notice,
//        this list of conditions and the following disclaimer.
//
//     2. Redistributions in binary form must reproduce the above copyright
//        notice, this list of conditions and the following disclaimer in the
//        documentation and/or other materials provided with the distribution.
//
//     3. Neither the name of the copyright holder nor the names of its
//        contributors may be used to endorse or promote products derived from
//        this software without specific prior written permission.
//
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
// ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
// WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
// DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
// FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
// DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
// SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
// CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
// OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
// OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

#ifndef __VECTORS_HPP
#define __VECTORS_HPP

namespace kernel {

  extern void spin_spount(void);
  extern void close_All(void);
  extern void c64mode(void);
  extern void dma_patch(void);
  extern void boot_call(void);
  extern void phoenix(void);
  extern void lkupla(void);
  extern void lkupsa(void);
  extern void swapper(void);
  extern void dlchr(void);
  extern void pfkey(void);
  extern void setbnk(void);
  extern void getcfg(void);
  extern void jsrfar(void);
  extern void jmpfar(void);
  extern void indfet(void);
  extern void indsta(void);
  extern void indcmp(void);
  extern void primm(void);
  extern void cint(void);
  extern void ionit(void);
  extern void ramtas(void);
  extern void restor(void);
  extern void vector(void);
  extern void setmsg(void);
  extern void secnd(void);
  extern void tksa(void);
  extern void memtop(void);
  extern void membot(void);
  extern void key(void);
  extern void settmo(void);
  extern void acptr(void);
  extern void ciout(void);
  extern void untlk(void);
  extern void unlsn(void);
  extern void listn(void);
  extern void talk(void);
  extern void readss(void);
  extern void setlfs(void);
  extern void setnam(void);
  extern void open(void);
  extern void close(void);
  extern void chkin(void);
  extern void ckout(void);
  extern void clrch(void);
  extern void basin(void);
  extern void bsout(void);
  extern void loadsp(void);
  extern void savesp(void);
  extern void settim(void);
  extern void rdtim(void);
  extern void stop(void);
  extern void getin(void);
  extern void clall(void);
  extern void udtim(void);
  extern void scrorg(void);
  extern void plot(void);
  extern void iobase(void);

}

#endif // __VECTORS_HPP

// end of vectors.hpp file.
