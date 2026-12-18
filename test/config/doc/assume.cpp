//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#undef NDEBUG
#define TTS_MAIN
#include <meatballs/meatballs.hpp>
#include <tts/tts.hpp>
#include <span>
#include <stdexcept>
#include <vector>

TTS_CASE("Report a broken precondition of mbs::axpy")
{
  std::vector<double> x = {1, 2, 3}, y = {4, 5};

  // NDEBUG left undefined before the first header keeps the checks of MEATBALLS_ASSUME
  TTS_THROW(mbs::axpy(2., std::span(x), std::span(y)), std::logic_error);
};
//! [snippet]
