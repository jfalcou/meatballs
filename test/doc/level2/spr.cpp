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

TTS_CASE("Add a symmetric rank-one update to a packed triangle")
{
  std::vector<double> ap(3), x = {1, 2};

  mbs::spr(1., std::span(x), mbs::lower(mbs::packed(ap.data(), 2)));

  TTS_EQUAL(ap, (std::vector<double> {1, 2, 4}));
};
//! [snippet]
