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

TTS_CASE("Add an outer product to a matrix")
{
  std::vector<double>    a(4), x = {1, 2}, y = {3, 4};

  mbs::matrix_view const A(a.data(), 2, 2, mbs::layout::col_major);
  mbs::ger(1., std::span(x), std::span(y), A);

  TTS_EQUAL(a, (std::vector<double> {3, 6, 4, 8}));
};
//! [snippet]
