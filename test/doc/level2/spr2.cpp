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

TTS_CASE("Add a symmetric rank-two update to a packed triangle")
{
  std::vector<double> ap(3), x = {1, 0}, y = {0, 1};

  mbs::spr2(1., std::span(x), std::span(y), mbs::upper(mbs::packed(ap.data(), 2)));

  TTS_EQUAL(ap, (std::vector<double> {0, 1, 0}));
};
//! [snippet]
