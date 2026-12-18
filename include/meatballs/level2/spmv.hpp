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
  //! @defgroup meatballs_spmv mbs::spmv
  //! @ingroup meatballs_level2
  //! @brief Multiplies a vector by a symmetric packed matrix.
  //================================================================================================
  //! @ingroup meatballs_spmv
  //!
  //! Computes \f$y \leftarrow \alpha A x + \beta y\f$ for the symmetric matrix \f$A\f$ given by its
  //! packed triangle `a`.
  //!
  //! The routine reads the triangle that mbs::lower or mbs::upper selects in a view built by
  //! mbs::packed, and no element outside it. The packed storage contains the columns of the
  //! triangle one after the other, or its rows in a row-major order, which makes n(n + 1)/2
  //! elements for an n by n matrix.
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
  //!   void spmv(value_t<Y> alpha, triangle<S, P> const& a, X const& x, value_t<Y> beta,
  //!     Y const& y);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `alpha`: scale of \f$A x\f$.
  //! - `a`: triangle of the packed matrix built by mbs::packed.
  //! - `x`: vector to multiply.
  //! - `beta`: scale of `y`.
  //! - `y`: vector to update.
  //!
  //! @groupheader{Example}
  //! @snippet doc/level2/spmv.cpp snippet
  //================================================================================================
  template<typename S, uplo P, strided_vector X, writable_vector Y>
    requires(detail::is_packed_view<S> && detail::same_element<X, Y> && detail::storage_of<S, Y>)
  void spmv(value_t<Y> alpha, triangle<S, P> const& a, X const& x, value_t<Y> beta, Y const& y)
  {
    detail::symmetric_mv<S, P>(alpha, a.storage, x, beta, y);
  }
}
