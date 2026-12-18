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
#include <span>
#include <vector>

TTS_CASE("Compute a dot product of float vectors in double")
{
  std::vector<float> x = {1, 2, 3}, y = {4, 5, 6};

  // The result is a double, accumulated in double
  double const       d = mbs::dsdot(std::span(x), std::span(y));

  TTS_EQUAL(d, 32.);
};
//! [snippet]
