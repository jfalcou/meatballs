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
#include <vector>

TTS_CASE("Solve a lower triangular system with two right-hand sides")
{
  std::vector<double>    a = {2, 1, 0, 3}, b = {2, 4, 2, 7};
  mbs::matrix_view const A(a.data(), 2, 2, mbs::layout::col_major);
  mbs::matrix_view const B(b.data(), 2, 2, mbs::layout::col_major);

  // Each column of B is a right-hand side, replaced by its solution
  mbs::trsm(1., mbs::lower(A), B);

  TTS_EQUAL(b, (std::vector<double> {1, 1, 1, 2}));
};
//! [snippet]
