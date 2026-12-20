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
  //! @defgroup meatballs_syr mbs::syr
  //! @ingroup meatballs_level2
  //! @brief Performs a rank-one update of a symmetric matrix.
  //================================================================================================
  //! @ingroup meatballs_syr
  //!
  //! Computes \f$A \leftarrow \alpha x x^T + A\f$ for the symmetric matrix \f$A\f$ given by its
  //! triangle `a`.
  //!
  //! \f[ a_{ij} \leftarrow a_{ij} + \alpha\, x_i\, x_j, \qquad 0 \leq j \leq i < n, \f]
  //! for mbs::lower. With mbs::upper, the indices run over \f$j \geq i\f$.
  //!
  //! The routine updates only the n(n + 1)/2 elements of the triangle that mbs::lower or mbs::upper
  //! selects in an n-by-n matrix view, and leaves the elements outside it unchanged.
  //!
  //! When `alpha` is zero, the routine reads neither `x` nor `a`.
  //!
  //! The routine performs \f$n(n + 1)\f$ operations, one fused multiply-add per element of the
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
  //!   template<strided_vector X, typename S, uplo P>
  //!   void syr(value_t<X> alpha, X const& x, triangle<S, P> const& a);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `alpha`: scale factor of the update.
  //! - `x`: update vector, with \f$n\f$ elements.
  //! - `a`: triangle of the matrix to update.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: syr](https://www.netlib.org/lapack/explore-html/dc/d82/group__her.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level2/syr.cpp}
  //================================================================================================
  template<strided_vector X, typename S, uplo P>
    requires(detail::is_matrix_view<S> && detail::writable_storage<S> && detail::storage_of<S, X>)
  void syr(value_t<X> alpha, X const& x, triangle<S, P> const& a)
  {
    detail::symmetric_rank<P>(alpha, a.storage, x);
  }
}
