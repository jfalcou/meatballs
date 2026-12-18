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
#include <stdexcept>

TTS_CASE("Report a failed check to the handler of mbs_config.hpp")
{
  // The handler of mbs_config.hpp throws in place of the report on std::cerr
  TTS_THROW(MEATBALLS_ASSERT(1 + 1 == 3, "arithmetic"), std::logic_error);
};
//! [snippet]
