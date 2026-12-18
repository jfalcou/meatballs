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
  //! @brief Adds a symmetric rank-one update to a symmetric matrix.
  //================================================================================================
  //! @ingroup meatballs_syr
  //!
  //! Computes \f$A \leftarrow \alpha x x^T + A\f$ for the symmetric matrix \f$A\f$ given by its
  //! triangle `a`.
  //!
  //! The routine reads and writes the triangle that mbs::lower or mbs::upper selects in a matrix
  //! view. Of the n by n elements of the view, the routine updates the n(n + 1)/2 that lie in the
  //! triangle, and leaves the elements outside it unchanged.
  //!
  //! When `alpha` is zero, the routine reads neither the vectors nor `a`.
  //!
  //! The size of `x` is the number of rows of the matrix.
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
  //! - `alpha`: scale of the update.
  //! - `x`: vector of the update.
  //! - `a`: triangle of the matrix to update.
  //!
  //! @groupheader{Example}
  //! @snippet doc/level2/syr.cpp snippet
  //================================================================================================
  template<strided_vector X, typename S, uplo P>
    requires(detail::is_matrix_view<S> && detail::writable_storage<S> && detail::storage_of<S, X>)
  void syr(value_t<X> alpha, X const& x, triangle<S, P> const& a)
  {
    detail::symmetric_rank<P>(alpha, a.storage, x);
  }
}
