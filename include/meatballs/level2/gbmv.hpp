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
  //! @defgroup meatballs_gbmv mbs::gbmv
  //! @ingroup meatballs_level2
  //! @brief Multiplies a vector by a band matrix.
  //================================================================================================
  //! @ingroup meatballs_gbmv
  //!
  //! Computes \f$y \leftarrow \alpha A x + \beta y\f$, where \f$A\f$ is the \f$m \times n\f$ band
  //! matrix `a` built by mbs::band, and `mbs::transpose(a)` gives \f$A^T\f$.
  //!
  //! When `alpha` is zero, the routine reads neither `a` nor `x`.
  //!
  //! When `beta` is zero, the routine does not read the initial content of `y`.
  //!
  //! `x` has \f$n\f$ elements, and `y` has \f$m\f$.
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
  //!   template<real S, strided_vector X, writable_vector Y>
  //!   void gbmv(value_t<Y> alpha, band_view<S> const& a, X const& x, value_t<Y> beta, Y const& y);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `alpha`: scale of \f$A x\f$.
  //! - `a`: band matrix.
  //! - `x`: vector to multiply.
  //! - `beta`: scale of `y`.
  //! - `y`: vector to update.
  //!
  //! @groupheader{Example}
  //! @snippet doc/level2/gbmv.cpp snippet
  //================================================================================================
  template<real S, strided_vector X, writable_vector Y>
    requires(detail::same_element<X, Y> && std::same_as<std::remove_const_t<S>, value_t<Y>>)
  void gbmv(value_t<Y> alpha, band_view<S> const& a, X const& x, value_t<Y> beta, Y const& y)
  {
    using T       = value_t<Y>;
    auto const m  = a.rows();
    auto const n  = a.cols();
    auto const kl = a.lower_bandwidth();
    auto const ku = a.upper_bandwidth();
    auto const s0 = a.step(0);
    auto const s1 = a.step(1);
    MEATBALLS_ASSUME(as_vector(x).size() == n && as_vector(x).stride() != 0);
    MEATBALLS_ASSUME(as_vector(y).size() == m && as_vector(y).stride() != 0);
    if(m == 0 || n == 0 || (alpha == T(0) && beta == T(1))) return;
    detail::contiguous<element_t<X> const> cx(as_vector(x), alpha != T(0));
    detail::contiguous<T>                  cy(as_vector(y), beta != T(0));
    T const*                               px = cx.data();
    T*                                     py = cy.data();

    if(alpha != T(0) && s0 != 1 && s1 == 1)
    {
      for(std::ptrdiff_t i = 0; i < m; ++i)
      {
        std::ptrdiff_t const j0 = std::max<std::ptrdiff_t>(0, i - kl);
        std::ptrdiff_t const j1 = std::min(n, i + ku + 1);
        T const              t  = j1 > j0 ? detail::seg_dot(&a(i, j0), 1, px + j0, j1 - j0) : T(0);
        detail::combine(alpha, t, beta, py[ i ]);
      }
    }
    else
    {
      detail::scale_y(beta, py, m);
      if(alpha != T(0))
      {
        for(std::ptrdiff_t j = 0; j < n; ++j)
        {
          std::ptrdiff_t const i0 = std::max<std::ptrdiff_t>(0, j - ku);
          std::ptrdiff_t const i1 = std::min(m, j + kl + 1);
          if(i1 > i0) detail::seg_axpy(alpha * px[ j ], &a(i0, j), s0, py + i0, i1 - i0);
        }
      }
    }
    cy.write_back();
  }
}
