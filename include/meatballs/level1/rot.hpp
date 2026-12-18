//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <meatballs/level1/common.hpp>

namespace mbs
{
  //================================================================================================
  //! @defgroup meatballs_rot mbs::rot
  //! @ingroup meatballs_level1
  //! @brief Applies a plane rotation to two vectors.
  //================================================================================================
  //! @ingroup meatballs_rot
  //!
  //! Computes \f$(x_i, y_i) \leftarrow (c\,x_i + s\,y_i,\ c\,y_i - s\,x_i)\f$ for every \f$i\f$,
  //! both new values computed from the old ones.
  //!
  //! `x` and `y` have the same size.
  //!
  //! @groupheader{Header file}
  //! @code
  //! #include <meatballs/meatballs.hpp>
  //! @endcode
  //!
  //! @groupheader{Call Signature}
  //! @code
  //! namespace mbs
  //! {
  //!   template<writable_vector X, writable_vector Y>
  //!   void rot(X const& x, Y const& y, value_t<X> c, value_t<X> s);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `x`, `y`: vectors to rotate.
  //! - `c`: cosine of the rotation.
  //! - `s`: sine of the rotation.
  //!
  //! @groupheader{Example}
  //! @snippet doc/level1/rot.cpp snippet
  //================================================================================================
  template<writable_vector X, writable_vector Y>
    requires detail::same_element<X, Y>
  void rot(X const& x, Y const& y, value_t<X> c, value_t<X> s)
  {
    MEATBALLS_ASSUME(as_vector(x).size() == as_vector(y).size());
    detail::apply_rotation(as_vector(x), as_vector(y), std::array {c, s, -s, c});
  }
}
