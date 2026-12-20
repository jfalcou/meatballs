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
  //! @brief Applies a modified Givens transformation to two vectors.
  //================================================================================================
  //! @ingroup meatballs_rotm
  //!
  //! Applies the 2-by-2 matrix \f$H\f$ encoded in `param` to each pair of elements of `x` and `y`
  //! with the same index.
  //!
  //! \f[ \begin{pmatrix} x_i \\ y_i \end{pmatrix} \leftarrow \begin{pmatrix} h_{11} & h_{12}
  //!     \\ h_{21} & h_{22} \end{pmatrix} \begin{pmatrix} x_i \\ y_i \end{pmatrix}, \qquad i = 0,
  //!     \ldots, n-1. \f]
  //!
  //! The first element of `param` is a flag that selects the form of the matrix, and the four
  //! following elements give \f$h_{11}\f$, \f$h_{21}\f$, \f$h_{12}\f$, and \f$h_{22}\f$ in that
  //! order. The flag takes the following values:
  //!
  //! - The flag -2 denotes the identity, and the routine leaves both vectors unchanged.
  //! - The flag -1 denotes a matrix whose four elements are read from `param`.
  //! - The flag 0 denotes a matrix with \f$h_{11} = h_{22} = 1\f$, whose \f$h_{21}\f$ and
  //!   \f$h_{12}\f$ are read from `param`.
  //! - The flag 1 denotes a matrix with \f$h_{12} = 1\f$ and \f$h_{21} = -1\f$, whose
  //!   \f$h_{11}\f$ and \f$h_{22}\f$ are read from `param`.
  //!
  //! The routine performs at most \f$6n\f$ operations, and fewer when the flag fixes elements of
  //! \f$H\f$ to 0 or 1.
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
  //! - `x`, `y`: vectors to transform, of the same size.
  //! - `param`: flag and elements of \f$H\f$.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: rotm](https://www.netlib.org/lapack/explore-html/dc/d23/group__rotm.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level1/rotm.cpp}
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
