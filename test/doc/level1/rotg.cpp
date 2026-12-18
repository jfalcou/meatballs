//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#define TTS_MAIN
#include <meatballs/meatballs.hpp>
#include <tts/tts.hpp>

TTS_CASE("Build the rotation that maps (3, 4) to (5, 0)")
{
  double a = 3, b = 4, c = 0, s = 0;

  // a receives r, the norm of (a, b) with the sign of b, the larger component
  mbs::rotg(a, b, c, s);

  TTS_ULP_EQUAL(a, 5., 2);
  TTS_ULP_EQUAL(c, 0.6, 2);
  TTS_ULP_EQUAL(s, 0.8, 2);
};
//! [snippet]
