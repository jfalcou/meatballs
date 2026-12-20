//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <meatballs/detail/level3.hpp>
#include <meatballs/level1/common.hpp>

namespace mbs
{
  //================================================================================================
  //! @defgroup meatballs_trsm mbs::trsm
  //! @ingroup meatballs_level3
  //! @brief Solves a triangular system of linear equations with several right-hand sides.
  //================================================================================================
  //! @ingroup meatballs_trsm
  //!
  //! Solves the triangular system \f$A X = \alpha B\f$ in place, where \f$A\f$ is the triangular
  //! matrix `a` passed before `b`. With `a` passed after `b`, the system is \f$X A = \alpha B\f$.
  //! With @ref meatballs_transpose "mbs::transpose(a)", the routine solves the transposed system.
  //! The matrix `b` contains \f$B\f$ before the call, and the solution after it.
  //!
  //! \f[ x_{ij} = \frac{1}{a_{ii}} \left( \alpha\, b_{ij} - \sum_{l=0}^{i-1} a_{il}\, x_{lj}
  //!     \right), \qquad i = 0, \ldots, m-1, \quad j = 0, \ldots, n-1, \f]
  //! the forward substitution for a lower triangle passed before `b`, applied to each column of
  //! \f$B\f$. With mbs::upper, the back substitution runs from \f$i = m-1\f$ down, with the sum
  //! over \f$l > i\f$. With `a` passed after `b`, each row of \f$X\f$ solves the corresponding row
  //! of \f$X A = \alpha B\f$. With mbs::unit_diagonal, \f$a_{ii} = 1\f$.
  //!
  //! The routine does not test the matrix for singularity, and without mbs::unit_diagonal, a zero
  //! on its diagonal gives infinite or NaN elements in the solution.
  //!
  //! Only the triangle that mbs::lower or mbs::upper selects in a matrix view is read, and the
  //! elements outside it may contain any value. With mbs::unit_diagonal, the diagonal is taken as
  //! ones and is not read.
  //!
  //! When `alpha` is zero, the routine sets `b` to zero and does not read `a`.
  //!
  //! The routine performs \f$m^2 n\f$ operations with `a` on the left, and \f$mn^2\f$ with `a` on
  //! the right.
  //!
  //! Each sum is computed in a different order than in the reference BLAS and can be rounded
  //! differently.
  //!
  //! @groupheader{Header file}
  //! @code
  //! #include <meatballs/meatballs.hpp>
  //! @endcode
  //!
  //! @groupheader{Call Signatures}
  //! @code
  //! namespace mbs
  //! {
  //!   template<typename S, uplo P, diagonal D, writable_matrix B>
  //!   void trsm(value_t<B> alpha, triangle<S, P, D> const& a, B const& b);
  //!
  //!   template<writable_matrix B, typename S, uplo P, diagonal D>
  //!   void trsm(value_t<B> alpha, B const& b, triangle<S, P, D> const& a);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `alpha`: scale factor of the right-hand sides.
  //! - `a`: triangle of the matrix, m by m on the left of `b` and n by n on its right.
  //! - `b`: right-hand sides, m by n, replaced by the solution.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: trsm](https://www.netlib.org/lapack/explore-html/d9/de5/group__trsm.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level3/trsm.cpp}
  //================================================================================================
  template<typename S, uplo P, diagonal D, writable_matrix B>
    requires(detail::is_matrix_view<S> && detail::storage_of<S, B>)
  void trsm(value_t<B> alpha, triangle<S, P, D> const& a, B const& b)
  {
    auto const mb = as_matrix(b);
    MEATBALLS_ASSUME(a.storage.rows() == a.storage.cols() && a.storage.rows() == mb.rows());
    detail::triangular<true, P, D, true, value_t<B>>(alpha, detail::read_only(a.storage), mb);
  }

  template<writable_matrix B, typename S, uplo P, diagonal D>
    requires(detail::is_matrix_view<S> && detail::storage_of<S, B>)
  void trsm(value_t<B> alpha, B const& b, triangle<S, P, D> const& a)
  {
    auto const mb = as_matrix(b);
    MEATBALLS_ASSUME(a.storage.rows() == a.storage.cols() && a.storage.rows() == mb.cols());
    detail::triangular<true, P, D, false, value_t<B>>(alpha, detail::read_only(a.storage), mb);
  }
}
