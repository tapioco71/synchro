//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// serial.hpp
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

#ifndef __SERIAL_HPP
#define __SERIAL_HPP

#include <cstdint>

namespace kernal {

  int talk(void);
  int listn(void);
  int isoura(void);
  int isour(void);
  int frmerr(void);
  int nodev(void);
  int csberr(void);
  int acptr(void);
  int secnd(void);
  int scatn(void);
  int tksa(void);
  int tkatn(void);
  int ciout(void);
  int untlk(void);
  int unlsn(void);
  int dlabye(void);
  int dladlh(void);
  int clkhi(void);
  int clklo(void);
  int datahi(void);
  int datalo(void);
  int debpia(void);
  int disk_sei(void);
  int get_sp(void);
  int disk_cli(void);
  int slowb(void);
  int spinp(void);
  int spout(void);
  int spin_spout(void);

}

#endif // __SERIAL_HPP

// end of serial.hpp file.
