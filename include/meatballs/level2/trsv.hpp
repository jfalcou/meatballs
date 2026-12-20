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
  //! @defgroup meatballs_trsv mbs::trsv
  //! @ingroup meatballs_level2
  //! @brief Solves a triangular system of linear equations.
  //================================================================================================
  //! @ingroup meatballs_trsv
  //!
  //! Solves the triangular system \f$A x = b\f$ in place. The vector `x` contains \f$b\f$ before
  //! the call, and the solution after it. With @ref meatballs_transpose "mbs::transpose(a)", the
  //! routine solves the transposed system.
  //!
  //! \f[ x_i \leftarrow \frac{1}{a_{ii}} \left( x_i - \sum_{j=0}^{i-1} a_{ij}\, x_j \right), \qquad
  //!     i = 0, \ldots, n-1, \f]
  //! the forward substitution for mbs::lower, where each \f$x_j\f$ of the sum is already a
  //! component of the solution. With mbs::upper, the back substitution runs from \f$i = n-1\f$
  //! down, with the sum over \f$j > i\f$. With mbs::unit_diagonal, \f$a_{ii} = 1\f$.
  //!
  //! The routine does not test the matrix for singularity, and a zero on its diagonal gives
  //! infinite or NaN elements in the solution.
  //!
  //! The triangle is selected by mbs::lower or mbs::upper in a matrix view. With
  //! mbs::unit_diagonal, the diagonal is taken as ones and is not read.
  //!
  //! The routine performs \f$n^2\f$ operations. When the columns of the triangle are contiguous,
  //! the routine skips column \f$j\f$ if \f$x_j\f$ is zero, as the reference BLAS does. A NaN or an
  //! infinity in that column is then not added to \f$x\f$.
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
  //!   void trsv(triangle<S, P, D> const& a, X const& x);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `a`: triangle of the matrix.
  //! - `x`: right-hand side of \f$n\f$ elements, replaced by the solution.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: trsv](https://www.netlib.org/lapack/explore-html/dd/dc3/group__trsv.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level2/trsv.cpp}
  //================================================================================================
  template<typename S, uplo P, diagonal D, writable_vector X>
    requires(detail::is_matrix_view<S> && detail::storage_of<S, X>)
  void trsv(triangle<S, P, D> const& a, X const& x)
  {
    detail::triangular_v<true, S, P, D>(a.storage, x);
  }
}
