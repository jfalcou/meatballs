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

TTS_CASE("Multiply a matrix by the transpose of another")
{
  std::vector<double>    a = {1, 2, 3, 4, 5, 6}, b = {1, 0, 1, 0, 1, 1}, c(4);

  mbs::matrix_view const A(a.data(), 2, 3, mbs::layout::row_major);
  mbs::matrix_view const B(b.data(), 2, 3, mbs::layout::row_major);
  mbs::matrix_view const C(c.data(), 2, 2, mbs::layout::row_major);

  // C is A times the transpose of B
  mbs::gemm(1., A, mbs::transpose(B), 0., C);

  TTS_EQUAL(c, (std::vector<double> {4, 5, 10, 11}));
};
//! [snippet]
