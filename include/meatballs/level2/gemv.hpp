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
  namespace detail
  {
    template<typename T>
    void gemv_columns(T              alpha,
                      T const*       c,
                      std::ptrdiff_t ld,
                      T const*       x,
                      std::ptrdiff_t n,
                      T              beta,
                      T*             y,
                      std::ptrdiff_t len) noexcept
    {
      constexpr auto       N    = lanes<T>;
      std::ptrdiff_t const full = len - len % N;
      scale_y(beta, y, len);
      auto const pass = [ & ]<std::size_t K>(std::ptrdiff_t j)
      {
        axpy_columns<K>(generate<K>([ & ](auto q) { return alpha * x[ j + q ]; }),
                        generate<K>([ & ](auto q) -> T const* { return c + (j + q) * ld; }),
                        y,
                        full);
      };
      std::ptrdiff_t j = 0;
      for(; j + 8 <= n; j += 8) pass.template operator()<8>(j);
      if(j + 4 <= n)
      {
        pass.template operator()<4>(j);
        j += 4;
      }
      for(; j < n; ++j) pass.template operator()<1>(j);
      for(std::ptrdiff_t i = full; i < len; ++i)
      {
        T s = 0;
        for(std::ptrdiff_t q = 0; q < n; ++q) s += c[ i + q * ld ] * x[ q ];
        y[ i ] += alpha * s;
      }
    }

    template<typename T> void gemv(T alpha, matrix_view<T const> a, T const* x, T beta, T* y)
    {
      auto const m  = a.rows();
      auto const n  = a.cols();
      auto const s0 = a.stride(0);
      auto const s1 = a.stride(1);
      if(alpha == T(0)) return scale_y(beta, y, m);

      if(s0 == 1)
      {
        split<64 / sizeof(T)>(m * n >= parallel_threshold,
                              m,
                              [ & ](std::ptrdiff_t lo, std::ptrdiff_t len)
                              { gemv_columns(alpha, a.data() + lo, s1, x, n, beta, y + lo, len); });
      }
      else if(s1 == 1)
      {
        std::ptrdiff_t const nb = (m + panel - 1) / panel;
        parallel_for_shared(
            m * n >= parallel_threshold,
            nb,
            x,
            n,
            [ & ](std::ptrdiff_t b, T const* v)
            {
              std::ptrdiff_t const i = panel * b;
              if(i + panel <= m)
              {
                auto const t = dot_columns<panel>(
                    generate<panel>([ & ](auto q) -> T const* { return a.data() + (i + q) * s0; }),
                    v,
                    n);
                unroll<panel>([ & ](auto q) { combine(alpha, t[ q ], beta, y[ i + q ]); });
              }
              else
              {
                for(std::ptrdiff_t q = i; q < m; ++q)
                  combine(alpha, dot(a.data() + q * s0, v, n), beta, y[ q ]);
              }
            });
      }
      else
      {
        scale_y(beta, y, m);
        for(std::ptrdiff_t j = 0; j < n; ++j)
          for(std::ptrdiff_t i = 0; i < m; ++i) y[ i ] += alpha * x[ j ] * a(i, j);
      }
    }
  }

  //================================================================================================
  //! @defgroup meatballs_gemv mbs::gemv
  //! @ingroup meatballs_level2
  //! @brief Multiplies a general matrix by a vector.
  //================================================================================================
  //! @ingroup meatballs_gemv
  //!
  //! Computes \f$y \leftarrow \alpha A x + \beta y\f$, where \f$A\f$ is the \f$m \times n\f$ matrix
  //! `a`. With @ref meatballs_transpose "mbs::transpose(a)", the routine computes the product with
  //! \f$A^T\f$, and `x` has \f$m\f$ elements and `y` \f$n\f$.
  //!
  //! \f[ y_i \leftarrow \alpha \sum_{j=0}^{n-1} a_{ij}\, x_j + \beta\, y_i, \qquad i = 0, \ldots,
  //!     m-1, \f]
  //! and, for \f$A^T\f$, \f$y_j \leftarrow \alpha \sum_{i} a_{ij}\, x_i + \beta\, y_j\f$ for
  //! \f$j = 0, \ldots, n-1\f$.
  //!
  //! When `alpha` is zero, the routine reads neither `a` nor `x`.
  //! When `beta` is zero, the routine does not read the initial values of `y`.
  //!
  //! The routine performs \f$2mn\f$ operations, two per element of \f$A\f$.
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
  //!   template<strided_matrix M, strided_vector X, writable_vector Y>
  //!   void gemv(value_t<Y> alpha, M const& a, X const& x, value_t<Y> beta, Y const& y);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `alpha`: scale factor of \f$A x\f$.
  //! - `a`: matrix.
  //! - `x`: vector of \f$n\f$ elements to multiply.
  //! - `beta`: scale factor of `y`.
  //! - `y`: vector of \f$m\f$ elements to update.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: gemv](https://www.netlib.org/lapack/explore-html/d7/dda/group__gemv.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level2/gemv.cpp}
  //================================================================================================
  template<strided_matrix M, strided_vector X, writable_vector Y>
    requires(detail::same_element<M, X> && detail::same_element<M, Y>)
  void gemv(value_t<Y> alpha, M const& a, X const& x, value_t<Y> beta, Y const& y)
  {
    using T      = value_t<Y>;
    auto const A = as_matrix(a);
    MEATBALLS_ASSUME(as_vector(x).size() == A.cols() && as_vector(x).stride() != 0);
    MEATBALLS_ASSUME(as_vector(y).size() == A.rows() && as_vector(y).stride() != 0);
    if(A.rows() == 0 || A.cols() == 0 || (alpha == T(0) && beta == T(1))) return;
    detail::contiguous<element_t<X> const> cx(as_vector(x), alpha != T(0));
    detail::contiguous<T>                  cy(as_vector(y), beta != T(0));
    matrix_view<T const> const ca(A.data(), A.rows(), A.cols(), A.stride(0), A.stride(1));
    detail::gemv<T>(alpha, ca, cx.data(), beta, cy.data());
    cy.write_back();
  }
}
