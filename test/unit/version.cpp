//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include "test.hpp"

TTS_CASE("mbs::version is not empty")
{
  TTS_EXPECT(!mbs::version.empty());
};
