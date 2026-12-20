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
  //! \f[ \begin{pmatrix} x_i \\ y_i \end{pmatrix} \leftarrow \begin{pmatrix} c & s \\ -s & c
  //!     \end{pmatrix} \begin{pmatrix} x_i \\ y_i \end{pmatrix}, \qquad i = 0, \ldots, n-1. \f]
  //!
  //! Both new values of a pair are computed from its old values.
  //!
  //! The routine performs \f$6n\f$ operations.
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
  //! - `x`, `y`: vectors to rotate, of the same size.
  //! - `c`: cosine of the rotation.
  //! - `s`: sine of the rotation.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: rot](https://www.netlib.org/lapack/explore-html/d1/d45/group__rot.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level1/rot.cpp}
  //================================================================================================
  template<writable_vector X, writable_vector Y>
    requires detail::same_element<X, Y>
  void rot(X const& x, Y const& y, value_t<X> c, value_t<X> s)
  {
    MEATBALLS_ASSUME(as_vector(x).size() == as_vector(y).size());
    detail::apply_rotation(as_vector(x), as_vector(y), std::array {c, s, -s, c});
  }
}
