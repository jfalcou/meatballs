//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <meatballs/level2/common.hpp>

namespace mbs
{
  //================================================================================================
  //! @defgroup meatballs_ger mbs::ger
  //! @ingroup meatballs_level2
  //! @brief Adds the outer product of two vectors to a general matrix.
  //================================================================================================
  //! @ingroup meatballs_ger
  //!
  //! Computes \f$A \leftarrow \alpha x y^T + A\f$, where \f$A\f$ is the \f$m \times n\f$ matrix
  //! `a`.
  //!
  //! \f[ a_{ij} \leftarrow a_{ij} + \alpha\, x_i\, y_j, \qquad i = 0, \ldots, m-1, \quad j = 0,
  //!     \ldots, n-1. \f]
  //!
  //! When `alpha` is zero, the routine reads neither `x` nor `a`.
  //!
  //! The routine performs \f$2mn\f$ operations, one fused multiply-add per element of \f$A\f$.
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
  //!   template<strided_vector X, strided_vector Y, writable_matrix M>
  //!   void ger(value_t<M> alpha, X const& x, Y const& y, M const& a);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `alpha`: scale factor of the outer product.
  //! - `x`: left vector of the outer product, with \f$m\f$ elements.
  //! - `y`: right vector of the outer product, with \f$n\f$ elements.
  //! - `a`: matrix to update.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: ger](https://www.netlib.org/lapack/explore-html/d8/d75/group__ger.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level2/ger.cpp}
  //================================================================================================
  template<strided_vector X, strided_vector Y, writable_matrix M>
    requires(detail::same_element<X, Y> && detail::same_element<X, M>)
  void ger(value_t<M> alpha, X const& x, Y const& y, M const& a)
  {
    using T       = value_t<M>;
    auto const A  = as_matrix(a);
    auto const m  = A.rows();
    auto const n  = A.cols();
    auto const s0 = A.stride(0);
    auto const s1 = A.stride(1);
    MEATBALLS_ASSUME(as_vector(x).size() == m && as_vector(x).stride() != 0);
    MEATBALLS_ASSUME(as_vector(y).size() == n && as_vector(y).stride() != 0);
    if(m == 0 || n == 0 || alpha == T(0)) return;
    detail::contiguous<element_t<X> const> cx(as_vector(x));
    detail::contiguous<element_t<Y> const> cy(as_vector(y));
    T const*                               px       = cx.data();
    T const*                               py       = cy.data();

    bool const                             parallel = m * n >= detail::parallel_threshold;
    if(s0 != 1 && s1 == 1)
    {
      detail::parallel_for(parallel,
                           m,
                           [ & ](std::ptrdiff_t i)
                           {
                             if(px[ i ] != T(0))
                               detail::axpy(alpha * px[ i ], py, A.data() + i * s0, n);
                           });
    }
    else
    {
      detail::parallel_for(parallel,
                           n,
                           [ & ](std::ptrdiff_t j)
                           {
                             if(py[ j ] != T(0))
                               detail::seg_update(alpha * py[ j ], px, A.data() + j * s1, s0, m);
                           });
    }
  }
}
