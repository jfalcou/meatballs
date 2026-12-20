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
  //! Computes \f$C \leftarrow \alpha A A^T + \beta C\f$, where `a` is n by k and \f$C\f$ is the
  //! n-by-n symmetric matrix whose triangle is `c`. With
  //! @ref meatballs_transpose "mbs::transpose(a)", the routine computes
  //! \f$C \leftarrow \alpha A^T A + \beta C\f$, where `c` is k by k.
  //!
  //! \f[ c_{ij} \leftarrow \alpha \sum_{l=0}^{k-1} a_{il}\, a_{jl} + \beta\, c_{ij}, \qquad 0 \leq
  //!     j \leq i < n, \f]
  //! for mbs::lower. With mbs::upper, the indices run over \f$j \geq i\f$. For \f$A^T A\f$, the
  //! sum is \f$\sum_l a_{li}\, a_{lj}\f$.
  //!
  //! Only the triangle that mbs::lower or mbs::upper selects in a matrix view is read and written,
  //! and the elements outside it are left unchanged.
  //!
  //! When `alpha` is zero, the routine does not read `a`.
  //! When `beta` is zero, the routine does not read the initial values of `c`.
  //!
  //! The routine performs \f$n(n + 1)k\f$ operations, about half as many as mbs::gemm on the same
  //! operands, since only one triangle is computed.
  //!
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
  //!   template<strided_matrix A, typename S, uplo P>
  //!   void syrk(value_t<A> alpha, A const& a, value_t<A> beta, triangle<S, P> const& c);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `alpha`: scale factor of \f$A A^T\f$.
  //! - `a`: matrix.
  //! - `beta`: scale factor of `c`.
  //! - `c`: triangle of the matrix to update.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: syrk](https://www.netlib.org/lapack/explore-html/d4/d6e/group__herk.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level3/syrk.cpp}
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
