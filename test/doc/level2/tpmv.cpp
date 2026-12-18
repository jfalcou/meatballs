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

TTS_CASE("Multiply a vector by the transpose of a packed triangular matrix")
{
  // The upper triangle of [[1, 2], [0, 3]], packed column by column
  std::vector<double> ap = {1, 2, 3};
  std::vector<double> x  = {1, 1};

  mbs::tpmv(mbs::transpose(mbs::upper(mbs::packed(ap.data(), 2))), std::span(x));

  TTS_EQUAL(x, (std::vector<double> {1, 5}));
};
//! [snippet]
