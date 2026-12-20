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
  //! @brief Multiplies a symmetric matrix by a vector.
  //================================================================================================
  //! @ingroup meatballs_symv
  //!
  //! Computes \f$y \leftarrow \alpha A x + \beta y\f$ for the symmetric matrix \f$A\f$ given by its
  //! triangle `a`.
  //!
  //! \f[ y_i \leftarrow \alpha \sum_{j=0}^{n-1} a_{ij}\, x_j + \beta\, y_i, \qquad i = 0, \ldots,
  //!     n-1, \f]
  //! where \f$a_{ij} = a_{ji}\f$ is read from the triangle, below the diagonal for mbs::lower and
  //! above it for mbs::upper.
  //!
  //! The routine reads only the n(n + 1)/2 elements of the triangle that mbs::lower or mbs::upper
  //! selects in an n-by-n matrix view, and the elements outside it may contain any value.
  //!
  //! When `alpha` is zero, the routine reads neither `a` nor `x`.
  //! When `beta` is zero, the routine does not read the initial values of `y`.
  //!
  //! The routine performs \f$2n^2\f$ operations. From order 363 on, each thread adds the products
  //! of its column range to a buffer of its own, so the rounding of the result depends on the
  //! number of threads.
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
  //! - `alpha`: scale factor of \f$A x\f$.
  //! - `a`: triangle of the matrix.
  //! - `x`: vector of \f$n\f$ elements to multiply.
  //! - `beta`: scale factor of `y`.
  //! - `y`: vector of \f$n\f$ elements to update.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: symv](https://www.netlib.org/lapack/explore-html/db/d17/group__hemv.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level2/symv.cpp}
  //================================================================================================
  template<typename S, uplo P, strided_vector X, writable_vector Y>
    requires(detail::is_matrix_view<S> && detail::same_element<X, Y> && detail::storage_of<S, Y>)
  void symv(value_t<Y> alpha, triangle<S, P> const& a, X const& x, value_t<Y> beta, Y const& y)
  {
    detail::symmetric_mv<S, P>(alpha, a.storage, x, beta, y);
  }
}
