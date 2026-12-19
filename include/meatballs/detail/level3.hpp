//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

//! @file
//! Blocked product of matrices shared by the level 3 routines, which packs the operands into blocks
//! and splits the register tiles among the threads.

#include <meatballs/detail/level2.hpp>
#include <meatballs/level2/common.hpp>

#include <algorithm>
#include <limits>
#include <new>
#include <utility>

namespace mbs::detail
{
#if defined(SPY_SIMD_IS_X86_AVX512)
  inline constexpr std::ptrdiff_t simd_registers = sizeof(void*) == 8 ? 32 : 8;
#else
  inline constexpr std::ptrdiff_t simd_registers = std::ptrdiff_t(eve::register_count::simd);
#endif

  template<typename T> struct tile
  {
    static constexpr std::ptrdiff_t vectors = 2;
    static constexpr std::ptrdiff_t mr      = vectors * lanes<T>;
    static constexpr std::ptrdiff_t nr      = (simd_registers - 2 * vectors) / vectors;
    static constexpr std::ptrdiff_t kc      = simd_registers >= 32 ? 512 : 256;
    static constexpr std::ptrdiff_t mc      = 12 * mr;
    static constexpr std::ptrdiff_t nc      = 4096 / nr * nr;
  };

  inline constexpr double product_threshold = 262144.0;

  template<typename T> struct aligned_free
  {
    void operator()(T* p) const noexcept { ::operator delete[](p, std::align_val_t(64)); }
  };

  template<typename T> using aligned_buffer = std::unique_ptr<T[], aligned_free<T>>;

  template<typename T> aligned_buffer<T> aligned(std::ptrdiff_t n)
  {
    return aligned_buffer<T>(
        static_cast<T*>(::operator new[](std::size_t(n) * sizeof(T), std::align_val_t(64))));
  }

  template<typename T, int Slot> T* scratch(std::ptrdiff_t n)
  {
    thread_local aligned_buffer<T> buffer;
    thread_local std::ptrdiff_t    size = 0;
    if(size < n)
    {
      buffer = aligned<T>(n);
      size   = n;
    }
    return buffer.get();
  }

  template<typename T> struct slivers
  {
    T const*       data;
    std::ptrdiff_t sliver;
    std::ptrdiff_t step;
    T const*       edge;
  };

  constexpr std::ptrdiff_t round_up(std::ptrdiff_t n, std::ptrdiff_t q) noexcept
  {
    return (n + q - 1) / q * q;
  }

  template<std::ptrdiff_t W, typename T>
  void pack(matrix_view<T const> a,
            std::ptrdiff_t       i0,
            std::ptrdiff_t       rows,
            std::ptrdiff_t       p0,
            std::ptrdiff_t       depth,
            T*                   out,
            std::ptrdiff_t       ld = 0) noexcept
  {
    auto const s0 = a.stride(0);
    auto const s1 = a.stride(1);
    if(ld == 0) ld = depth;
    for(std::ptrdiff_t i = 0; i < rows; i += W, out += W * ld)
    {
      std::ptrdiff_t const h   = std::min(W, rows - i);
      T const*             src = a.data() + (i0 + i) * s0 + p0 * s1;
      if constexpr(W % lanes<T> == 0)
      {
        if(h == W && s0 == 1)
        {
          for(std::ptrdiff_t p = 0; p < depth; ++p)
            unroll<W / lanes<T>>(
                [ & ](auto v)
                { eve::store(wide<T>(src + p * s1 + v * lanes<T>), out + p * W + v * lanes<T>); });
          continue;
        }
      }
      if(s0 == 1)
      {
        for(std::ptrdiff_t p = 0; p < depth; ++p)
        {
          for(std::ptrdiff_t r = 0; r < h; ++r) out[ p * W + r ] = src[ r + p * s1 ];
          for(std::ptrdiff_t r = h; r < W; ++r) out[ p * W + r ] = T(0);
        }
      }
      else
      {
        for(std::ptrdiff_t r = 0; r < h; ++r)
          for(std::ptrdiff_t p = 0; p < depth; ++p) out[ p * W + r ] = src[ r * s0 + p * s1 ];
        for(std::ptrdiff_t r = h; r < W; ++r)
          for(std::ptrdiff_t p = 0; p < depth; ++p) out[ p * W + r ] = T(0);
      }
    }
  }

  template<typename T> slivers<T> packed_slivers(T* out, std::ptrdiff_t depth) noexcept
  {
    return {out, tile<T>::mr * depth, tile<T>::mr, nullptr};
  }

  template<typename T>
  slivers<T> packed(matrix_view<T const> a,
                    std::ptrdiff_t       i0,
                    std::ptrdiff_t       rows,
                    std::ptrdiff_t       p0,
                    std::ptrdiff_t       depth,
                    T*                   out) noexcept
  {
    pack<tile<T>::mr>(a, i0, rows, p0, depth, out);
    return packed_slivers(out, depth);
  }

  template<typename T>
  slivers<T> in_place(matrix_view<T const> a,
                      std::ptrdiff_t       i0,
                      std::ptrdiff_t       rows,
                      std::ptrdiff_t       p0,
                      std::ptrdiff_t       depth,
                      T*                   out) noexcept
  {
    constexpr auto       mr   = tile<T>::mr;
    std::ptrdiff_t const tail = rows % mr;
    if(tail != 0) pack<mr>(a, i0 + rows - tail, tail, p0, depth, out);
    return {a.data() + i0 + p0 * a.stride(1), mr, a.stride(1), tail != 0 ? out : nullptr};
  }

  template<typename T>
  using accumulators = std::array<std::array<wide<T>, tile<T>::vectors>, tile<T>::nr>;

  template<typename T>
  EVE_ABI accumulators<T>
          multiply(std::ptrdiff_t depth, T const* a, std::ptrdiff_t step, T const* b) noexcept
  {
    constexpr auto V  = tile<T>::vectors;
    constexpr auto nr = tile<T>::nr;
    auto           c  = generate<nr>([](auto) { return zeros<T, V>(); });
    for(std::ptrdiff_t p = 0; p < depth; ++p, a += step, b += nr)
    {
      auto const va = generate<V>([ & ](auto v) { return wide<T>(a + v * lanes<T>); });
      unroll<nr>(
          [ & ](auto j)
          {
            wide<T> const vb(b[ j ]);
            unroll<V>([ & ](auto v) { c[ j ][ v ] = eve::fma(va[ v ], vb, c[ j ][ v ]); });
          });
    }
    return c;
  }

  template<typename T>
  EVE_ABI std::array<T, tile<T>::mr * tile<T>::nr> spill(accumulators<T> const& c) noexcept
  {
    constexpr auto                  V  = tile<T>::vectors;
    constexpr auto                  mr = tile<T>::mr;
    std::array<T, mr * tile<T>::nr> t;
    unroll<tile<T>::nr>(
        [ & ](auto q)
        {
          unroll<V>([ & ](auto v) { eve::store(c[ q ][ v ], t.data() + q * mr + v * lanes<T>); });
        });
    return t;
  }

  template<typename T>
  EVE_ABI void store_tile(accumulators<T> const& c,
                          T                      alpha,
                          T                      beta,
                          matrix_view<T>         out,
                          std::ptrdiff_t         i,
                          std::ptrdiff_t         j,
                          std::ptrdiff_t         h,
                          std::ptrdiff_t         w) noexcept
  {
    constexpr auto V  = tile<T>::vectors;
    constexpr auto mr = tile<T>::mr;
    constexpr auto nr = tile<T>::nr;
    auto const     s0 = out.stride(0);
    auto const     s1 = out.stride(1);
    T* const       o  = out.data() + i * s0 + j * s1;
    if(s0 == 1 && h == mr && w == nr)
    {
      if(beta == T(0))
        unroll<nr>(
            [ & ](auto q)
            {
              unroll<V>([ & ](auto v)
                        { eve::store(alpha * c[ q ][ v ], o + q * s1 + v * lanes<T>); });
            });
      else
        unroll<nr>(
            [ & ](auto q)
            {
              unroll<V>(
                  [ & ](auto v)
                  {
                    T* const y = o + q * s1 + v * lanes<T>;
                    eve::store(eve::fma(alpha, c[ q ][ v ], beta * wide<T>(y)), y);
                  });
            });
      return;
    }
    auto const t = spill<T>(c);
    for(std::ptrdiff_t q = 0; q < w; ++q)
      for(std::ptrdiff_t r = 0; r < h; ++r)
        combine(alpha, t[ q * mr + r ], beta, o[ r * s0 + q * s1 ]);
  }

  inline std::pair<std::ptrdiff_t, std::ptrdiff_t>
  grid(std::ptrdiff_t p, std::ptrdiff_t mb, std::ptrdiff_t nb) noexcept
  {
    auto const tiles = [ = ](std::ptrdiff_t pm)
    {
      std::ptrdiff_t const pn = p / pm;
      return ((mb + pm - 1) / pm) * ((nb + pn - 1) / pn);
    };
    std::ptrdiff_t least = std::numeric_limits<std::ptrdiff_t>::max();
    for(std::ptrdiff_t pm = 1; pm <= p; ++pm)
      if(p % pm == 0) least = std::min(least, tiles(pm));
    std::ptrdiff_t pm = p;
    while(p % pm != 0 || 20 * tiles(pm) > 23 * least) --pm;
    return {pm, p / pm};
  }

  constexpr bool small_product(std::ptrdiff_t m, std::ptrdiff_t n, std::ptrdiff_t k) noexcept
  {
    return double(m) * double(n) * double(k) <= product_threshold;
  }

  inline std::ptrdiff_t
  product_threads(std::ptrdiff_t m, std::ptrdiff_t n, std::ptrdiff_t k) noexcept
  {
    return small_product(m, n, k) ? 1 : max_threads();
  }

  enum class rows_weight
  {
    even,
    growing,
    shrinking
  };

  struct split_rule
  {
    rows_weight weight    = rows_weight::even;
    bool        rows_only = false;
  };

  inline std::ptrdiff_t
  row_edge(std::ptrdiff_t mb, std::ptrdiff_t q, std::ptrdiff_t p, rows_weight w) noexcept
  {
    if(q >= p) return mb;
    double const x = double(q) / double(p);
    double const f = w == rows_weight::growing     ? eve::sqrt(x)
                     : w == rows_weight::shrinking ? 1 - eve::sqrt(1 - x)
                                                   : x;
    return std::min(mb, std::ptrdiff_t(f * double(mb) + 0.5));
  }

  template<typename T, typename PackA, typename PackB, typename Range, typename Store>
  void product(std::ptrdiff_t m,
               std::ptrdiff_t n,
               std::ptrdiff_t k,
               PackA const&   pack_a,
               PackB const&   pack_b,
               Range const&   range,
               Store const&   store,
               split_rule     rule = {})
  {
    using P                       = tile<T>;
    std::ptrdiff_t const kc_max   = std::min(P::kc, k);
    std::ptrdiff_t const nc_max   = std::min(P::nc, round_up(n, P::nr));
    T* const             packed_b = scratch<T, 0>(kc_max * nc_max);

    team(product_threads(m, n, k),
         [ & ](std::ptrdiff_t t, std::ptrdiff_t p)
         {
           std::ptrdiff_t const mb  = (m + P::mr - 1) / P::mr;
           std::ptrdiff_t const nb0 = (std::min(n, P::nc) + P::nr - 1) / P::nr;
           auto const [ pm, pn ] =
               rule.rows_only ? std::pair {p, std::ptrdiff_t(1)} : grid(p, mb, nb0);
           std::ptrdiff_t const tm   = t % pm;
           std::ptrdiff_t const tn   = t / pm;
           std::ptrdiff_t const i_lo = std::min(m, row_edge(mb, tm, pm, rule.weight) * P::mr);
           std::ptrdiff_t const i_hi = std::min(m, row_edge(mb, tm + 1, pm, rule.weight) * P::mr);
           T* const             packed_a = scratch<T, 1>(P::mc * kc_max);

           for(std::ptrdiff_t jc = 0; jc < n; jc += P::nc)
           {
             std::ptrdiff_t const nc = std::min(P::nc, n - jc);
             std::ptrdiff_t const nb = (nc + P::nr - 1) / P::nr;
             for(std::ptrdiff_t pc = 0; pc < k; pc += P::kc)
             {
               std::ptrdiff_t const kc = std::min(P::kc, k - pc);
               barrier(p);
               std::ptrdiff_t const b_lo = nb * t / p;
               std::ptrdiff_t const b_hi = nb * (t + 1) / p;
               if(b_lo < b_hi)
                 pack_b(pc,
                        kc,
                        jc + b_lo * P::nr,
                        std::min(nc, b_hi * P::nr) - b_lo * P::nr,
                        packed_b + b_lo * P::nr * kc);
               barrier(p);
               std::ptrdiff_t const j_lo = nb * tn / pn;
               std::ptrdiff_t const j_hi = nb * (tn + 1) / pn;
               for(std::ptrdiff_t ic = i_lo; ic < i_hi; ic += P::mc)
               {
                 std::ptrdiff_t const mc = std::min(P::mc, i_hi - ic);
                 slivers<T> const     pa = pack_a(ic, mc, pc, kc, packed_a);
                 for(std::ptrdiff_t js = j_lo; js < j_hi; ++js)
                 {
                   std::ptrdiff_t const j = jc + js * P::nr;
                   std::ptrdiff_t const w = std::min(P::nr, jc + nc - j);
                   for(std::ptrdiff_t ir = 0; ir < mc; ir += P::mr)
                   {
                     std::ptrdiff_t const h  = std::min(P::mr, mc - ir);
                     auto const [ lo, hi ]   = range(ic + ir, h, j, w);
                     std::ptrdiff_t const d0 = std::max(lo, pc);
                     std::ptrdiff_t const d1 = std::min(hi, pc + kc);
                     if(d0 >= d1) continue;
                     bool const           edge = h < P::mr && pa.edge;
                     std::ptrdiff_t const step = edge ? P::mr : pa.step;
                     T const* const       a    = edge ? pa.edge : pa.data + ir / P::mr * pa.sliver;
                     T const* const       b    = packed_b + js * P::nr * kc;
                     store(multiply<T>(d1 - d0, a + (d0 - pc) * step, step, b + (d0 - pc) * P::nr),
                           ic + ir,
                           j,
                           h,
                           w,
                           lo >= pc);
                   }
                 }
               }
             }
           }
         });
  }

  constexpr auto whole(std::ptrdiff_t k) noexcept
  {
    return [ k ](std::ptrdiff_t, std::ptrdiff_t, std::ptrdiff_t, std::ptrdiff_t)
    { return std::pair {std::ptrdiff_t(0), k}; };
  }

  template<typename T> auto update(T alpha, T beta, matrix_view<T> c) noexcept
  {
    return [ = ](accumulators<T> const& acc,
                 std::ptrdiff_t         i,
                 std::ptrdiff_t         j,
                 std::ptrdiff_t         h,
                 std::ptrdiff_t         w,
                 bool first) { store_tile(acc, alpha, first ? beta : T(1), c, i, j, h, w); };
  }

  template<typename T> void scale_matrix(T beta, matrix_view<T> c) noexcept
  {
    if(beta == T(1)) return;
    if(c.stride(0) != 1 && c.stride(1) == 1) c = transpose(c);
    for(std::ptrdiff_t j = 0; j < c.cols(); ++j)
    {
      if(c.stride(0) == 1) scale_y(beta, c.data() + j * c.stride(1), c.rows());
      else
        for(std::ptrdiff_t i = 0; i < c.rows(); ++i) c(i, j) = beta == T(0) ? T(0) : beta * c(i, j);
    }
  }

  template<typename T>
  void gemm(T alpha, matrix_view<T const> a, matrix_view<T const> b, T beta, matrix_view<T> c)
  {
    if(c.stride(0) != 1 && c.stride(1) == 1)
      return gemm(alpha, transpose(b), transpose(a), beta, transpose(c));
    std::ptrdiff_t const m = c.rows();
    std::ptrdiff_t const n = c.cols();
    std::ptrdiff_t const k = a.cols();
    if(alpha == T(0) || k == 0) return scale_matrix(beta, c);
    bool const direct = a.stride(0) == 1 && small_product(m, n, k);
    product<T>(
        m,
        n,
        k,
        [ & ](
            std::ptrdiff_t i0, std::ptrdiff_t rows, std::ptrdiff_t p0, std::ptrdiff_t depth, T* out)
        {
          return direct ? in_place(a, i0, rows, p0, depth, out)
                        : packed(a, i0, rows, p0, depth, out);
        },
        [ & ](
            std::ptrdiff_t p0, std::ptrdiff_t depth, std::ptrdiff_t j0, std::ptrdiff_t cols, T* out)
        { pack<tile<T>::nr>(transpose(b), j0, cols, p0, depth, out); },
        whole(k),
        update(alpha, beta, c));
  }

  template<typename T>
  matrix_view<T> block(matrix_view<T> a,
                       std::ptrdiff_t i,
                       std::ptrdiff_t j,
                       std::ptrdiff_t rows,
                       std::ptrdiff_t cols) noexcept
  {
    return matrix_view<T>(
        a.data() + i * a.stride(0) + j * a.stride(1), rows, cols, a.stride(0), a.stride(1));
  }

  template<typename T> matrix_view<T const> read_only(matrix_view<T> a) noexcept
  {
    return matrix_view<T const>(a.data(), a.rows(), a.cols(), a.stride(0), a.stride(1));
  }

  template<uplo P> constexpr bool in_triangle(std::ptrdiff_t i, std::ptrdiff_t j) noexcept
  {
    return P == uplo::lower ? i >= j : i <= j;
  }

  template<uplo P, typename T>
  T symmetric_at(matrix_view<T const> s, std::ptrdiff_t i, std::ptrdiff_t j) noexcept
  {
    return in_triangle<P>(i, j) ? s(i, j) : s(j, i);
  }

  template<std::ptrdiff_t W, typename T, typename Below, typename Above, typename At>
  void pack_split(std::ptrdiff_t i0,
                  std::ptrdiff_t rows,
                  std::ptrdiff_t p0,
                  std::ptrdiff_t depth,
                  T*             out,
                  Below const&   below,
                  Above const&   above,
                  At const&      at) noexcept
  {
    for(std::ptrdiff_t i = 0; i < rows; i += W, out += W * depth)
    {
      std::ptrdiff_t const r0 = i0 + i;
      std::ptrdiff_t const h  = std::min(W, rows - i);
      std::ptrdiff_t const pe = std::clamp(r0, p0, p0 + depth);
      std::ptrdiff_t const ps = std::clamp(r0 + h, p0, p0 + depth);
      if(pe > p0) below(r0, h, p0, pe - p0, out, depth);
      for(std::ptrdiff_t p = pe; p < ps; ++p)
        for(std::ptrdiff_t r = 0; r < W; ++r)
          out[ (p - p0) * W + r ] = r < h ? at(r0 + r, p) : T(0);
      if(ps < p0 + depth) above(r0, h, ps, p0 + depth - ps, out + (ps - p0) * W, depth);
    }
  }

  template<std::ptrdiff_t W, uplo P, typename T>
  void pack_symmetric(matrix_view<T const> s,
                      std::ptrdiff_t       i0,
                      std::ptrdiff_t       rows,
                      std::ptrdiff_t       p0,
                      std::ptrdiff_t       depth,
                      T*                   out) noexcept
  {
    auto const stored = [ & ](auto r0, auto h, auto pa, auto len, T* dst, auto ld)
    { pack<W>(s, r0, h, pa, len, dst, ld); };
    auto const mirrored = [ & ](auto r0, auto h, auto pa, auto len, T* dst, auto ld)
    { pack<W>(transpose(s), r0, h, pa, len, dst, ld); };
    auto const at = [ & ](std::ptrdiff_t i, std::ptrdiff_t p) { return symmetric_at<P>(s, i, p); };
    if constexpr(P == uplo::lower) pack_split<W>(i0, rows, p0, depth, out, stored, mirrored, at);
    else pack_split<W>(i0, rows, p0, depth, out, mirrored, stored, at);
  }

  template<std::ptrdiff_t W, uplo P, diagonal D, typename T>
  void pack_triangle(matrix_view<T const> t,
                     std::ptrdiff_t       i0,
                     std::ptrdiff_t       rows,
                     std::ptrdiff_t       p0,
                     std::ptrdiff_t       depth,
                     T*                   out) noexcept
  {
    auto const stored = [ & ](auto r0, auto h, auto pa, auto len, T* dst, auto ld)
    { pack<W>(t, r0, h, pa, len, dst, ld); };
    auto const zero = [](auto, auto, auto, std::ptrdiff_t len, T* dst, auto)
    { std::fill(dst, dst + len * W, T(0)); };
    auto const at = [ & ](std::ptrdiff_t i, std::ptrdiff_t p)
    {
      if(D == diagonal::unit && i == p) return T(1);
      return in_triangle<P>(i, p) ? t(i, p) : T(0);
    };
    if constexpr(P == uplo::lower) pack_split<W>(i0, rows, p0, depth, out, stored, zero, at);
    else pack_split<W>(i0, rows, p0, depth, out, zero, stored, at);
  }

  template<uplo P, bool Left, typename T>
  void symm(T alpha, matrix_view<T const> s, matrix_view<T const> b, T beta, matrix_view<T> c)
  {
    if(c.stride(0) != 1 && c.stride(1) == 1)
      return symm<P, !Left>(alpha, s, transpose(b), beta, transpose(c));
    std::ptrdiff_t const m = c.rows();
    std::ptrdiff_t const n = c.cols();
    if(alpha == T(0)) return scale_matrix(beta, c);
    constexpr auto mr = tile<T>::mr;
    constexpr auto nr = tile<T>::nr;
    product<T>(
        m,
        n,
        Left ? m : n,
        [ & ](
            std::ptrdiff_t i0, std::ptrdiff_t rows, std::ptrdiff_t p0, std::ptrdiff_t depth, T* out)
        {
          if constexpr(Left)
          {
            pack_symmetric<mr, P>(s, i0, rows, p0, depth, out);
            return packed_slivers(out, depth);
          }
          else return packed(b, i0, rows, p0, depth, out);
        },
        [ & ](
            std::ptrdiff_t p0, std::ptrdiff_t depth, std::ptrdiff_t j0, std::ptrdiff_t cols, T* out)
        {
          if constexpr(Left) pack<nr>(transpose(b), j0, cols, p0, depth, out);
          else pack_symmetric<nr, P>(s, j0, cols, p0, depth, out);
        },
        whole(Left ? m : n),
        update(alpha, beta, c));
  }

  template<uplo P, typename T> void scale_triangle(T beta, matrix_view<T> c) noexcept
  {
    if(beta == T(1)) return;
    std::ptrdiff_t const n = c.rows();
    for(std::ptrdiff_t j = 0; j < n; ++j)
    {
      std::ptrdiff_t const lo = P == uplo::lower ? j : 0;
      std::ptrdiff_t const hi = P == uplo::lower ? n : j + 1;
      if(c.stride(0) == 1) scale_y(beta, c.data() + lo + j * c.stride(1), hi - lo);
      else
        for(std::ptrdiff_t i = lo; i < hi; ++i) c(i, j) = beta == T(0) ? T(0) : beta * c(i, j);
    }
  }

  template<uplo P, typename T>
  void store_triangle(accumulators<T> const& c,
                      T                      alpha,
                      T                      beta,
                      matrix_view<T>         out,
                      std::ptrdiff_t         i,
                      std::ptrdiff_t         j,
                      std::ptrdiff_t         h,
                      std::ptrdiff_t         w) noexcept
  {
    constexpr auto mr = tile<T>::mr;
    if(P == uplo::lower ? i >= j + w - 1 : i + h - 1 <= j)
      return store_tile(c, alpha, beta, out, i, j, h, w);
    auto const t = spill<T>(c);
    for(std::ptrdiff_t q = 0; q < w; ++q)
      for(std::ptrdiff_t r = 0; r < h; ++r)
        if(in_triangle<P>(i + r, j + q)) combine(alpha, t[ q * mr + r ], beta, out(i + r, j + q));
  }

  template<uplo P, typename T, typename PackA, typename PackB>
  void rank_update(std::ptrdiff_t depth,
                   T              alpha,
                   T              beta,
                   matrix_view<T> c,
                   PackA const&   pack_a,
                   PackB const&   pack_b)
  {
    std::ptrdiff_t const n = c.rows();
    product<T>(
        n,
        n,
        depth,
        pack_a,
        pack_b,
        [ = ](std::ptrdiff_t i, std::ptrdiff_t h, std::ptrdiff_t j, std::ptrdiff_t w)
        {
          bool const live = P == uplo::lower ? i + h > j : i < j + w;
          return std::pair {std::ptrdiff_t(0), live ? depth : std::ptrdiff_t(0)};
        },
        [ & ](accumulators<T> const& acc,
              std::ptrdiff_t         i,
              std::ptrdiff_t         j,
              std::ptrdiff_t         h,
              std::ptrdiff_t         w,
              bool first) { store_triangle<P>(acc, alpha, first ? beta : T(1), c, i, j, h, w); },
        split_rule {P == uplo::lower ? rows_weight::growing : rows_weight::shrinking});
  }

  template<uplo P, typename T> void syrk(T alpha, matrix_view<T const> a, T beta, matrix_view<T> c)
  {
    if(c.stride(0) != 1 && c.stride(1) == 1) return syrk<flip(P)>(alpha, a, beta, transpose(c));
    std::ptrdiff_t const n = c.rows();
    std::ptrdiff_t const k = a.cols();
    if(alpha == T(0) || k == 0) return scale_triangle<P>(beta, c);
    bool const direct = a.stride(0) == 1 && small_product(n, n, k);
    rank_update<P>(
        k,
        alpha,
        beta,
        c,
        [ & ](
            std::ptrdiff_t i0, std::ptrdiff_t rows, std::ptrdiff_t p0, std::ptrdiff_t depth, T* out)
        {
          return direct ? in_place(a, i0, rows, p0, depth, out)
                        : packed(a, i0, rows, p0, depth, out);
        },
        [ & ](
            std::ptrdiff_t p0, std::ptrdiff_t depth, std::ptrdiff_t j0, std::ptrdiff_t cols, T* out)
        { pack<tile<T>::nr>(a, j0, cols, p0, depth, out); });
  }

  template<std::ptrdiff_t W, typename T>
  void pack_pair(matrix_view<T const> x,
                 matrix_view<T const> y,
                 std::ptrdiff_t       i0,
                 std::ptrdiff_t       rows,
                 std::ptrdiff_t       p0,
                 std::ptrdiff_t       depth,
                 T*                   out) noexcept
  {
    std::ptrdiff_t const k  = x.cols();
    std::ptrdiff_t const d1 = std::clamp(k - p0, std::ptrdiff_t(0), depth);
    if(d1 > 0) pack<W>(x, i0, rows, p0, d1, out, depth);
    if(depth > d1)
      pack<W>(y, i0, rows, std::max(p0 - k, std::ptrdiff_t(0)), depth - d1, out + d1 * W, depth);
  }

  template<uplo P, typename T>
  void syr2k(T alpha, matrix_view<T const> a, matrix_view<T const> b, T beta, matrix_view<T> c)
  {
    if(c.stride(0) != 1 && c.stride(1) == 1) return syr2k<flip(P)>(alpha, a, b, beta, transpose(c));
    std::ptrdiff_t const k = a.cols();
    if(alpha == T(0) || k == 0) return scale_triangle<P>(beta, c);
    constexpr auto mr = tile<T>::mr;
    rank_update<P>(
        2 * k,
        alpha,
        beta,
        c,
        [ & ](
            std::ptrdiff_t i0, std::ptrdiff_t rows, std::ptrdiff_t p0, std::ptrdiff_t depth, T* out)
        {
          pack_pair<mr>(a, b, i0, rows, p0, depth, out);
          return packed_slivers(out, depth);
        },
        [ & ](
            std::ptrdiff_t p0, std::ptrdiff_t depth, std::ptrdiff_t j0, std::ptrdiff_t cols, T* out)
        { pack_pair<tile<T>::nr>(b, a, j0, cols, p0, depth, out); });
  }

  inline constexpr std::ptrdiff_t solve_base = 64;

  template<std::ptrdiff_t V, uplo P, diagonal D, typename T>
  void solve_panels(bool parallel, T alpha, matrix_view<T const> t, matrix_view<T> b)
  {
    constexpr std::ptrdiff_t W = V * lanes<T>;
    std::ptrdiff_t const     m = b.rows();
    std::ptrdiff_t const     n = b.cols();
    parallel_for(parallel,
                 (n + W - 1) / W,
                 [ & ](std::ptrdiff_t q)
                 {
                   std::ptrdiff_t const                      j0 = q * W;
                   std::ptrdiff_t const                      w  = std::min(W, n - j0);
                   alignas(64) std::array<T, solve_base * W> x;
                   for(std::ptrdiff_t c = 0; c < W; ++c)
                     for(std::ptrdiff_t i = 0; i < m; ++i)
                       x[ i * W + c ] = c < w ? alpha * b(i, j0 + c) : T(0);
                   for(std::ptrdiff_t s = 0; s < m; ++s)
                   {
                     std::ptrdiff_t const i   = P == uplo::lower ? s : m - 1 - s;
                     std::ptrdiff_t const p0  = P == uplo::lower ? 0 : i + 1;
                     std::ptrdiff_t const p1  = P == uplo::lower ? i : m;
                     T* const             row = x.data() + i * W;
                     auto acc = generate<V>([ & ](auto v) { return wide<T>(row + v * lanes<T>); });
                     for(std::ptrdiff_t p = p0; p < p1; ++p)
                     {
                       wide<T> const  tp(t(i, p));
                       T const* const xp = x.data() + p * W;
                       unroll<V>(
                           [ & ](auto v)
                           { acc[ v ] = eve::fnma(tp, wide<T>(xp + v * lanes<T>), acc[ v ]); });
                     }
                     if constexpr(D == diagonal::non_unit)
                     {
                       wide<T> const d(t(i, i));
                       unroll<V>([ & ](auto v) { acc[ v ] = acc[ v ] / d; });
                     }
                     unroll<V>([ & ](auto v) { eve::store(acc[ v ], row + v * lanes<T>); });
                   }
                   for(std::ptrdiff_t c = 0; c < w; ++c)
                     for(std::ptrdiff_t i = 0; i < m; ++i) b(i, j0 + c) = x[ i * W + c ];
                 });
  }

  template<uplo P, diagonal D, typename T>
  void solve_columns(bool parallel, T alpha, matrix_view<T const> t, matrix_view<T> b)
  {
    std::ptrdiff_t const m = b.rows();
    parallel_for(parallel,
                 b.cols(),
                 [ & ](std::ptrdiff_t j)
                 {
                   T* const x = b.data() + j * b.stride(1);
                   if(alpha != T(1)) scale(alpha, x, m);
                   with_triangular<P>(
                       t,
                       [ & ]<bool Columns>(auto at, std::ptrdiff_t k, std::ptrdiff_t step)
                       { trsv<P, D, Columns>(m, k, at, step, x); });
                 });
  }

  template<uplo P, diagonal D, typename T>
  void solve_left(T alpha, matrix_view<T const> t, matrix_view<T> b)
  {
    std::ptrdiff_t const n        = b.cols();
    bool const           parallel = b.rows() * b.rows() * n >= parallel_threshold;
    std::ptrdiff_t const p        = parallel ? max_threads() : 1;
    auto const           fits = [ & ](std::ptrdiff_t w) { return n >= w && (n + w - 1) / w >= p; };
    if(fits(8 * lanes<T>)) solve_panels<8, P, D>(parallel, alpha, t, b);
    else if(fits(4 * lanes<T>)) solve_panels<4, P, D>(parallel, alpha, t, b);
    else solve_columns<P, D>(parallel, alpha, t, b);
  }

  template<uplo P, diagonal D, typename T>
  void solve_right(T alpha, matrix_view<T const> t, matrix_view<T> b)
  {
    std::ptrdiff_t const m  = b.rows();
    std::ptrdiff_t const n  = b.cols();
    std::ptrdiff_t const s1 = b.stride(1);
    split<64 / sizeof(T)>(m * n * n >= parallel_threshold,
                          m,
                          [ & ](std::ptrdiff_t lo, std::ptrdiff_t len)
                          {
                            T* const y = b.data() + lo;
                            for(std::ptrdiff_t q = 0; q < n; ++q)
                            {
                              std::ptrdiff_t const j  = P == uplo::upper ? q : n - 1 - q;
                              std::ptrdiff_t const p0 = P == uplo::lower ? j + 1 : 0;
                              std::ptrdiff_t const p1 = P == uplo::lower ? n : j;
                              T* const             yj = y + j * s1;
                              if(alpha != T(1)) scale(alpha, yj, len);
                              for(std::ptrdiff_t p = p0; p < p1; ++p)
                              {
                                T const tp = t(p, j);
                                if(tp != T(0)) axpy(-tp, y + p * s1, yj, len);
                              }
                              if(D == diagonal::non_unit) scale(T(1) / t(j, j), yj, len);
                            }
                          });
  }

  template<uplo P, diagonal D, bool Left, typename T>
  void triangle_product(T alpha, matrix_view<T const> t, matrix_view<T> b)
  {
    constexpr auto       mr    = tile<T>::mr;
    constexpr auto       nr    = tile<T>::nr;
    std::ptrdiff_t const k     = t.rows();
    auto const           store = [ & ](accumulators<T> const& acc,
                                       std::ptrdiff_t         i,
                                       std::ptrdiff_t         j,
                                       std::ptrdiff_t         h,
                                       std::ptrdiff_t         w,
                                       bool                   first)
    { store_tile(acc, alpha, first ? T(0) : T(1), b, i, j, h, w); };
    if constexpr(Left)
      product<T>(
          b.rows(),
          b.cols(),
          k,
          [ & ](std::ptrdiff_t i0,
                std::ptrdiff_t rows,
                std::ptrdiff_t p0,
                std::ptrdiff_t depth,
                T*             out)
          {
            pack_triangle<mr, P, D>(t, i0, rows, p0, depth, out);
            return packed_slivers(out, depth);
          },
          [ & ](std::ptrdiff_t p0,
                std::ptrdiff_t depth,
                std::ptrdiff_t j0,
                std::ptrdiff_t cols,
                T* out) { pack<nr>(transpose(read_only(b)), j0, cols, p0, depth, out); },
          [ = ](std::ptrdiff_t i, std::ptrdiff_t h, std::ptrdiff_t, std::ptrdiff_t)
          {
            if constexpr(P == uplo::lower) return std::pair {std::ptrdiff_t(0), std::min(i + h, k)};
            else return std::pair {i, k};
          },
          store,
          split_rule {P == uplo::lower ? rows_weight::growing : rows_weight::shrinking});
    else
      product<T>(
          b.rows(),
          b.cols(),
          k,
          [ & ](std::ptrdiff_t i0,
                std::ptrdiff_t rows,
                std::ptrdiff_t p0,
                std::ptrdiff_t depth,
                T*             out) { return packed(read_only(b), i0, rows, p0, depth, out); },
          [ & ](std::ptrdiff_t p0,
                std::ptrdiff_t depth,
                std::ptrdiff_t j0,
                std::ptrdiff_t cols,
                T* out) { pack_triangle<nr, flip(P), D>(transpose(t), j0, cols, p0, depth, out); },
          [ = ](std::ptrdiff_t, std::ptrdiff_t, std::ptrdiff_t j, std::ptrdiff_t w)
          {
            if constexpr(P == uplo::lower) return std::pair {j, k};
            else return std::pair {std::ptrdiff_t(0), std::min(j + w, k)};
          },
          store,
          split_rule {rows_weight::even, true});
  }

  template<bool Solve, uplo P, diagonal D, bool Left, typename T>
  void triangle(T alpha, matrix_view<T const> t, matrix_view<T> b)
  {
    std::ptrdiff_t const n = t.rows();
    if constexpr(!Solve)
    {
      if(n <= tile<T>::kc) return triangle_product<P, D, Left>(alpha, t, b);
    }
    else if(n <= solve_base)
    {
      if constexpr(Left) return solve_left<P, D>(alpha, t, b);
      else return solve_right<P, D>(alpha, t, b);
    }
    constexpr bool       lower   = P == uplo::lower;
    constexpr bool       first11 = Left == (lower == Solve);
    std::ptrdiff_t const h       = round_up(n / 2, tile<T>::mr);
    auto const           t11     = block(t, 0, 0, h, h);
    auto const           t22     = block(t, h, h, n - h, n - h);
    auto const t_off  = P == uplo::lower ? block(t, h, 0, n - h, h) : block(t, 0, h, h, n - h);
    T const    scale1 = Solve ? T(1) : alpha;
    auto const b1     = Left ? block(b, 0, 0, h, b.cols()) : block(b, 0, 0, b.rows(), h);
    auto const b2     = Left ? block(b, h, 0, n - h, b.cols()) : block(b, 0, h, b.rows(), n - h);
    auto const first  = first11 ? b1 : b2;
    auto const second = first11 ? b2 : b1;
    triangle<Solve, P, D, Left>(alpha, first11 ? t11 : t22, first);
    if constexpr(Left && Solve) gemm<T>(T(-1), t_off, read_only(first), alpha, second);
    else if constexpr(Left) gemm<T>(alpha, t_off, read_only(second), T(1), first);
    else if constexpr(Solve) gemm<T>(T(-1), read_only(first), t_off, alpha, second);
    else gemm<T>(alpha, read_only(second), t_off, T(1), first);
    triangle<Solve, P, D, Left>(scale1, first11 ? t22 : t11, second);
  }

  template<bool Solve, uplo P, diagonal D, bool Left, typename T>
  void triangular(T alpha, matrix_view<T const> t, matrix_view<T> b)
  {
    if(b.rows() == 0 || b.cols() == 0) return;
    if(alpha == T(0)) return scale_matrix(T(0), b);
    if(b.stride(0) != 1 && b.stride(1) == 1)
      return triangular<Solve, flip(P), D, !Left>(alpha, transpose(t), transpose(b));
    if(b.stride(0) != 1)
    {
      std::ptrdiff_t const m = b.rows();
      std::ptrdiff_t const n = b.cols();
      std::vector<T>       copy(std::size_t(m * n));
      for(std::ptrdiff_t j = 0; j < n; ++j)
        for(std::ptrdiff_t i = 0; i < m; ++i) copy[ std::size_t(i + j * m) ] = b(i, j);
      triangle<Solve, P, D, Left>(alpha, t, matrix_view<T>(copy.data(), m, n, 1, m));
      for(std::ptrdiff_t j = 0; j < n; ++j)
        for(std::ptrdiff_t i = 0; i < m; ++i) b(i, j) = copy[ std::size_t(i + j * m) ];
      return;
    }
    triangle<Solve, P, D, Left>(alpha, t, b);
  }
}
