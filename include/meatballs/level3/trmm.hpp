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
  //! passed before `b`. With `a` passed after `b`, the product is \f$\alpha B A\f$. With
  //! @ref meatballs_transpose "mbs::transpose(a)", the routine multiplies by the transposed matrix.
  //! The matrix `b` contains the operand before the call, and the product after it.
  //!
  //! \f[ b_{ij} \leftarrow \alpha \sum_{l=0}^{i} a_{il}\, b_{lj}, \qquad i = 0, \ldots, m-1, \quad
  //!     j = 0, \ldots, n-1, \f]
  //! for a lower triangle passed before `b`, where each sum uses the values of \f$B\f$ before the
  //! call. With mbs::upper, the sum runs over \f$l \geq i\f$. With `a` passed after `b`, the
  //! product is \f$\sum_l b_{il}\, a_{lj}\f$. With mbs::unit_diagonal, \f$a_{ii} = 1\f$.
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
  //!   void trmm(value_t<B> alpha, triangle<S, P, D> const& a, B const& b);
  //!
  //!   template<writable_matrix B, typename S, uplo P, diagonal D>
  //!   void trmm(value_t<B> alpha, B const& b, triangle<S, P, D> const& a);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `alpha`: scale factor of the product.
  //! - `a`: triangle of the matrix, m by m on the left of `b` and n by n on its right.
  //! - `b`: general matrix, m by n, replaced by the product.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: trmm](https://www.netlib.org/lapack/explore-html/dd/dab/group__trmm.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level3/trmm.cpp}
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
