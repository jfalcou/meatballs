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
  //! Computes \f$C \leftarrow \alpha (A B^T + B A^T) + \beta C\f$, where `a` and `b` are n by k and
  //! \f$C\f$ is the n-by-n symmetric matrix whose triangle is `c`.
  //! With @ref meatballs_transpose "mbs::transpose(a)" and
  //! @ref meatballs_transpose "mbs::transpose(b)", the routine computes
  //! \f$C \leftarrow \alpha (A^T B + B^T A) + \beta C\f$, where `c` is k by k.
  //!
  //! \f[ c_{ij} \leftarrow \alpha \sum_{l=0}^{k-1} \left( a_{il}\, b_{jl} + b_{il}\, a_{jl} \right)
  //!     + \beta\, c_{ij}, \qquad 0 \leq j \leq i < n, \f]
  //! for mbs::lower. With mbs::upper, the indices run over \f$j \geq i\f$. For \f$A^T B + B^T A\f$,
  //! the sum is \f$\sum_l (a_{li}\, b_{lj} + b_{li}\, a_{lj})\f$. The routine computes
  //! this sum as the product of \f$\begin{bmatrix} A & B \end{bmatrix}\f$ by
  //! \f$\begin{bmatrix} B & A \end{bmatrix}^T\f$, of depth \f$2k\f$.
  //!
  //! Only the triangle that mbs::lower or mbs::upper selects in a matrix view is read and written,
  //! and the elements outside it are left unchanged.
  //!
  //! When `alpha` is zero, the routine reads neither `a` nor `b`.
  //! When `beta` is zero, the routine does not read the initial values of `c`.
  //!
  //! The routine performs \f$2n(n + 1)k\f$ operations.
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
  //!   template<strided_matrix A, strided_matrix B, typename S, uplo P>
  //!   void syr2k(value_t<A> alpha, A const& a, B const& b, value_t<A> beta,
  //!     triangle<S, P> const& c);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `alpha`: scale factor of \f$A B^T + B A^T\f$.
  //! - `a`: first matrix.
  //! - `b`: second matrix.
  //! - `beta`: scale factor of `c`.
  //! - `c`: triangle of the matrix to update.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: syr2k](https://www.netlib.org/lapack/explore-html/d8/d94/group__her2k.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level3/syr2k.cpp}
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
