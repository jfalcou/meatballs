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

TTS_CASE("Solve a lower triangular system")
{
  // A = [[2, 0], [1, 4]], with 99 outside the lower triangle
  std::vector<double>    a = {2, 1, 99, 4};
  std::vector<double>    x = {2, 5};

  mbs::matrix_view const A(a.data(), 2, 2, mbs::layout::col_major);
  mbs::trsv(mbs::lower(A), std::span(x));

  TTS_EQUAL(x, (std::vector<double> {1, 1}));
};
//! [snippet]
