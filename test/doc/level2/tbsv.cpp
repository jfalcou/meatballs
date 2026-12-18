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

TTS_CASE("Solve a lower bidiagonal system")
{
  // Each column contains the diagonal and the subdiagonal of the lower band
  std::vector<double> s = {2, 1, 4, 1, 4, 0};
  std::vector<double> x = {2, 5, 5};

  auto const A = mbs::band(mbs::matrix_view(s.data(), 2, 3, mbs::layout::col_major), 3, 3, 1, 0);
  mbs::tbsv(mbs::lower(A), std::span(x));

  TTS_EQUAL(x, (std::vector<double> {1, 1, 1}));
};
//! [snippet]
