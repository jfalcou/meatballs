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

TTS_CASE("Rotate two vectors by a quarter turn")
{
  std::vector<double> x = {1, 0}, y = {0, 1};

  // c = 0 and s = 1 send x to y and y to -x
  mbs::rot(std::span(x), std::span(y), 0., 1.);

  TTS_EQUAL(x, (std::vector<double> {0, 1}));
  TTS_EQUAL(y, (std::vector<double> {-1, 0}));
};
//! [snippet]
