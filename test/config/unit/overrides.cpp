//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#undef NDEBUG
#include "test.hpp"

#include <string>

TTS_CASE("MEATBALLS_ASSERT reports a false condition to overrides::assertion_failed")
{
  std::uint32_t const expected = __LINE__ + 4;

  try
  {
    MEATBALLS_ASSERT(1 + 1 == 3, "two extras", 42);
    TTS_FAIL("MEATBALLS_ASSERT did not report");
  }
  catch(report const& r)
  {
    TTS_EQUAL(std::string(r.condition), std::string("1 + 1 == 3"));
    TTS_EQUAL(r.line, expected);
    TTS_EQUAL(r.extras, std::size_t {2});
  }
};

TTS_CASE("MEATBALLS_ASSERT reports nothing for a true condition")
{
  TTS_NO_THROW(MEATBALLS_ASSERT(1 + 1 == 2, "never reported"));
};

TTS_CASE("MEATBALLS_ASSUME reports like MEATBALLS_ASSERT without NDEBUG")
{
  TTS_THROW(MEATBALLS_ASSUME(1 + 1 == 3), report);
  TTS_NO_THROW(MEATBALLS_ASSUME(1 + 1 == 2));
};
