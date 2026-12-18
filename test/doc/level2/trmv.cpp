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

TTS_CASE("Multiply a vector by an upper triangular matrix")
{
  // The lower element, 99, is outside the upper triangle and is not read
  std::vector<double>    a = {1, 99, 2, 3};
  std::vector<double>    x = {1, 1};

  mbs::matrix_view const A(a.data(), 2, 2, mbs::layout::col_major);
  mbs::trmv(mbs::upper(A), std::span(x));

  TTS_EQUAL(x, (std::vector<double> {3, 3}));
};
//! [snippet]
