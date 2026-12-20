//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <cstdlib>
#include <iostream>
#include <source_location>

#if __has_include(<mbs_config.hpp>)
#include <mbs_config.hpp>
#else
//! @brief Library settings, and the user settings that override them
namespace mbs::config
{
  //====================================================================================================================
  //! @ingroup meatballs_configuration
  //! @brief User settings that override the library defaults
  //!
  //! The library defines it as an empty struct. A file `mbs_config.hpp` on the include path defines
  //! it instead, and each member declared there overrides one library default.
  //!
  //! A static function `assertion_failed(char const*, std::source_location, auto const&...)`
  //! replaces the report that MEATBALLS_ASSERT prints when a check fails. It receives:
  //! - the text of the condition.
  //! - the location of the check.
  //! - the extra arguments of the check.
  //!
  //! @groupheader{Example}
  //! @snippet config/doc/mbs_config.hpp snippet
  //====================================================================================================================
  struct overrides
  {
  };
}
#endif

namespace mbs::detail
{
  template<typename Overrides, typename... Extra>
  void report(char const* condition, std::source_location location, Extra const&... extra)
  {
    if constexpr(requires { Overrides::assertion_failed(condition, location, extra...); })
      Overrides::assertion_failed(condition, location, extra...);
    else
    {
      std::cerr << location.file_name() << ':' << location.line() << ": "
                << location.function_name() << ": assertion `" << condition << "` failed";
      ((std::cerr << ' ' << extra), ...);
      std::cerr << std::endl;
    }
  }

  template<typename... Extra>
  [[noreturn]] void
  assertion_failed(char const* condition, std::source_location location, Extra const&... extra)
  {
    report<config::overrides>(condition, location, extra...);
    std::abort();
  }
}

//======================================================================================================================
//! @defgroup meatballs_assert MEATBALLS_ASSERT
//! @ingroup meatballs_configuration
//! @brief Checks a run-time condition in every build
//======================================================================================================================

//======================================================================================================================
//! @ingroup meatballs_assert
//!
//! If `COND` is false, writes a diagnostic to the standard error stream and calls `std::abort()`.
//! The diagnostic contains the text of `COND` and its source location, followed by the extra
//! arguments. `NDEBUG` has no effect on it.
//!
//! A static member function `assertion_failed` in mbs::config::overrides replaces the diagnostic,
//! and `std::abort()` is still called after it returns. A `MEATBALLS_ASSERT` defined before any
//! **MEATBALLS** header is included replaces this macro.
//!
//! @groupheader{Header file}
//! @code
//! #include <meatballs/meatballs.hpp>
//! @endcode
//!
//! @groupheader{Macro form}
//! @code
//! #define MEATBALLS_ASSERT(COND, ...)
//! @endcode
//!
//! @subgroupheader{Parameters}
//! - `COND`: expression converted to `bool`.
//! - `...`: values appended to the diagnostic.
//!
//! @groupheader{Example}
//! @include config/doc/assert.cpp
//======================================================================================================================
#if !defined(MEATBALLS_ASSERT)
#define MEATBALLS_ASSERT(COND, ...)                                                                \
  (static_cast<bool>(COND)                                                                         \
       ? void(0)                                                                                   \
       : ::mbs::detail::assertion_failed(                                                          \
             #COND, std::source_location::current() __VA_OPT__(, ) __VA_ARGS__))
#endif

//======================================================================================================================
//! @defgroup meatballs_assume MEATBALLS_ASSUME
//! @ingroup meatballs_configuration
//! @brief Checks a precondition unless `NDEBUG` is defined
//======================================================================================================================

//======================================================================================================================
//! @ingroup meatballs_assume
//!
//! If `NDEBUG` is defined when the first **MEATBALLS** header is included, does nothing and does
//! not evaluate `COND`. Otherwise expands to `MEATBALLS_ASSERT(COND, ...)`.
//!
//! Every routine checks its preconditions with it, and the CBLAS functions check the arguments for
//! which the reference BLAS calls `xerbla`. A `MEATBALLS_ASSUME` defined before any **MEATBALLS**
//! header is included replaces this macro.
//!
//! @groupheader{Header file}
//! @code
//! #include <meatballs/meatballs.hpp>
//! @endcode
//!
//! @groupheader{Macro form}
//! @code
//! #define MEATBALLS_ASSUME(COND, ...)
//! @endcode
//!
//! @subgroupheader{Parameters}
//! - `COND`: expression converted to `bool`.
//! - `...`: values appended to the diagnostic.
//!
//! @groupheader{Example}
//! @include config/doc/assume.cpp
//======================================================================================================================
#if !defined(MEATBALLS_ASSUME)
#if defined(NDEBUG)
#define MEATBALLS_ASSUME(COND, ...) static_cast<void>(sizeof(COND))
#else
#define MEATBALLS_ASSUME(COND, ...) MEATBALLS_ASSERT(COND __VA_OPT__(, ) __VA_ARGS__)
#endif
#endif
