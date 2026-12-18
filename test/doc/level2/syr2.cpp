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

TTS_CASE("Add a symmetric rank-two update to a lower triangle")
{
  std::vector<double>    a(4), x = {1, 0}, y = {0, 1};

  // x y^T + y x^T has ones off the diagonal, and its lower triangle is written
  mbs::matrix_view const A(a.data(), 2, 2, mbs::layout::col_major);
  mbs::syr2(1., std::span(x), std::span(y), mbs::lower(A));

  TTS_EQUAL(a, (std::vector<double> {0, 1, 0, 0}));
};
//! [snippet]
