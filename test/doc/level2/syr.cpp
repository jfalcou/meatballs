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

TTS_CASE("Add a symmetric rank-one update to a lower triangle")
{
  std::vector<double>    a(4), x = {1, 2};

  // Only the lower triangle is written, so a[2] keeps its 0
  mbs::matrix_view const A(a.data(), 2, 2, mbs::layout::col_major);
  mbs::syr(1., std::span(x), mbs::lower(A));

  TTS_EQUAL(a, (std::vector<double> {1, 2, 0, 4}));
};
//! [snippet]
