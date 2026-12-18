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

TTS_CASE("Add twice a vector to another")
{
  std::vector<double> x = {1, 2, 3}, y = {10, 20, 30};

  mbs::axpy(2., std::span(x), std::span(y));

  TTS_EQUAL(y, (std::vector<double> {12, 24, 36}));
};
//! [snippet]
