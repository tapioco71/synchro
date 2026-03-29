//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// main.hpp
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

#ifndef __RK043FN48H_HPP
#define __RK043FN48H_HPP

#include <cstdlib>
#include <cmath>
#include <complex>
#include <iterator>
#include <array>
#include <vector>

#define  RK043FN48H_WIDTH ((uint16_t) 480)          /* LCD PIXEL WIDTH            */
#define  RK043FN48H_HEIGHT ((uint16_t) 272)         /* LCD PIXEL HEIGHT           */

// RK043FN48H Timing
#define  RK043FN48H_HSYNC ((uint16_t) 41)   /* Horizontal synchronization */
#define  RK043FN48H_HBP ((uint16_t) 13)     /* Horizontal back porch      */
#define  RK043FN48H_HFP ((uint16_t) 32)     /* Horizontal front porch     */
#define  RK043FN48H_VSYNC ((uint16_t) 10)   /* Vertical synchronization   */
#define  RK043FN48H_VBP ((uint16_t) 2)      /* Vertical back porch        */
#define  RK043FN48H_VFP ((uint16_t) 2)      /* Vertical front porch       */

// RK043FN48H frequency divider
#define  RK043FN48H_FREQUENCY_DIVIDER    5  /* LCD Frequency divider      */

#endif // __RK043FN48H_HPP
