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

TTS_CASE("Copy a vector in reverse order")
{
  std::vector<double> x = {1, 2, 3}, y(3);

  // A negative stride steps backward from the address given to the view
  mbs::copy(mbs::vector_view(x.data() + 2, 3, -1), std::span(y));

  TTS_EQUAL(y, (std::vector<double> {3, 2, 1}));
};
//! [snippet]
