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
  //! @defgroup meatballs_syr2k mbs::syr2k
  //! @ingroup meatballs_level3
  //! @brief Performs a rank-2k update of a symmetric matrix.
  //================================================================================================
  //! @ingroup meatballs_syr2k
  //!
  //! Computes \f$C \leftarrow \alpha (A B^T + B A^T) + \beta C\f$ for matrices `a` and `b` of n
  //! rows and k columns, and the symmetric matrix of n rows and columns whose triangle is `c`.
  //! Passing @ref mbs::transpose "mbs::transpose(a)" and @ref mbs::transpose "mbs::transpose(b)"
  //! computes \f$C \leftarrow \alpha (A^T B + B^T A) + \beta C\f$, where `c` has k rows and
  //! columns.
  //!
  //! Only the triangle that mbs::lower or mbs::upper selects in a matrix view is read and written,
  //! and the elements outside it are left unchanged.
  //!
  //! If `alpha` is zero, neither `a` nor `b` is read. If `beta` is zero, the initial content of `c`
  //! is never read.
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
  //!   template<strided_matrix A, strided_matrix B, typename S, uplo P>
  //!   void syr2k(value_t<A> alpha, A const& a, B const& b, value_t<A> beta,
  //!     triangle<S, P> const& c);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `alpha`: scale of \f$A B^T + B A^T\f$.
  //! - `a`: first matrix.
  //! - `b`: second matrix.
  //! - `beta`: scale of `c`.
  //! - `c`: triangle of the matrix to update.
  //!
  //! @groupheader{Example}
  //! @snippet doc/level3/syr2k.cpp snippet
  //================================================================================================
  template<strided_matrix A, strided_matrix B, typename S, uplo P>
    requires(detail::is_matrix_view<S> && detail::writable_storage<S> &&
             detail::same_element<A, B> && detail::storage_of<S, A>)
  void syr2k(value_t<A> alpha, A const& a, B const& b, value_t<A> beta, triangle<S, P> const& c)
  {
    using T       = value_t<A>;
    auto const ma = as_matrix(a);
    auto const mb = as_matrix(b);
    auto const mc = c.storage;
    MEATBALLS_ASSUME(mc.rows() == mc.cols() && ma.rows() == mc.rows());
    MEATBALLS_ASSUME(mb.rows() == ma.rows() && mb.cols() == ma.cols());
    if(mc.rows() == 0 || ((alpha == T(0) || ma.cols() == 0) && beta == T(1))) return;
    detail::syr2k<P, T>(alpha, detail::read_only(ma), detail::read_only(mb), beta, mc);
  }
}
