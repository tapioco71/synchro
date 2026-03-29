//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// init.hpp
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

#ifndef __INIT_HPP
#define __INIT_HPP

#include <cstdint>
#include <algorithm>
#include <array>
#include <functional>
#include <iterator>

#include "core_cm7_func.hpp"
#include "video.hpp"

namespace kernal {

  // Types.
  enum tagRestoreCommands {
    SET_VECTORS_TABLE = 0,
    GET_VECTORS_TABLE
  };

  typedef enum tagRestoreCommands tRestoreCommands;

  //
  extern std::array< std::function< int (void) >, 16 > sVectors;
  extern void *vectss;
  extern void *vectse;
  extern uint8_t fkaddr[];
  extern uint8_t fkbank[];
  extern char cbmkey[];
  extern uint8_t gfxtbl[];

  void start(void);
  int restor(const tRestoreCommands &, std::array< std::function< int (void) >, 16 > &);
  int ramtas(void);
  int install(void);
  int ioinit(void);
  int gfx_init(void);
  int secure(void);
  int c128mode(void);
  int poll(void);
  int c64mode(void);

  // irqs.
  int nirq(void);
  int monbrk(void);
  int nnmi(void);
  int nopen(void);
  int popen(void);
  int nclose(void);
  int nchkin(void);
  int nckout(void);
  int nclrch(void);
  int nbasin(void);
  int nbsout(void);
  int nstop(void);
  int ngetin(void);
  int nclall(void);
  int moncmd(void);
  int nload(void);
  int nsave(void);

  //
  int system_vector(void);
  int secure_patch(void);
  int ud60(void);
  int monitr(void);
  int settop(void);
  int setbot(void);

}

#endif // __INIT_HPP

// end of init.hpp file.
