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

TTS_CASE("Exchange two vectors")
{
  std::vector<double> x = {1, 2}, y = {3, 4};

  mbs::swap(std::span(x), std::span(y));

  TTS_EQUAL(x, (std::vector<double> {3, 4}));
  TTS_EQUAL(y, (std::vector<double> {1, 2}));
};
//! [snippet]
