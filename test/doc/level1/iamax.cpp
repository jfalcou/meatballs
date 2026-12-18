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
#include <cstddef>
#include <span>
#include <vector>

TTS_CASE("Find the first element of largest magnitude")
{
  std::vector<double> x = {1, -7, 7, 3};

  // -7 and 7 tie, and the first of them wins
  TTS_EQUAL(mbs::iamax(std::span(x)), std::ptrdiff_t {1});
};
//! [snippet]
