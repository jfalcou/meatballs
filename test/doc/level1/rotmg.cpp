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
#include <array>
#include <span>
#include <vector>

TTS_CASE("Build a modified rotation and zero the second component")
{
  double                d1 = 1, d2 = 1, x1 = 1;
  std::array<double, 5> param {};

  // param encodes H, which mbs::rotm applies to the original components
  mbs::rotmg(d1, d2, x1, 1., std::span(param));

  std::vector<double> x = {1}, y = {1};
  mbs::rotm(std::span(x), std::span(y), param);
  TTS_EQUAL(y[ 0 ], 0.);
};
//! [snippet]
