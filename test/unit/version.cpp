//======================================================================================================================
/*
  SPDX-FileCopyrightText: MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include "test.hpp"

TTS_CASE("mbs::version_type compares the major numbers first")
{
  TTS_CONSTEXPR_EXPECT((mbs::version_type {0, 9} < mbs::version_type {1, 0}));
  TTS_CONSTEXPR_EXPECT((mbs::version_type {1, 2} == mbs::version_type {1, 2}));
  TTS_CONSTEXPR_EXPECT((mbs::version_type {1, 3} > mbs::version_type {1, 2}));
};

TTS_CASE("mbs::version equals 0.1")
{
  TTS_CONSTEXPR_EXPECT((mbs::version == mbs::version_type {0, 1}));
};
