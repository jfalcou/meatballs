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

TTS_CASE("Multiply a vector by a symmetric matrix")
{
  // The upper element, 99, is outside the lower triangle and is not read
  std::vector<double>    a = {2, 1, 99, 3};
  std::vector<double>    x = {1, 1}, y(2);

  mbs::matrix_view const A(a.data(), 2, 2, mbs::layout::col_major);
  mbs::symv(1., mbs::lower(A), std::span(x), 0., std::span(y));

  TTS_EQUAL(y, (std::vector<double> {3, 4}));
};
//! [snippet]
