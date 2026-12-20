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
  //! @defgroup meatballs_sbmv mbs::sbmv
  //! @ingroup meatballs_level2
  //! @brief Multiplies a symmetric band matrix by a vector.
  //================================================================================================
  //! @ingroup meatballs_sbmv
  //!
  //! Computes \f$y \leftarrow \alpha A x + \beta y\f$ for the symmetric band matrix \f$A\f$ given
  //! by its triangle `a`.
  //!
  //! \f[ y_i \leftarrow \alpha \sum_{j=\max(0,\, i-k)}^{\min(n-1,\, i+k)} a_{ij}\, x_j
  //!     + \beta\, y_i, \qquad i = 0, \ldots, n-1, \f]
  //! where \f$k\f$ is the number of diagonals on either side of the main one, and
  //! \f$a_{ij} = a_{ji}\f$ is read from the triangle.
  //!
  //! The routine reads only the triangle that mbs::lower or mbs::upper selects in a view built by
  //! mbs::band. The storage given to mbs::band is in the BLAS band format: its column j contains
  //! the elements of the band in column j of the triangle.
  //! With mbs::upper, the triangle has the `ku` diagonals above the main one, and with mbs::lower
  //! the `kl` diagonals below it.
  //!
  //! When `alpha` is zero, the routine reads neither `a` nor `x`.
  //! When `beta` is zero, the routine does not read the initial values of `y`.
  //!
  //! The routine performs at most \f$2n(2k + 1)\f$ operations.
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
  //!   void sbmv(value_t<Y> alpha, triangle<S, P> const& a, X const& x, value_t<Y> beta,
  //!     Y const& y);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `alpha`: scale factor of \f$A x\f$.
  //! - `a`: triangle of the band matrix built by mbs::band.
  //! - `x`: vector of \f$n\f$ elements to multiply.
  //! - `beta`: scale factor of `y`.
  //! - `y`: vector of \f$n\f$ elements to update.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: sbmv](https://www.netlib.org/lapack/explore-html/da/dd4/group__hbmv.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level2/sbmv.cpp}
  //================================================================================================
  template<typename S, uplo P, strided_vector X, writable_vector Y>
    requires(detail::is_band_view<S> && detail::same_element<X, Y> && detail::storage_of<S, Y>)
  void sbmv(value_t<Y> alpha, triangle<S, P> const& a, X const& x, value_t<Y> beta, Y const& y)
  {
    detail::symmetric_mv<S, P>(alpha, a.storage, x, beta, y);
  }
}
