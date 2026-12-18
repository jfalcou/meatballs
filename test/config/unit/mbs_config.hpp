//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <cstddef>
#include <cstdint>
#include <source_location>

struct report
{
  char const*   condition;
  std::uint32_t line;
  std::size_t   extras;
};

namespace mbs::config
{
  struct overrides
  {
    template<typename... Extra>
    static void
    assertion_failed(char const* condition, std::source_location location, Extra const&...)
    {
      throw report {condition, location.line(), sizeof...(Extra)};
    }
  };
}
