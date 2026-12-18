//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

//! @file
//! Kernels of the level 2 routines on the segments of a triangle, a band, or a packed matrix. A
//! storage is an accessor to the address of the element (i, j) and the step between two elements
//! of a segment, along a column in column mode and along a row in row mode.

#include <meatballs/detail/kernels.hpp>

#include <algorithm>
#include <array>
#include <memory>
#include <type_traits>
#include <vector>

namespace mbs::detail
{
  template<typename T> using bare_t = std::remove_const_t<T>;

  template<typename T>
  void seg_axpy(bare_t<T> a, T* p, std::ptrdiff_t step, bare_t<T>* y, std::ptrdiff_t len) noexcept
  {
    if(step == 1) return axpy<bare_t<T>>(a, p, y, len);
    for(std::ptrdiff_t i = 0; i < len; ++i) y[ i ] += a * p[ i * step ];
  }

  template<typename T>
  bare_t<T> seg_dot(T* p, std::ptrdiff_t step, bare_t<T> const* x, std::ptrdiff_t len) noexcept
  {
    if(step == 1) return dot<bare_t<T>>(p, x, len);
    bare_t<T> s = 0;
    for(std::ptrdiff_t i = 0; i < len; ++i) s += p[ i * step ] * x[ i ];
    return s;
  }

  template<typename T>
  bare_t<T> seg_axpy_dot(bare_t<T>        a,
                         T*               p,
                         std::ptrdiff_t   step,
                         bare_t<T> const* x,
                         bare_t<T>*       y,
                         std::ptrdiff_t   len) noexcept
  {
    if(step == 1) return axpy_dot<bare_t<T>>(a, p, x, y, len);
    bare_t<T> s = 0;
    for(std::ptrdiff_t i = 0; i < len; ++i)
    {
      y[ i ] += a * p[ i * step ];
      s      += p[ i * step ] * x[ i ];
    }
    return s;
  }

  template<typename T>
  void seg_update(T a, T const* x, T* p, std::ptrdiff_t step, std::ptrdiff_t len) noexcept
  {
    if(step == 1) return axpy<T>(a, x, p, len);
    for(std::ptrdiff_t i = 0; i < len; ++i) p[ i * step ] += a * x[ i ];
  }

  template<typename T>
  void seg_update2(T              a,
                   T const*       x,
                   T              b,
                   T const*       z,
                   T*             p,
                   std::ptrdiff_t step,
                   std::ptrdiff_t len) noexcept
  {
    if(step == 1) return axpy_columns<2, T>({a, b}, {x, z}, p, len);
    for(std::ptrdiff_t i = 0; i < len; ++i) p[ i * step ] += a * x[ i ] + b * z[ i ];
  }

  template<typename T> struct strided_storage
  {
    T*             origin;
    std::ptrdiff_t s0, s1;
    T*             operator()(std::ptrdiff_t i, std::ptrdiff_t j) const noexcept
    {
      return origin + i * s0 + j * s1;
    }
  };

  template<typename T, uplo P, layout L> struct packed_storage
  {
    T*             ap;
    std::ptrdiff_t n;
    T*             operator()(std::ptrdiff_t i, std::ptrdiff_t j) const noexcept
    {
      if constexpr(L == layout::col_major)
      {
        if constexpr(P == uplo::upper) return ap + i + j * (j + 1) / 2;
        else return ap + (i - j) + j * (2 * n - j + 1) / 2;
      }
      else
      {
        if constexpr(P == uplo::upper) return ap + (j - i) + i * (2 * n - i + 1) / 2;
        else return ap + j + i * (i + 1) / 2;
      }
    }
  };

  struct range
  {
    std::ptrdiff_t lo, hi;
  };

  inline constexpr std::ptrdiff_t panel = 4;

  template<uplo P>
  constexpr range column_range(std::ptrdiff_t j, std::ptrdiff_t n, std::ptrdiff_t k) noexcept
  {
    if constexpr(P == uplo::upper) return {std::max<std::ptrdiff_t>(0, j - k), j + 1};
    else return {j, std::min(n, j + k + 1)};
  }

  template<uplo P, bool Columns>
  inline constexpr bool before_diagonal = (P == uplo::upper) == Columns;

  template<uplo P, bool Columns>
  constexpr range strict_range(std::ptrdiff_t j, std::ptrdiff_t n, std::ptrdiff_t k) noexcept
  {
    if constexpr(before_diagonal<P, Columns>) return {std::max<std::ptrdiff_t>(0, j - k), j};
    else return {j + 1, std::min(n, j + k + 1)};
  }

  template<bool Columns, typename At>
  auto segment(At at, std::ptrdiff_t j, std::ptrdiff_t lo) noexcept
  {
    if constexpr(Columns) return at(lo, j);
    else return at(j, lo);
  }

  template<bool Forward, typename F> void sweep(std::ptrdiff_t lo, std::ptrdiff_t hi, F const& f)
  {
    if constexpr(Forward)
      for(std::ptrdiff_t i = lo; i < hi; ++i) f(i);
    else
      for(std::ptrdiff_t i = hi - 1; i >= lo; --i) f(i);
  }

  template<uplo P, diagonal D, bool Columns, typename T, typename At>
  void trmv(std::ptrdiff_t n, std::ptrdiff_t k, At at, std::ptrdiff_t step, T* x) noexcept
  {
    auto const scaled = [ & ](std::ptrdiff_t j, T t)
    { return D == diagonal::unit ? t : t * *at(j, j); };
    sweep<P == uplo::upper>(0,
                            n,
                            [ & ](std::ptrdiff_t j)
                            {
                              auto const [ lo, hi ] = strict_range<P, Columns>(j, n, k);
                              auto const p          = segment<Columns>(at, j, lo);
                              if constexpr(Columns)
                              {
                                T const t = x[ j ];
                                if(t == T(0)) return;
                                seg_axpy(t, p, step, x + lo, hi - lo);
                                x[ j ] = scaled(j, t);
                              }
                              else x[ j ] = scaled(j, x[ j ]) + seg_dot(p, step, x + lo, hi - lo);
                            });
  }

  template<uplo P, diagonal D, bool Columns, typename T, typename At>
  void trsv(std::ptrdiff_t n, std::ptrdiff_t k, At at, std::ptrdiff_t step, T* x) noexcept
  {
    constexpr bool forward = P == uplo::lower;
    auto const     diag    = [ & ](std::ptrdiff_t i, T t)
    { return D == diagonal::unit ? t : t / *at(i, i); };
    auto const solved = [](std::ptrdiff_t q)
    { return forward ? range {0, q} : range {q + 1, panel}; };
    auto const pending = [](std::ptrdiff_t q)
    { return forward ? range {q + 1, panel} : range {0, q}; };

    auto const one = [ & ](std::ptrdiff_t j)
    {
      auto const [ lo, hi ] = strict_range<P, Columns>(j, n, k);
      auto const p          = segment<Columns>(at, j, lo);
      if constexpr(Columns)
      {
        if(x[ j ] == T(0)) return;
        x[ j ] = diag(j, x[ j ]);
        seg_axpy(-x[ j ], p, step, x + lo, hi - lo);
      }
      else x[ j ] = diag(j, x[ j ] - seg_dot(p, step, x + lo, hi - lo));
    };

    auto const block = [ & ](std::ptrdiff_t b)
    {
      auto const [ lo, hi ] = before_diagonal<P, Columns> ? range {0, b} : range {b + panel, n};
      auto const columns =
          generate<panel>([ & ](auto q) -> T const* { return segment<Columns>(at, b + q, lo); });
      if constexpr(Columns)
      {
        auto const saved = generate<panel>([ & ](auto q) { return x[ b + q ]; });
        bool       zero  = false;
        sweep<forward>(0,
                       panel,
                       [ & ](std::ptrdiff_t q)
                       {
                         zero                  = zero || x[ b + q ] == T(0);
                         x[ b + q ]            = diag(b + q, x[ b + q ]);
                         auto const [ i0, i1 ] = pending(q);
                         for(std::ptrdiff_t i = i0; i < i1; ++i)
                           x[ b + i ] -= x[ b + q ] * *at(b + i, b + q);
                       });
        if(!zero)
          axpy_columns<panel>(
              generate<panel>([ & ](auto q) { return -x[ b + q ]; }), columns, x + lo, hi - lo);
        else
        {
          unroll<panel>([ & ](auto q) { x[ b + q ] = saved[ q ]; });
          sweep<forward>(b, b + panel, one);
        }
      }
      else
      {
        auto const r = dot_columns<panel>(columns, x + lo, hi - lo);
        sweep<forward>(0,
                       panel,
                       [ & ](std::ptrdiff_t q)
                       {
                         T t                   = x[ b + q ] - r[ q ];
                         auto const [ c0, c1 ] = solved(q);
                         for(std::ptrdiff_t c = c0; c < c1; ++c)
                           t -= *at(b + q, b + c) * x[ b + c ];
                         x[ b + q ] = diag(b + q, t);
                       });
      }
    };

    std::ptrdiff_t const covered = k >= n && step == 1 ? n - n % panel : 0;
    if constexpr(forward)
    {
      for(std::ptrdiff_t b = 0; b < covered; b += panel) block(b);
      sweep<true>(covered, n, one);
    }
    else
    {
      for(std::ptrdiff_t b = n - panel; b >= n - covered; b -= panel) block(b);
      sweep<false>(0, n - covered, one);
    }
  }

  template<uplo P, std::size_t K, typename T>
  EVE_ABI std::array<T, K> symv_block(std::array<T, K>        t,
                                      std::array<T const*, K> c,
                                      T const*                x,
                                      T*                      y,
                                      std::ptrdiff_t          len,
                                      std::ptrdiff_t          d) noexcept
  {
    using W              = wide<T>;
    constexpr auto N     = lanes<T>;
    auto           s     = zeros<T, K>();
    auto const     tw    = generate<K>([ & ](auto q) { return W(t[ q ]); });
    auto const     clear = [ & ](std::ptrdiff_t i, std::ptrdiff_t m)
    { return i + m <= len && (i + m <= d || i >= d + std::ptrdiff_t(K)); };
    std::ptrdiff_t i    = 0;
    auto const     body = [ & ](auto u)
    {
      std::ptrdiff_t const o = i + u * N;
      auto const           v = W(x + o);
      auto const           a = generate<K>([ & ](auto q) { return W(c[ q ] + o); });
      auto                 w = W(y + o);
      unroll<K>([ & ](auto q) { w = eve::fma(tw[ q ], a[ q ], w); });
      eve::store(w, y + o);
      unroll<K>([ & ](auto q) { s[ q ] = eve::fma(a[ q ], v, s[ q ]); });
    };
    auto const edge = [ & ](std::ptrdiff_t o)
    {
      auto const keep = eve::keep_first(std::min<std::ptrdiff_t>(N, len - o));
      auto const v    = eve::load[ keep.else_(T(0)) ](x + o, eve::as<W> {});
      auto       w    = eve::load[ keep.else_(T(0)) ](y + o, eve::as<W> {});
      auto const row  = eve::iota(eve::as<W> {}) + T(o - d);
      auto const one  = [ & ](auto q)
      {
        auto const a = eve::load[ keep.else_(T(0)) ](c[ q ] + o, eve::as<W> {});
        auto const below =
            P == uplo::lower ? eve::is_greater(row, W(T(q))) : eve::is_less(row, W(T(q)));
        auto const along = eve::logical_or(below, eve::is_equal(row, W(T(q))));
        w                = eve::fma(tw[ q ], eve::if_else(below, a, eve::zero), w);
        s[ q ]           = eve::fma(eve::if_else(along, a, eve::zero), v, s[ q ]);
      };
      unroll<K>(one);
      eve::store[ keep ](w, y + o);
    };
    while(i < len)
    {
      if(clear(i, 2 * N))
      {
        unroll<2>(body);
        i += 2 * N;
      }
      else
      {
        if(clear(i, N)) body(index_t<0> {});
        else edge(i);
        i += N;
      }
    }
    return generate<K>([ & ](auto q) { return eve::reduce(s[ q ]); });
  }

  template<uplo P, typename T, typename At>
  void symv_columns(std::ptrdiff_t jb,
                    std::ptrdiff_t je,
                    std::ptrdiff_t n,
                    std::ptrdiff_t k,
                    At             at,
                    std::ptrdiff_t step,
                    T              alpha,
                    T const*       x,
                    T*             y) noexcept
  {
    std::ptrdiff_t j0 = jb;
    if(k >= n && step == 1)
    {
      for(; j0 + panel <= je; j0 += panel)
      {
        auto const t = generate<panel>([ & ](auto q) { return alpha * x[ j0 + q ]; });
        auto const r = [ & ]
        {
          if constexpr(P == uplo::upper)
            return symv_block<P>(
                t,
                generate<panel>([ & ](auto q) -> T const* { return at(0, j0 + q); }),
                x,
                y,
                j0 + panel,
                j0);
          else
            return symv_block<P>(
                t,
                generate<panel>([ & ](auto q) -> T const* { return at(j0, j0 + q); }),
                x + j0,
                y + j0,
                n - j0,
                0);
        }();
        unroll<panel>([ & ](auto q) { y[ j0 + q ] += alpha * r[ q ]; });
      }
    }

    for(std::ptrdiff_t j = j0; j < je; ++j)
    {
      auto const [ lo, hi ] = column_range<P>(j, n, k);
      T const t1            = alpha * x[ j ];
      T const t2  = P == uplo::upper
                        ? seg_axpy_dot(t1, at(lo, j), step, x + lo, y + lo, j - lo)
                        : seg_axpy_dot(t1, at(j + 1, j), step, x + j + 1, y + j + 1, hi - j - 1);
      y[ j ]     += t1 * *at(j, j) + alpha * t2;
    }
  }

#if defined(_OPENMP)
  template<uplo P, typename T, typename At>
  void symv_threaded(std::ptrdiff_t parts,
                     std::ptrdiff_t n,
                     std::ptrdiff_t k,
                     At             at,
                     std::ptrdiff_t step,
                     T              alpha,
                     T const*       x,
                     T*             y)
  {
    std::vector<std::ptrdiff_t> bound(std::size_t(parts + 1), n);
    bound[ 0 ]           = 0;
    double const   total = double(n) * double(n + 1) / 2;
    double         done  = 0;
    std::ptrdiff_t part  = 1;
    for(std::ptrdiff_t j = 0; j < n && part < parts; ++j)
    {
      done += P == uplo::upper ? double(j + 1) : double(n - j);
      if(done >= total * double(part) / double(parts))
        bound[ std::size_t(part++) ] = std::min(n, (j + panel) / panel * panel);
    }

    auto const rows = [ & ](std::ptrdiff_t p)
    {
      if constexpr(P == uplo::upper) return range {0, bound[ std::size_t(p + 1) ]};
      else return range {bound[ std::size_t(p) ], n};
    };

    std::unique_ptr<T[]> const partial(new T[ std::size_t((parts - 1) * n) ]);
    parallel_for(
        true,
        parts,
        [ & ](std::ptrdiff_t p)
        {
          T* const own = p == 0 ? y : partial.get() + (p - 1) * n;
          if(p > 0)
          {
            auto const [ lo, hi ] = rows(p);
            std::fill(own + lo, own + hi, T(0));
          }
          symv_columns<P>(
              bound[ std::size_t(p) ], bound[ std::size_t(p + 1) ], n, k, at, step, alpha, x, own);
        });

    for(std::ptrdiff_t p = 1; p < parts; ++p)
    {
      auto const [ lo, hi ] = rows(p);
      axpy<T>(T(1), partial.get() + (p - 1) * n + lo, y + lo, hi - lo);
    }
  }
#endif

  template<uplo P, typename T, typename At>
  void
  symv(std::ptrdiff_t n, std::ptrdiff_t k, At at, std::ptrdiff_t step, T alpha, T const* x, T* y)
  {
#if defined(_OPENMP)
    std::ptrdiff_t const parts = omp_get_max_threads();
    if(parts > 1 && k >= n && step == 1 && n * n >= 2 * parallel_threshold)
      return symv_threaded<P>(parts, n, k, at, step, alpha, x, y);
#endif
    symv_columns<P>(0, n, n, k, at, step, alpha, x, y);
  }

  template<uplo P, typename T, typename At>
  void syr(std::ptrdiff_t n, At at, std::ptrdiff_t step, T alpha, T const* x) noexcept
  {
    for(std::ptrdiff_t j = 0; j < n; ++j)
    {
      auto const [ lo, hi ] = column_range<P>(j, n, n);
      if(x[ j ] != T(0)) seg_update(alpha * x[ j ], x + lo, at(lo, j), step, hi - lo);
    }
  }

  template<uplo P, typename T, typename At>
  void syr2(std::ptrdiff_t n, At at, std::ptrdiff_t step, T alpha, T const* x, T const* y) noexcept
  {
    for(std::ptrdiff_t j = 0; j < n; ++j)
    {
      auto const [ lo, hi ] = column_range<P>(j, n, n);
      if(x[ j ] != T(0) || y[ j ] != T(0))
        seg_update2(alpha * y[ j ], x + lo, alpha * x[ j ], y + lo, at(lo, j), step, hi - lo);
    }
  }

  template<typename T> EVE_ABI void combine(T alpha, T t, T beta, T& y) noexcept
  {
    y = beta == T(0) ? alpha * t : alpha * t + beta * y;
  }

  template<typename T> void scale_y(T beta, T* y, std::ptrdiff_t n) noexcept
  {
    if(beta == T(0)) std::fill(y, y + n, T(0));
    else if(beta != T(1)) scale(beta, y, n);
  }
}
