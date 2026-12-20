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
  //! `c` is m by n. With @ref meatballs_transpose "mbs::transpose(a)" and
  //! @ref meatballs_transpose "mbs::transpose(b)", the routine multiplies by the transposed
  //! matrices.
  //!
  //! \f[ c_{ij} \leftarrow \alpha \sum_{l=0}^{k-1} a_{il}\, b_{lj} + \beta\, c_{ij}, \qquad i = 0,
  //!     \ldots, m-1, \quad j = 0, \ldots, n-1, \f]
  //! where \f$a_{il}\f$ and \f$b_{lj}\f$ are the elements of \f$\mathrm{op}(A)\f$ and
  //! \f$\mathrm{op}(B)\f$, and \f$\mathrm{op}(X)\f$ is \f$X^T\f$ for a view built by
  //! mbs::transpose and \f$X\f$ otherwise.
  //!
  //! When `alpha` is zero, the routine reads neither `a` nor `b`.
  //! When `beta` is zero, the routine does not read the initial values of `c`.
  //!
  //! The routine performs \f$2mnk\f$ operations on \f$mk + kn + mn\f$ elements.
  //!
  //! Above \f$64^3\f$ multiply-adds, the sum over \f$l\f$ is computed in blocks of 256 terms with
  //! AVX2 and 512 with AVX-512 and NEON. The block size is the [blocking](@ref math-level3) depth
  //! \f$k_c\f$.
  //! Each sum is computed in a different order than in the reference BLAS and can be rounded
  //! differently.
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
  //! - `alpha`: scale factor of \f$A B\f$.
  //! - `a`: left matrix.
  //! - `b`: right matrix.
  //! - `beta`: scale factor of `c`.
  //! - `c`: matrix to update.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: gemm](https://www.netlib.org/lapack/explore-html/dd/d09/group__gemm.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level3/gemm.cpp}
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
