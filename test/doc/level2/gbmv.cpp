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

TTS_CASE("Multiply a vector by a tridiagonal matrix")
{
  // Each column of the band storage contains the superdiagonal, the diagonal, and the subdiagonal
  std::vector<double> s = {0, 2, -1, -1, 2, -1, -1, 2, 0};
  std::vector<double> x = {1, 1, 1}, y(3);

  auto const A = mbs::band(mbs::matrix_view(s.data(), 3, 3, mbs::layout::col_major), 3, 3, 1, 1);
  mbs::gbmv(1., A, std::span(x), 0., std::span(y));

  TTS_EQUAL(y, (std::vector<double> {1, 0, 1}));
};
//! [snippet]
