//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <meatballs/level1/common.hpp>

#include <span>

namespace mbs
{
  //================================================================================================
  //! @defgroup meatballs_rotm mbs::rotm
  //! @ingroup meatballs_level1
  //! @brief Applies a modified Givens rotation to two vectors.
  //================================================================================================
  //! @ingroup meatballs_rotm
  //!
  //! Applies the 2 by 2 matrix \f$H\f$, encoded in `param`, to each pair of elements of `x` and `y`
  //! that share an index.
  //!
  //! The first element of `param` is a flag that selects the form of the matrix, and the four
  //! following elements give h11, h21, h12, and h22 in that order. The flag takes the following
  //! values:
  //!
  //! - -2 denotes the identity, and the routine leaves both vectors unchanged.
  //! - -1 denotes a matrix whose four elements are read from `param`.
  //! - 0 denotes a matrix whose diagonal elements are 1, with h21 and h12 read from `param`.
  //! - 1 denotes a matrix with h12 = 1 and h21 = -1, whose h11 and h22 are read from
  //!   `param`.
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
  //!   void rotm(X const& x, Y const& y, std::span<value_t<X> const, 5> param);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `x`, `y`: vectors to rotate.
  //! - `param`: flag and elements of \f$H\f$.
  //!
  //! @groupheader{Example}
  //! @snippet doc/level1/rotm.cpp snippet
  //================================================================================================
  template<writable_vector X, writable_vector Y>
    requires detail::same_element<X, Y>
  void rotm(X const& x, Y const& y, std::span<value_t<X> const, 5> param)
  {
    MEATBALLS_ASSUME(as_vector(x).size() == as_vector(y).size());
    using T      = value_t<X>;
    T const flag = param[ 0 ];
    if(flag == T(-2)) return;

    T h11 = 1, h12 = 1, h21 = -1, h22 = 1;
    if(flag < T(0))
    {
      h11 = param[ 1 ];
      h21 = param[ 2 ];
      h12 = param[ 3 ];
      h22 = param[ 4 ];
    }
    else if(flag == T(0))
    {
      h21 = param[ 2 ];
      h12 = param[ 3 ];
    }
    else
    {
      h11 = param[ 1 ];
      h22 = param[ 4 ];
    }

    detail::apply_rotation(as_vector(x), as_vector(y), std::array {h11, h12, h21, h22});
  }
}
