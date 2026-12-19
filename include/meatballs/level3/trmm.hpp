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
  //! @defgroup meatballs_trmm mbs::trmm
  //! @ingroup meatballs_level3
  //! @brief Multiplies a general matrix by a triangular matrix.
  //================================================================================================
  //! @ingroup meatballs_trmm
  //!
  //! Computes \f$B \leftarrow \alpha A B\f$ in place, where \f$A\f$ is the triangular matrix `a`
  //! placed before `b`. With `a` placed after `b`, the product is \f$\alpha B A\f$. The matrix `b`
  //! contains the operand before the call, and the product after it.
  //!
  //! Only the triangle that mbs::lower or mbs::upper selects in a matrix view is read, and the
  //! elements outside it may contain any value. A diagonal of ones is marked by mbs::unit_diagonal
  //! and never read, and @ref mbs::transpose(triangle<S, P, D> const&) "mbs::transpose(a)"
  //! multiplies by the transpose of the triangular matrix.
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
  //!   void trmm(value_t<B> alpha, triangle<S, P, D> const& a, B const& b);
  //!
  //!   template<writable_matrix B, typename S, uplo P, diagonal D>
  //!   void trmm(value_t<B> alpha, B const& b, triangle<S, P, D> const& a);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `alpha`: scale of the product.
  //! - `a`: triangle of the matrix.
  //! - `b`: general matrix, replaced by the product.
  //!
  //! @groupheader{Example}
  //! @snippet doc/level3/trmm.cpp snippet
  //================================================================================================
  template<typename S, uplo P, diagonal D, writable_matrix B>
    requires(detail::is_matrix_view<S> && detail::storage_of<S, B>)
  void trmm(value_t<B> alpha, triangle<S, P, D> const& a, B const& b)
  {
    auto const mb = as_matrix(b);
    MEATBALLS_ASSUME(a.storage.rows() == a.storage.cols() && a.storage.rows() == mb.rows());
    detail::triangular<false, P, D, true, value_t<B>>(alpha, detail::read_only(a.storage), mb);
  }

  template<writable_matrix B, typename S, uplo P, diagonal D>
    requires(detail::is_matrix_view<S> && detail::storage_of<S, B>)
  void trmm(value_t<B> alpha, B const& b, triangle<S, P, D> const& a)
  {
    auto const mb = as_matrix(b);
    MEATBALLS_ASSUME(a.storage.rows() == a.storage.cols() && a.storage.rows() == mb.cols());
    detail::triangular<false, P, D, false, value_t<B>>(alpha, detail::read_only(a.storage), mb);
  }
}
