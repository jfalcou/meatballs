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
  //! @defgroup meatballs_tbsv mbs::tbsv
  //! @ingroup meatballs_level2
  //! @brief Solves a triangular band system of linear equations.
  //================================================================================================
  //! @ingroup meatballs_tbsv
  //!
  //! Solves the triangular band system \f$A x = b\f$ in place. The vector `x` contains \f$b\f$
  //! before the call, and the solution after it. With @ref meatballs_transpose "mbs::transpose(a)",
  //! the routine solves the transposed system.
  //!
  //! \f[ x_i \leftarrow \frac{1}{a_{ii}} \left( x_i - \sum_{j=\max(0,\, i-k)}^{i-1} a_{ij}\, x_j
  //!     \right), \qquad i = 0, \ldots, n-1, \f]
  //! the forward substitution for mbs::lower, where \f$k\f$ is `kl`. With mbs::upper, \f$k\f$ is
  //! `ku` and the back substitution runs from \f$i = n-1\f$ down, with the sum over
  //! \f$i < j \leq \min(n-1,\, i+k)\f$. With mbs::unit_diagonal, \f$a_{ii} = 1\f$.
  //!
  //! The routine does not test the matrix for singularity, and a zero on its diagonal gives
  //! infinite or NaN elements in the solution.
  //!
  //! The triangle is selected by mbs::lower or mbs::upper in a view built by mbs::band. With
  //! mbs::upper, it has the `ku` diagonals above the main one, and with mbs::lower the `kl`
  //! diagonals below it. With mbs::unit_diagonal, the diagonal is taken as ones and is not read.
  //!
  //! The routine performs at most \f$n(2k + 1)\f$ operations.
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
  //!   template<typename S, uplo P, diagonal D, writable_vector X>
  //!   void tbsv(triangle<S, P, D> const& a, X const& x);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `a`: triangle of the band matrix built by mbs::band.
  //! - `x`: right-hand side of \f$n\f$ elements, replaced by the solution.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: tbsv](https://www.netlib.org/lapack/explore-html/d4/dcd/group__tbsv.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level2/tbsv.cpp}
  //================================================================================================
  template<typename S, uplo P, diagonal D, writable_vector X>
    requires(detail::is_band_view<S> && detail::storage_of<S, X>)
  void tbsv(triangle<S, P, D> const& a, X const& x)
  {
    detail::triangular_v<true, S, P, D>(a.storage, x);
  }
}
