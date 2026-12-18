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

TTS_CASE("Multiply a vector by an upper bidiagonal matrix")
{
  // Each column contains the superdiagonal and the diagonal of the upper band
  std::vector<double> s = {0, 1, 2, 1, 2, 1};
  std::vector<double> x = {1, 1, 1};

  auto const A = mbs::band(mbs::matrix_view(s.data(), 2, 3, mbs::layout::col_major), 3, 3, 0, 1);
  mbs::tbmv(mbs::upper(A), std::span(x));

  TTS_EQUAL(x, (std::vector<double> {3, 3, 1}));
};
//! [snippet]
