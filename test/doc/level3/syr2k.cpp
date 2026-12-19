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

TTS_CASE("Update the upper triangle with a symmetric product of two matrices")
{
  std::vector<double>    a = {1, 2}, b = {3, 4}, c(4);
  mbs::matrix_view const A(a.data(), 2, 1, mbs::layout::col_major);
  mbs::matrix_view const B(b.data(), 2, 1, mbs::layout::col_major);
  mbs::matrix_view const C(c.data(), 2, 2, mbs::layout::col_major);

  // Only the upper triangle of C changes
  mbs::syr2k(1., A, B, 0., mbs::upper(C));

  TTS_EQUAL(c, (std::vector<double> {6, 0, 10, 16}));
};
//! [snippet]
