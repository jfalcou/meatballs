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
//! @brief Settings of the library, and the user settings that replace them
namespace mbs::config
{
  //====================================================================================================================
  //! @ingroup meatballs_configuration
  //! @brief User settings that replace the defaults of the library
  //!
  //! The library defines it empty. A file `mbs_config.hpp` on the include path defines it instead,
  //! and each member it declares replaces one default of the library.
  //!
  //! A static function `assertion_failed(char const*, std::source_location, auto const&...)`
  //! replaces the report of a failed check of MEATBALLS_ASSERT. Its arguments are:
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
//! If `COND` is false, writes a diagnostic on the standard error stream and calls `std::abort()`.
//! The diagnostic gives the text of `COND` and its location in the source, then the extra
//! arguments. `NDEBUG` has no effect on it.
//!
//! A static function `assertion_failed` of mbs::config::overrides replaces the diagnostic, and
//! `std::abort()` is still called after it returns. A `MEATBALLS_ASSERT` defined before the first
//! header of **MEATBALLS** replaces this macro.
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
//! @snippet config/doc/assert.cpp snippet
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
//! If `NDEBUG` is defined where the first header of **MEATBALLS** is included, does nothing and
//! does not evaluate `COND`. Otherwise expands to `MEATBALLS_ASSERT(COND, ...)`.
//!
//! Every routine checks its preconditions with it, and the CBLAS functions check the arguments that
//! the reference BLAS passes to `xerbla`. A `MEATBALLS_ASSUME` defined before the first header of
//! **MEATBALLS** replaces this macro.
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
//! @snippet config/doc/assume.cpp snippet
//======================================================================================================================
#if !defined(MEATBALLS_ASSUME)
#if defined(NDEBUG)
#define MEATBALLS_ASSUME(COND, ...) static_cast<void>(sizeof(COND))
#else
#define MEATBALLS_ASSUME(COND, ...) MEATBALLS_ASSERT(COND __VA_OPT__(, ) __VA_ARGS__)
#endif
#endif
