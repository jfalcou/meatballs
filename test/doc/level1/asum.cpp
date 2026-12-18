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

TTS_CASE("Sum the absolute values of a vector")
{
  std::vector<double> x = {1, -2, 3};

  TTS_EQUAL(mbs::asum(std::span(x)), 6.);
};
//! [snippet]
