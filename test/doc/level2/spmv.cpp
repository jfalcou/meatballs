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

TTS_CASE("Multiply a vector by a symmetric packed matrix")
{
  // The lower triangle of [[2, 1], [1, 3]], packed column by column
  std::vector<double> ap = {2, 1, 3};
  std::vector<double> x  = {1, 1}, y(2);

  mbs::spmv(1., mbs::lower(mbs::packed(ap.data(), 2)), std::span(x), 0., std::span(y));

  TTS_EQUAL(y, (std::vector<double> {3, 4}));
};
//! [snippet]
