//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <meatballs/level2/common.hpp>

namespace mbs
{
  //================================================================================================
  //! @defgroup meatballs_symv mbs::symv
  //! @ingroup meatballs_level2
  //! @brief Multiplies a vector by a symmetric matrix.
  //================================================================================================
  //! @ingroup meatballs_symv
  //!
  //! Computes \f$y \leftarrow \alpha A x + \beta y\f$ for the symmetric matrix \f$A\f$ given by its
  //! triangle `a`.
  //!
  //! The routine reads the triangle that mbs::lower or mbs::upper selects in a matrix view. Of the
  //! n by n elements of the view, the routine reads the n(n + 1)/2 that lie in the triangle, and
  //! the elements outside it may contain any value.
  //!
  //! When `alpha` is zero, the routine reads neither `a` nor `x`.
  //!
  //! When `beta` is zero, the routine does not read the initial content of `y`.
  //!
  //! The size of `x` and of `y` is the number of rows of the matrix.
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
  //!   template<typename S, uplo P, strided_vector X, writable_vector Y>
  //!   void symv(value_t<Y> alpha, triangle<S, P> const& a, X const& x, value_t<Y> beta,
  //!     Y const& y);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `alpha`: scale of \f$A x\f$.
  //! - `a`: triangle of the matrix.
  //! - `x`: vector to multiply.
  //! - `beta`: scale of `y`.
  //! - `y`: vector to update.
  //!
  //! @groupheader{Example}
  //! @snippet doc/level2/symv.cpp snippet
  //================================================================================================
  template<typename S, uplo P, strided_vector X, writable_vector Y>
    requires(detail::is_matrix_view<S> && detail::same_element<X, Y> && detail::storage_of<S, Y>)
  void symv(value_t<Y> alpha, triangle<S, P> const& a, X const& x, value_t<Y> beta, Y const& y)
  {
    detail::symmetric_mv<S, P>(alpha, a.storage, x, beta, y);
  }
}
