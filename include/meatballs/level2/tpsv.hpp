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
  //! @defgroup meatballs_tpsv mbs::tpsv
  //! @ingroup meatballs_level2
  //! @brief Solves a triangular packed system of linear equations.
  //================================================================================================
  //! @ingroup meatballs_tpsv
  //!
  //! Solves the triangular packed system \f$A x = b\f$ in place. The vector `x` contains \f$b\f$
  //! before the call, and the solution after it. With @ref meatballs_transpose "mbs::transpose(a)",
  //! the routine solves the transposed system.
  //!
  //! \f[ x_i \leftarrow \frac{1}{a_{ii}} \left( x_i - \sum_{j=0}^{i-1} a_{ij}\, x_j \right), \qquad
  //!     i = 0, \ldots, n-1, \f]
  //! the forward substitution for mbs::lower, with \f$a_{ij}\f$ read from the packed triangle. With
  //! mbs::upper, the back substitution runs from \f$i = n-1\f$ down, with the sum over \f$j > i\f$.
  //! With mbs::unit_diagonal, \f$a_{ii} = 1\f$.
  //!
  //! The routine does not test the matrix for singularity, and a zero on its diagonal gives
  //! infinite or NaN elements in the solution.
  //!
  //! The triangle is selected by mbs::lower or mbs::upper in a view built by mbs::packed. With
  //! mbs::unit_diagonal, the diagonal is taken as ones and is not read.
  //!
  //! The routine performs \f$n^2\f$ operations.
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
  //!   void tpsv(triangle<S, P, D> const& a, X const& x);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `a`: triangle of the packed matrix built by mbs::packed.
  //! - `x`: right-hand side of \f$n\f$ elements, replaced by the solution.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: tpsv](https://www.netlib.org/lapack/explore-html/d7/d3b/group__tpsv.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level2/tpsv.cpp}
  //================================================================================================
  template<typename S, uplo P, diagonal D, writable_vector X>
    requires(detail::is_packed_view<S> && detail::storage_of<S, X>)
  void tpsv(triangle<S, P, D> const& a, X const& x)
  {
    detail::triangular_v<true, S, P, D>(a.storage, x);
  }
}
