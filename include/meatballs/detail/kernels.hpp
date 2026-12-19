//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

//! @file
//! Kernels on contiguous segments shared by the routines, and the loops that split a work among
//! the threads of OpenMP above a size.

#include <meatballs/views.hpp>

#include <eve/module/core.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <type_traits>
#include <utility>

#if defined(_OPENMP)
#include <omp.h>
#endif

namespace mbs::detail
{
  inline constexpr std::ptrdiff_t parallel_threshold = 1 << 16;
  inline constexpr std::ptrdiff_t vector_threshold   = 1 << 15;
  inline constexpr std::ptrdiff_t vector_blocks      = 64;

  template<typename F> void       parallel_for(bool parallel, std::ptrdiff_t n, F const& f) noexcept
  {
#if defined(_OPENMP)
    if(parallel)
    {
#pragma omp parallel for schedule(static)
      for(std::ptrdiff_t i = 0; i < n; ++i) f(i);
      return;
    }
#else
    static_cast<void>(parallel);
#endif
    for(std::ptrdiff_t i = 0; i < n; ++i) f(i);
  }

  template<typename T, typename F>
  void
  parallel_for_shared(bool parallel, std::ptrdiff_t n, T const* x, std::ptrdiff_t len, F const& f)
  {
#if defined(_OPENMP)
    if(parallel)
    {
      constexpr std::ptrdiff_t line = 64 / sizeof(T);
#pragma omp parallel
      {
        std::unique_ptr<T[]> const copy(new T[ std::size_t(len + line) ]);
        auto const                 address = reinterpret_cast<std::uintptr_t>(copy.get());
        T* const                   own     = copy.get() + (64 - address % 64) % 64 / sizeof(T);
        std::copy(x, x + len, own);
#pragma omp for schedule(static)
        for(std::ptrdiff_t i = 0; i < n; ++i) f(i, static_cast<T const*>(own));
      }
      return;
    }
#else
    static_cast<void>(parallel);
    static_cast<void>(len);
#endif
    for(std::ptrdiff_t i = 0; i < n; ++i) f(i, x);
  }

  constexpr std::ptrdiff_t block_size(std::ptrdiff_t n) noexcept
  {
    return ((n + vector_blocks - 1) / vector_blocks + 63) & ~std::ptrdiff_t(63);
  }

  template<std::ptrdiff_t Align, typename F>
  void split(bool parallel, std::ptrdiff_t n, F const& f) noexcept
  {
#if defined(_OPENMP)
    if(parallel)
    {
#pragma omp parallel
      {
        std::ptrdiff_t const p    = omp_get_num_threads();
        std::ptrdiff_t const t    = omp_get_thread_num();
        auto const           edge = [ & ](std::ptrdiff_t q)
        { return q == p ? n : std::min(n, (n * q / p + Align - 1) / Align * Align); };
        std::ptrdiff_t const lo = edge(t);
        std::ptrdiff_t const hi = edge(t + 1);
        if(lo < hi) f(lo, hi - lo);
      }
      return;
    }
#else
    static_cast<void>(parallel);
#endif
    f(std::ptrdiff_t(0), n);
  }

  inline void barrier(std::ptrdiff_t threads) noexcept
  {
#if defined(_OPENMP)
    if(threads > 1)
    {
#pragma omp barrier
    }
#else
    static_cast<void>(threads);
#endif
  }

  template<typename F> void team(std::ptrdiff_t threads, F const& f)
  {
#if defined(_OPENMP)
    if(threads > 1)
    {
#pragma omp parallel num_threads(int(threads))
      f(std::ptrdiff_t(omp_get_thread_num()), std::ptrdiff_t(omp_get_num_threads()));
      return;
    }
#else
    static_cast<void>(threads);
#endif
    f(std::ptrdiff_t(0), std::ptrdiff_t(1));
  }

  inline std::ptrdiff_t max_threads() noexcept
  {
#if defined(_OPENMP)
    return omp_get_max_threads();
#else
    return 1;
#endif
  }

  template<typename F> void blocked(std::ptrdiff_t n, F const& f) noexcept
  {
    split<64>(n >= vector_threshold, n, f);
  }

  template<typename R, typename F> R blocked_reduce(std::ptrdiff_t n, F const& f) noexcept
  {
    if(n < vector_threshold) return f(std::ptrdiff_t(0), n);
    std::ptrdiff_t const         step = block_size(n);
    std::array<R, vector_blocks> part {};
    parallel_for(true,
                 vector_blocks,
                 [ & ](std::ptrdiff_t b)
                 {
                   std::ptrdiff_t const lo = b * step;
                   if(lo < n) part[ b ] = f(lo, std::min(step, n - lo));
                 });
    R r = part[ 0 ];
    for(std::ptrdiff_t b = 1; b < vector_blocks; ++b) r += part[ b ];
    return r;
  }

  template<typename T> using wide                     = eve::wide<std::remove_const_t<T>>;

  template<typename T> constexpr std::ptrdiff_t lanes = wide<T>::size();

  template<std::ptrdiff_t Q> using index_t            = std::integral_constant<std::ptrdiff_t, Q>;

  template<std::size_t K, typename F> EVE_ABI constexpr void unroll(F const& f)
  {
    if constexpr(K == 2)
    {
      f(index_t<0> {});
      f(index_t<1> {});
    }
    else
    {
      [ & ]<std::size_t... q>(std::index_sequence<q...>)
      { (f(index_t<std::ptrdiff_t(q)> {}), ...); }(std::make_index_sequence<K> {});
    }
  }

  template<std::size_t K, typename F> EVE_ABI constexpr auto generate(F const& f)
  {
    return [ & ]<std::size_t... q>(std::index_sequence<q...>)
    { return std::array {f(index_t<std::ptrdiff_t(q)> {})...}; }(std::make_index_sequence<K> {});
  }

  template<std::size_t K, std::ptrdiff_t N, typename F>
  EVE_ABI std::ptrdiff_t for_vectors(std::ptrdiff_t n, F const& f) noexcept
  {
    constexpr std::ptrdiff_t step = std::ptrdiff_t(K) * N;
    std::ptrdiff_t           i    = 0;
    for(; i + step <= n; i += step) unroll<K>([ & ](auto q) { f(q, i + q * N); });
    if constexpr(K > 1)
      for(; i + N <= n; i += N) f(index_t<0> {}, i);
    return i;
  }

  template<std::size_t Lo, std::size_t Hi, typename A> EVE_ABI auto sum_range(A const& a)
  {
    if constexpr(Hi - Lo == 1) return a[ Lo ];
    else
    {
      auto r  = sum_range<Lo, (Lo + Hi) / 2>(a);
      r      += sum_range<(Lo + Hi) / 2, Hi>(a);
      return r;
    }
  }

  template<typename V, std::size_t K> EVE_ABI V tree_sum(std::array<V, K> const& a)
  {
    return sum_range<0, K>(a);
  }

  template<typename T, std::size_t K> EVE_ABI std::array<wide<T>, K> zeros() noexcept
  {
    return generate<K>([](auto) { return wide<T>(0); });
  }

  template<typename T> EVE_ABI void axpy(T a, T const* x, T* y, std::ptrdiff_t n) noexcept
  {
    auto i = for_vectors<2, lanes<T>>(
        n,
        [ & ](auto, std::ptrdiff_t o)
        { eve::store(eve::fma(a, wide<T>(x + o), wide<T>(y + o)), y + o); });
    for(; i < n; ++i) y[ i ] += a * x[ i ];
  }

  template<std::size_t K, typename T>
  EVE_ABI void
  axpy_columns(std::array<T, K> a, std::array<T const*, K> c, T* y, std::ptrdiff_t n) noexcept
  {
    constexpr std::size_t chains = K > 1 ? 2 : 1;
    auto const            w      = generate<K>([ & ](auto q) { return wide<T>(a[ q ]); });
    auto const            step   = [ & ](auto, std::ptrdiff_t o)
    {
      auto s = zeros<T, chains>();
      s[ 0 ] = wide<T>(y + o);
      unroll<K>([ & ](auto q)
                { s[ q % chains ] = eve::fma(w[ q ], wide<T>(c[ q ] + o), s[ q % chains ]); });
      eve::store(tree_sum(s), y + o);
    };
    auto i = for_vectors<1, lanes<T>>(n, step);
    for(; i < n; ++i) unroll<K>([ & ](auto q) { y[ i ] += a[ q ] * c[ q ][ i ]; });
  }

  template<typename T> EVE_ABI T dot(T const* x, T const* y, std::ptrdiff_t n) noexcept
  {
    auto s = zeros<T, 4>();
    auto i =
        for_vectors<4, lanes<T>>(n,
                                 [ & ](auto q, std::ptrdiff_t o)
                                 { s[ q ] = eve::fma(wide<T>(x + o), wide<T>(y + o), s[ q ]); });
    T r = eve::reduce(tree_sum(s));
    for(; i < n; ++i) r += x[ i ] * y[ i ];
    return r;
  }

  template<std::size_t K, typename T>
  EVE_ABI std::array<T, K>
          dot_columns(std::array<T const*, K> c, T const* x, std::ptrdiff_t n) noexcept
  {
    auto s = zeros<T, K>();
    auto i = for_vectors<1, lanes<T>>(
        n,
        [ & ](auto, std::ptrdiff_t o)
        {
          wide<T> const v(x + o);
          unroll<K>([ & ](auto q) { s[ q ] = eve::fma(wide<T>(c[ q ] + o), v, s[ q ]); });
        });
    auto r = generate<K>([ & ](auto q) { return eve::reduce(s[ q ]); });
    for(; i < n; ++i) unroll<K>([ & ](auto q) { r[ q ] += c[ q ][ i ] * x[ i ]; });
    return r;
  }

  template<typename T> T axpy_dot(T a, T const* c, T const* x, T* y, std::ptrdiff_t n) noexcept
  {
    wide<T>    s(0);
    auto const i = for_vectors<1, lanes<T>>(n,
                                            [ & ](auto, std::ptrdiff_t j)
                                            {
                                              wide<T> const v(c + j);
                                              eve::store(eve::fma(a, v, wide<T>(y + j)), y + j);
                                              s = eve::fma(v, wide<T>(x + j), s);
                                            });
    T          r = eve::reduce(s);
    for(std::ptrdiff_t j = i; j < n; ++j)
    {
      y[ j ] = eve::fma(a, c[ j ], y[ j ]);
      r      = eve::fma(c[ j ], x[ j ], r);
    }
    return r;
  }

  template<typename T> EVE_ABI void scale(T a, T* x, std::ptrdiff_t n) noexcept
  {
    auto i = for_vectors<1, lanes<T>>(
        n, [ & ](auto, std::ptrdiff_t o) { eve::store(a * wide<T>(x + o), x + o); });
    for(; i < n; ++i) x[ i ] *= a;
  }

  template<typename T> class contiguous
  {
  public:
    using value_type = std::remove_const_t<T>;

    explicit contiguous(vector_view<T> v, bool read = true)
        : view_(v)
    {
      if(v.stride() != 1 && v.size() > 0)
      {
        buffer_.reset(new value_type[ std::size_t(v.size()) ]);
        if(read)
          for(std::ptrdiff_t i = 0; i < v.size(); ++i) buffer_[ i ] = v[ i ];
      }
    }

    value_type* data() const noexcept
    {
      return buffer_ ? buffer_.get() : const_cast<value_type*>(view_.data());
    }

    void write_back() const noexcept
    {
      if(buffer_)
        for(std::ptrdiff_t i = 0; i < view_.size(); ++i) view_[ i ] = buffer_[ i ];
    }

  private:
    vector_view<T>                view_;
    std::unique_ptr<value_type[]> buffer_;
  };
}
