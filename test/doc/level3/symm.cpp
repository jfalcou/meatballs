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

TTS_CASE("Multiply a matrix by a symmetric matrix on the left")
{
  std::vector<double>    a = {2, 1, 99, 3}, b = {1, 1, 0, 2}, c(4);
  mbs::matrix_view const A(a.data(), 2, 2, mbs::layout::col_major);
  mbs::matrix_view const B(b.data(), 2, 2, mbs::layout::col_major);
  mbs::matrix_view const C(c.data(), 2, 2, mbs::layout::col_major);

  // The lower triangle defines the matrix, and the 99 above it is never read
  mbs::symm(1., mbs::lower(A), B, 0., C);

  TTS_EQUAL(c, (std::vector<double> {3, 4, 2, 6}));
};
//! [snippet]
