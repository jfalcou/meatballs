//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#undef NDEBUG

struct user_failure
{
};

#define MEATBALLS_ASSERT(COND, ...) ((COND) ? void(0) : throw user_failure {})

#include "test.hpp"

TTS_CASE("A MEATBALLS_ASSERT defined before the include replaces the one of the library")
{
  TTS_THROW(MEATBALLS_ASSERT(1 + 1 == 3, "ignored"), user_failure);
};

TTS_CASE("MEATBALLS_ASSUME calls the MEATBALLS_ASSERT of the user without NDEBUG")
{
  TTS_THROW(MEATBALLS_ASSUME(1 + 1 == 3), user_failure);
};
