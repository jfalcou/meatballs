//======================================================================================================================
/*
  SPDX-FileCopyrightText: MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

//! [snippet]
#include <source_location>
#include <stdexcept>

namespace mbs::config
{
  struct overrides
  {
    static void assertion_failed(char const* condition, std::source_location, auto const&...)
    {
      throw std::logic_error(condition);
    }
  };
}
//! [snippet]
