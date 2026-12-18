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

TTS_CASE("Compute the length of the vector (3, 4)")
{
  std::vector<double> x = {3, 4};

  TTS_EQUAL(mbs::nrm2(std::span(x)), 5.);
};
//! [snippet]
