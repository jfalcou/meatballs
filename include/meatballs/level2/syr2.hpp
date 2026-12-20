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
  //! @defgroup meatballs_syr2 mbs::syr2
  //! @ingroup meatballs_level2
  //! @brief Performs a rank-two update of a symmetric matrix.
  //================================================================================================
  //! @ingroup meatballs_syr2
  //!
  //! Computes \f$A \leftarrow \alpha x y^T + \alpha y x^T + A\f$ for the symmetric matrix \f$A\f$
  //! given by its triangle `a`.
  //!
  //! \f[ a_{ij} \leftarrow a_{ij} + \alpha\, (x_i\, y_j + y_i\, x_j), \qquad 0 \leq j \leq i < n,
  //!     \f]
  //! for mbs::lower. With mbs::upper, the indices run over \f$j \geq i\f$.
  //!
  //! The routine updates only the n(n + 1)/2 elements of the triangle that mbs::lower or mbs::upper
  //! selects in an n-by-n matrix view, and leaves the elements outside it unchanged.
  //!
  //! When `alpha` is zero, the routine does not read `x`, `y`, or `a`.
  //!
  //! The routine performs \f$2n(n + 1)\f$ operations, two fused multiply-adds per element of the
  //! triangle.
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
  //!   template<strided_vector X, strided_vector Y, typename S, uplo P>
  //!   void syr2(value_t<X> alpha, X const& x, Y const& y, triangle<S, P> const& a);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `alpha`: scale factor of the update.
  //! - `x`, `y`: update vectors, with \f$n\f$ elements each.
  //! - `a`: triangle of the matrix to update.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: syr2](https://www.netlib.org/lapack/explore-html/dd/de5/group__her2.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level2/syr2.cpp}
  //================================================================================================
  template<strided_vector X, strided_vector Y, typename S, uplo P>
    requires(detail::is_matrix_view<S> && detail::writable_storage<S> &&
             detail::same_element<X, Y> && detail::storage_of<S, X>)
  void syr2(value_t<X> alpha, X const& x, Y const& y, triangle<S, P> const& a)
  {
    detail::symmetric_rank<P>(alpha, a.storage, x, y);
  }
}
