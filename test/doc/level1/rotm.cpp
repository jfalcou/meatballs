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

TTS_CASE("Apply a quarter turn given in full form")
{
  std::vector<double>         x = {1, 2}, y = {3, 4};

  // The flag -1 reads h11, h21, h12, and h22 from param
  std::array<double, 5> const param = {-1, 0, -1, 1, 0};
  mbs::rotm(std::span(x), std::span(y), std::span(param));

  TTS_EQUAL(x, (std::vector<double> {3, 4}));
  TTS_EQUAL(y, (std::vector<double> {-1, -2}));
};
//! [snippet]
