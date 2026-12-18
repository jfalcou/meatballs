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

TTS_CASE("Scale every second element of a vector")
{
  std::vector<double> x = {1, 2, 3, 4, 5};

  // A stride of 2 selects the elements 0, 2, and 4
  mbs::scal(10., mbs::vector_view(x.data(), 3, 2));

  TTS_EQUAL(x, (std::vector<double> {10, 2, 30, 4, 50}));
};
//! [snippet]
