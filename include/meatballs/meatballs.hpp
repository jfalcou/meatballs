//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <meatballs/cblas.hpp>
#include <meatballs/concepts.hpp>
#include <meatballs/configuration.hpp>
#include <meatballs/level1.hpp>
#include <meatballs/level2.hpp>
#include <meatballs/level3.hpp>
#include <meatballs/views.hpp>

#include <string_view>

//! @brief Root namespace for MEATBALLS
namespace mbs
{
  //! The version this header was built from, as major.minor.patch
  inline constexpr std::string_view version = "0.1.0";
}
