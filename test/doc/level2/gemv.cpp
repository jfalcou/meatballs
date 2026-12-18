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

TTS_CASE("Multiply a vector by a matrix stored by rows")
{
  std::vector<double>    a = {1, 2, 3, 4, 5, 6};
  std::vector<double>    x = {1, 1, 1}, y(2);

  // The 2 by 3 matrix is stored row by row
  mbs::matrix_view const A(a.data(), 2, 3, mbs::layout::row_major);
  mbs::gemv(1., A, std::span(x), 0., std::span(y));

  TTS_EQUAL(y, (std::vector<double> {6, 15}));
};
//! [snippet]
