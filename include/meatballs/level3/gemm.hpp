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
  //! @defgroup meatballs_gemm mbs::gemm
  //! @ingroup meatballs_level3
  //! @brief Multiplies two general matrices.
  //================================================================================================
  //! @ingroup meatballs_gemm
  //!
  //! Computes \f$C \leftarrow \alpha A B + \beta C\f$, where `a` is m by k, `b` is k by n, and
  //! `c` is m by n. @ref mbs::transpose "mbs::transpose(a)" and
  //! @ref mbs::transpose "mbs::transpose(b)" give the transposes.
  //!
  //! If `alpha` is zero, neither `a` nor `b` is read.
  //!
  //! If `beta` is zero, the initial content of `c` is never read.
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
  //!   template<strided_matrix A, strided_matrix B, writable_matrix C>
  //!   void gemm(value_t<C> alpha, A const& a, B const& b, value_t<C> beta, C const& c);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `alpha`: scale of \f$A B\f$.
  //! - `a`: left matrix.
  //! - `b`: right matrix.
  //! - `beta`: scale of `c`.
  //! - `c`: matrix to update.
  //!
  //! @groupheader{Example}
  //! @snippet doc/level3/gemm.cpp snippet
  //================================================================================================
  template<strided_matrix A, strided_matrix B, writable_matrix C>
    requires(detail::same_element<A, C> && detail::same_element<B, C>)
  void gemm(value_t<C> alpha, A const& a, B const& b, value_t<C> beta, C const& c)
  {
    using T       = value_t<C>;
    auto const ma = as_matrix(a);
    auto const mb = as_matrix(b);
    auto const mc = as_matrix(c);
    MEATBALLS_ASSUME(ma.rows() == mc.rows() && mb.cols() == mc.cols() && ma.cols() == mb.rows());
    if(mc.rows() == 0 || mc.cols() == 0 || ((alpha == T(0) || ma.cols() == 0) && beta == T(1)))
      return;
    detail::gemm<T>(
        alpha,
        matrix_view<T const>(ma.data(), ma.rows(), ma.cols(), ma.stride(0), ma.stride(1)),
        matrix_view<T const>(mb.data(), mb.rows(), mb.cols(), mb.stride(0), mb.stride(1)),
        beta,
        mc);
  }
}
