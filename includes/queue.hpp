//-*- mode: c++; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
// queue.hpp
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

#ifndef __QUEUE_HPP
#define __QUEUE_HPP

#include <cstddef>
#include <cinttypes>
#include <algorithm>
#include <array>
#include <iterator>

namespace QUEUE {

  // Types.
  enum tagQueueStates {
    QUEUE_EMPTY = 1,
    QUEUE_FULL,
    QUEUE_OK
  };

  typedef enum tagQueueStates tQueueStates;

  // Queue class.
  template <class T, size_t S> class queue
  {
  public:
    queue(void);
    queue(const queue &);
    ~queue(void);

  public:
    queue &operator=(const queue &);

  public:
    bool push(const T &);
    bool pull(T &);
    bool front(T &);
    bool back(T &);
    bool isFull(void);
    bool isEmpty(void);
    bool isOK(void);

  private:
    tQueueStates m_sStatus;
    size_t m_nFront;
    size_t m_nBack;
    std::array< T, S > m_sData;
  };

  template < class T, size_t S > queue< T, S >::queue(void)
  {
    this -> m_nFront = 0;
    this -> m_nBack = 0;
    this -> m_sStatus = QUEUE_EMPTY;
  }

  template < class T, size_t S > queue< T, S >::queue(const queue &sQueue)
  {
    *this = sQueue;
  }

  template < class T, size_t S > queue< T, S >::~queue(void)
  {
  }

  template < class T, size_t S > queue< T, S > &queue< T, S >::operator=(const queue< T, S > &sQueue)
  {
    std::copy(this -> m_sData.begin(), this -> m_sData.end(), sQueue.m_sData.begin());
    this -> m_nFront = sQueue.m_nFront;
    this -> m_nBack = sQueue.m_nBack;
    this -> m_sStatus = sQueue.m_nStatus;
    return *this;
  }

  template < class T, size_t S > bool queue< T, S >::push(const T &sElement)
  {
    bool bReturnValue = false;
    //
    if(this -> m_sStatus != QUEUE_FULL) {
      this -> m_sData[ this -> m_nBack ] = sElement;
      this -> m_nBack = (this -> m_nBack + 1) % S;
      this -> m_sStatus = (this -> m_nFront == this -> m_nBack) ? QUEUE_FULL : QUEUE_OK;
      bReturnValue = true;
    }
    return bReturnValue;
  }

  template < class T, size_t S > bool queue< T, S >::pull(T &sElement)
  {
    bool bReturnValue = false;
    //
    if(this -> m_sStatus != QUEUE_EMPTY) {
      sElement = this -> m_sData[ this -> m_nFront ];
      this -> m_nFront = (this -> m_nFront + 1) % S;
      this -> m_sStatus = (this -> m_nFront == this -> m_nBack) ? QUEUE_EMPTY : QUEUE_OK;
      bReturnValue = true;
    }
    return bReturnValue;
  }

  template < class T, size_t S > bool queue< T, S >::front(T &sElement)
  {
    bool bReturnValue = false;
    //
    if(this -> m_sStatus != QUEUE_EMPTY) {
      sElement = this -> m_sData[ this -> m_nFront ];
      bReturnValue = true;
    }
    return bReturnValue;
  }

  template < class T, size_t S > bool queue< T, S >::back(T &sElement)
  {
    bool bReturnValue = false;
    //
    if(this -> m_sStatus != QUEUE_EMPTY) {
      sElement = this -> m_sData[ this -> m_nBack ];
      bReturnValue = true;
    }
    return bReturnValue;
  }

  template < class T, size_t S > bool queue< T, S >::isFull(void)
  {
    return (this -> m_sStatus == QUEUE_FULL);
  }

  template < class T, size_t S > bool queue< T, S >::isEmpty(void)
  {
    return (this -> m_sStatus == QUEUE_EMPTY);
  }

  template < class T, size_t S > bool queue< T, S >::isOK(void)
  {
    return (this -> m_sStatus == QUEUE_OK);
  }

}

#endif // __QUEUE_HPP

// end of queue.hpp file.
