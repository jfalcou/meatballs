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
  //! @defgroup meatballs_spr2 mbs::spr2
  //! @ingroup meatballs_level2
  //! @brief Performs a rank-two update of a symmetric packed matrix.
  //================================================================================================
  //! @ingroup meatballs_spr2
  //!
  //! Computes \f$A \leftarrow \alpha x y^T + \alpha y x^T + A\f$ for the symmetric matrix \f$A\f$
  //! given by its packed triangle `a`.
  //!
  //! \f[ a_{ij} \leftarrow a_{ij} + \alpha\, (x_i\, y_j + y_i\, x_j), \qquad 0 \leq j \leq i < n,
  //!     \f]
  //! for mbs::lower. With mbs::upper, the indices run over \f$j \geq i\f$.
  //!
  //! The routine reads and writes the triangle that mbs::lower or mbs::upper selects in a view
  //! built by mbs::packed. For an n-by-n matrix, the packed storage contains the n(n + 1)/2
  //! elements of the triangle. They are stored column by column, or row by row in row-major order.
  //!
  //! When `alpha` is zero, the routine does not read `x`, `y`, or `a`.
  //!
  //! The routine performs \f$2n(n + 1)\f$ operations, two fused multiply-adds per element of the
  //! packed triangle.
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
  //!   void spr2(value_t<X> alpha, X const& x, Y const& y, triangle<S, P> const& a);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `alpha`: scale factor of the update.
  //! - `x`, `y`: update vectors, with \f$n\f$ elements each.
  //! - `a`: packed triangle to update, built by mbs::packed.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: spr2](https://www.netlib.org/lapack/explore-html/de/ddd/group__hpr2.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level2/spr2.cpp}
  //================================================================================================
  template<strided_vector X, strided_vector Y, typename S, uplo P>
    requires(detail::is_packed_view<S> && detail::writable_storage<S> &&
             detail::same_element<X, Y> && detail::storage_of<S, X>)
  void spr2(value_t<X> alpha, X const& x, Y const& y, triangle<S, P> const& a)
  {
    detail::symmetric_rank<P>(alpha, a.storage, x, y);
  }
}
