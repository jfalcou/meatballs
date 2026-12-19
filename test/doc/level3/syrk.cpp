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

TTS_CASE("Update the lower triangle with the product of a matrix by its transpose")
{
  std::vector<double>    a = {1, 2, 3, 4, 5, 6}, c(4);
  mbs::matrix_view const A(a.data(), 2, 3, mbs::layout::row_major);
  mbs::matrix_view const C(c.data(), 2, 2, mbs::layout::col_major);

  // Only the lower triangle of C changes
  mbs::syrk(1., A, 0., mbs::lower(C));

  TTS_EQUAL(c, (std::vector<double> {14, 32, 0, 77}));
};
//! [snippet]
