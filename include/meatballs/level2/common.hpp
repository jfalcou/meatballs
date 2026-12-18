//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <meatballs/detail/level2.hpp>
#include <meatballs/level1/common.hpp>

#include <type_traits>

namespace mbs::detail
{
  template<typename S> inline constexpr bool is_matrix_view                 = false;
  template<typename T> inline constexpr bool is_matrix_view<matrix_view<T>> = true;
  template<typename S> inline constexpr bool is_band_view                   = false;
  template<typename T> inline constexpr bool is_band_view<band_view<T>>     = true;
  template<typename S> inline constexpr bool is_packed_view                 = false;
  template<typename T> inline constexpr bool is_packed_view<packed_view<T>> = true;

  template<typename S, typename V>
  concept storage_of = std::same_as<std::remove_const_t<typename S::value_type>, value_t<V>>;

  template<typename S>
  concept writable_storage = !std::is_const_v<typename S::value_type>;

  constexpr uplo flip(uplo p) noexcept { return p == uplo::upper ? uplo::lower : uplo::upper; }

  template<uplo P> constexpr std::ptrdiff_t bandwidth(auto const& b) noexcept
  {
    return P == uplo::upper ? b.upper_bandwidth() : b.lower_bandwidth();
  }

  template<typename S> constexpr bool is_square(S const& s) noexcept
  {
    if constexpr(is_packed_view<S>) return true;
    else return s.rows() == s.cols();
  }

  template<typename S> constexpr std::ptrdiff_t order_of(S const& s) noexcept
  {
    if constexpr(is_packed_view<S>) return s.size();
    else return s.rows();
  }

  template<uplo P, typename S> auto strided_of(S const& s) noexcept
  {
    struct strided
    {
      typename S::value_type* origin;
      std::ptrdiff_t          k, s0, s1;
    };
    if constexpr(is_band_view<S>)
      return strided {s.origin(), bandwidth<P>(s), s.step(0), s.step(1)};
    else return strided {s.data(), s.rows(), s.stride(0), s.stride(1)};
  }

  template<uplo P, typename S, typename F> void with_symmetric(S const& s, F&& f)
  {
    using T = typename S::value_type;
    if constexpr(is_packed_view<S>)
    {
      auto n = s.size();
      if(s.order() == layout::col_major)
        f.template operator()<P>(packed_storage<T, P, layout::col_major> {s.data(), n}, n, 1);
      else
        f.template operator()<flip(P)>(
            packed_storage<T, flip(P), layout::col_major> {s.data(), n}, n, 1);
    }
    else
    {
      auto const [ origin, k, s0, s1 ] = strided_of<P>(s);
      if(s0 != 1 && s1 == 1)
        f.template operator()<flip(P)>(strided_storage<T> {origin, s1, s0}, k, 1);
      else f.template operator()<P>(strided_storage<T> {origin, s0, s1}, k, s0);
    }
  }

  template<uplo P, typename S, typename F> void with_triangular(S const& s, F&& f)
  {
    using T = typename S::value_type;
    if constexpr(is_packed_view<S>)
    {
      auto n = s.size();
      if(s.order() == layout::col_major)
        f.template operator()<true>(packed_storage<T, P, layout::col_major> {s.data(), n}, n, 1);
      else
        f.template operator()<false>(packed_storage<T, P, layout::row_major> {s.data(), n}, n, 1);
    }
    else
    {
      auto const [ origin, k, s0, s1 ] = strided_of<P>(s);
      if(s0 != 1 && s1 == 1)
        f.template operator()<false>(strided_storage<T> {origin, s0, s1}, k, s1);
      else f.template operator()<true>(strided_storage<T> {origin, s0, s1}, k, s0);
    }
  }

  template<uplo P, typename S, strided_vector X, strided_vector... Y>
  void symmetric_rank(value_t<X> alpha, S const& s, X const& x, Y const&... y)
  {
    using T      = value_t<X>;
    auto const n = order_of(s);
    MEATBALLS_ASSUME(is_square(s));
    MEATBALLS_ASSUME(as_vector(x).size() == n && as_vector(x).stride() != 0);
    MEATBALLS_ASSUME(((as_vector(y).size() == n && as_vector(y).stride() != 0) && ...));
    if(n == 0 || alpha == T(0)) return;
    contiguous<element_t<X> const> cx(as_vector(x));
    auto const                     cy = [ & ]
    {
      if constexpr(sizeof...(Y) == 0) return 0;
      else return contiguous<element_t<X> const>(as_vector(y)...);
    }();
    with_symmetric<P>(s,
                      [ & ]<uplo Q>(auto at, std::ptrdiff_t, std::ptrdiff_t step)
                      {
                        if constexpr(sizeof...(Y) == 0) syr<Q>(n, at, step, alpha, cx.data());
                        else syr2<Q>(n, at, step, alpha, cx.data(), cy.data());
                      });
  }

  template<typename S, uplo P, strided_vector X, writable_vector Y>
  void symmetric_mv(value_t<Y> alpha, S const& s, X const& x, value_t<Y> beta, Y const& y)
  {
    using T      = value_t<Y>;
    auto const n = order_of(s);
    MEATBALLS_ASSUME(is_square(s));
    MEATBALLS_ASSUME(as_vector(x).size() == n && as_vector(x).stride() != 0);
    MEATBALLS_ASSUME(as_vector(y).size() == n && as_vector(y).stride() != 0);
    if(n == 0 || (alpha == T(0) && beta == T(1))) return;
    contiguous<element_t<X> const> cx(as_vector(x), alpha != T(0));
    contiguous<T>                  cy(as_vector(y), beta != T(0));
    scale_y(beta, cy.data(), n);
    if(alpha != T(0))
    {
      with_symmetric<P>(s,
                        [ & ]<uplo Q>(auto at, std::ptrdiff_t k, std::ptrdiff_t step)
                        { detail::symv<Q>(n, k, at, step, alpha, cx.data(), cy.data()); });
    }
    cy.write_back();
  }

  template<bool Solve, typename S, uplo P, diagonal D, writable_vector X>
  void triangular_v(S const& s, X const& x)
  {
    using T      = value_t<X>;
    auto const n = order_of(s);
    MEATBALLS_ASSUME(is_square(s));
    MEATBALLS_ASSUME(as_vector(x).size() == n && as_vector(x).stride() != 0);
    if(n == 0) return;
    contiguous<T> cx(as_vector(x));
    with_triangular<P>(s,
                       [ & ]<bool Columns>(auto at, std::ptrdiff_t k, std::ptrdiff_t step)
                       {
                         if constexpr(Solve) detail::trsv<P, D, Columns>(n, k, at, step, cx.data());
                         else detail::trmv<P, D, Columns>(n, k, at, step, cx.data());
                       });
    cx.write_back();
  }
}
