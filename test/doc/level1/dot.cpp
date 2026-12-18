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

TTS_CASE("Compute a dot product")
{
  std::vector<double> x = {1, 2, 3}, y = {4, 5, 6};

  TTS_EQUAL(mbs::dot(std::span(x), std::span(y)), 32.);
};
//! [snippet]
