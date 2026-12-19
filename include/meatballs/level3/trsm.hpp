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
  //! matrix `a` placed before `b`. With `a` placed after `b`, the system is \f$X A = \alpha B\f$.
  //! The matrix `b` contains \f$B\f$ before the call, and the solution after it.
  //!
  //! The matrix is never tested for singularity, and a zero on a diagonal that mbs::unit_diagonal
  //! does not mark gives infinite or NaN elements.
  //!
  //! Only the triangle that mbs::lower or mbs::upper selects in a matrix view is read, and the
  //! elements outside it may contain any value. A diagonal of ones is marked by mbs::unit_diagonal
  //! and never read, and @ref mbs::transpose(triangle<S, P, D> const&) "mbs::transpose(a)" solves
  //! with the transpose of the triangular matrix.
  //!
  //! If `alpha` is zero, `b` is set to zero and `a` is never read.
  //!
  //! The triangle is n by n, where n is the number of rows of `b` on the left and its number of
  //! columns on the right.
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
  //! - `alpha`: scale of the right-hand sides.
  //! - `a`: triangle of the matrix.
  //! - `b`: right-hand sides, replaced by the solution.
  //!
  //! @groupheader{Example}
  //! @snippet doc/level3/trsm.cpp snippet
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
