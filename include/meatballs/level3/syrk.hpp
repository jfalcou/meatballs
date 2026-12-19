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
  //! @defgroup meatballs_syrk mbs::syrk
  //! @ingroup meatballs_level3
  //! @brief Performs a rank-k update of a symmetric matrix.
  //================================================================================================
  //! @ingroup meatballs_syrk
  //!
  //! Computes \f$C \leftarrow \alpha A A^T + \beta C\f$ for a matrix `a` of n rows and k columns,
  //! and the symmetric matrix of n rows and columns whose triangle is `c`. Passing
  //! @ref mbs::transpose "mbs::transpose(a)" in place of `a` computes
  //! \f$C \leftarrow \alpha A^T A + \beta C\f$, where `c` has k rows and columns.
  //!
  //! Only the triangle that mbs::lower or mbs::upper selects in a matrix view is read and written,
  //! and the elements outside it are left unchanged.
  //!
  //! If `alpha` is zero, `a` is never read. If `beta` is zero, the initial content of `c` is never
  //! read.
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
  //!   template<strided_matrix A, typename S, uplo P>
  //!   void syrk(value_t<A> alpha, A const& a, value_t<A> beta, triangle<S, P> const& c);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `alpha`: scale of \f$A A^T\f$.
  //! - `a`: matrix.
  //! - `beta`: scale of `c`.
  //! - `c`: triangle of the matrix to update.
  //!
  //! @groupheader{Example}
  //! @snippet doc/level3/syrk.cpp snippet
  //================================================================================================
  template<strided_matrix A, typename S, uplo P>
    requires(detail::is_matrix_view<S> && detail::writable_storage<S> && detail::storage_of<S, A>)
  void syrk(value_t<A> alpha, A const& a, value_t<A> beta, triangle<S, P> const& c)
  {
    using T       = value_t<A>;
    auto const ma = as_matrix(a);
    auto const mc = c.storage;
    MEATBALLS_ASSUME(mc.rows() == mc.cols() && ma.rows() == mc.rows());
    if(mc.rows() == 0 || ((alpha == T(0) || ma.cols() == 0) && beta == T(1))) return;
    detail::syrk<P, T>(alpha, detail::read_only(ma), beta, mc);
  }
}
