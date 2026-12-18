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

TTS_CASE("Solve a packed system with a unit diagonal")
{
  // The diagonal elements, 99, are not read: mbs::unit_diagonal takes them as 1
  std::vector<double> ap = {99, 1, 99};
  std::vector<double> x  = {1, 2};

  mbs::tpsv(mbs::unit_diagonal(mbs::lower(mbs::packed(ap.data(), 2))), std::span(x));

  TTS_EQUAL(x, (std::vector<double> {1, 1}));
};
//! [snippet]
