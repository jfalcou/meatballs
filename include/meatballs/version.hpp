//======================================================================================================================
/*
  SPDX-FileCopyrightText: MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <compare>

//! @brief Root namespace for MEATBALLS
namespace mbs
{
  //====================================================================================================================
  //! @ingroup meatballs_configuration
  //! @brief Library version number
  //!
  //! Two versions compare by their major numbers, then by their minor numbers. A version is an
  //! aggregate, built as `{major, minor}`.
  //!
  //! @groupheader{Header file}
  //! @code
  //! #include <meatballs/version.hpp>
  //! @endcode
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/version.cpp,snippet}
  //====================================================================================================================
  struct version_type
  {
    //! The major number
    int                   major;

    //! The minor number
    int                   minor;

    //! @brief Compares two versions, the major numbers first
    friend constexpr auto operator<=>(version_type, version_type) = default;
  };

  //================================================================================================
  //! @defgroup meatballs_version version
  //! @ingroup meatballs_configuration
  //! @brief The library's major and minor version numbers
  //================================================================================================
  //! @ingroup meatballs_version
  //!
  //! The value is the version of the included headers.
  //!
  //! @groupheader{Header file}
  //! @code
  //! #include <meatballs/version.hpp>
  //! @endcode
  //!
  //! @groupheader{Declaration}
  //! @code
  //! namespace mbs
  //! {
  //!   inline constexpr version_type version;
  //! }
  //! @endcode
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/version.cpp,snippet}
  //================================================================================================
  inline constexpr version_type version {0, 1};

  //================================================================================================
  //! @defgroup meatballs_codename codename
  //! @ingroup meatballs_configuration
  //! @brief The library release name
  //================================================================================================
  //! @ingroup meatballs_codename
  //!
  //! The name is empty before the first release.
  //!
  //! @groupheader{Header file}
  //! @code
  //! #include <meatballs/version.hpp>
  //! @endcode
  //!
  //! @groupheader{Declaration}
  //! @code
  //! namespace mbs
  //! {
  //!   inline constexpr char const* codename;
  //! }
  //! @endcode
  //================================================================================================
  inline constexpr char const*  codename = "";
}
