//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#ifndef NDEBUG
#define NDEBUG
#endif
#include "test.hpp"

TTS_CASE("MEATBALLS_ASSUME evaluates nothing under NDEBUG")
{
  int calls = 0;
  TTS_NO_THROW(MEATBALLS_ASSUME(++calls == 3));
  TTS_EQUAL(calls, 0);
};

TTS_CASE("MEATBALLS_ASSERT reports under NDEBUG")
{
  TTS_THROW(MEATBALLS_ASSERT(1 + 1 == 3), report);
};
