//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include "test.hpp"

#include <limits>
#include <vector>

using mbs_test::eps;

namespace
{
  constexpr std::ptrdiff_t orders[]  = {0, 1, 5, 33, 130, 403};
  constexpr std::ptrdiff_t incs[]    = {1, -2};
  constexpr mbs::uplo      parts[]   = {mbs::uplo::lower, mbs::uplo::upper};
  constexpr bool           choices[] = {false, true};

  template<typename T> T   bound(std::ptrdiff_t k) { return 4 * T(k + 2) * eps<T>; }

  template<typename T>
  std::vector<T> diagonal_heavy(std::size_t size, std::ptrdiff_t n, unsigned seed)
  {
    auto v = mbs_test::random<T>(size, seed);
    for(auto& e: v) e /= T(n + 1);
    return v;
  }

  template<typename T>
  void set_packed_diagonal(std::vector<T>& ap, std::ptrdiff_t n, mbs::layout l, mbs::uplo u)
  {
    using mbs::layout;
    using mbs::uplo;
    for(std::ptrdiff_t i = 0; i < n; ++i)
    {
      T* p = l == layout::col_major
                 ? (u == uplo::upper
                        ? mbs::detail::packed_storage<T, uplo::upper, layout::col_major> {ap.data(),
                                                                                          n}(i, i)
                        : mbs::detail::packed_storage<T, uplo::lower, layout::col_major> {ap.data(),
                                                                                          n}(i, i))
                 : (u == uplo::upper
                        ? mbs::detail::packed_storage<T, uplo::upper, layout::row_major> {ap.data(),
                                                                                          n}(i, i)
                        : mbs::detail::packed_storage<T, uplo::lower, layout::row_major> {ap.data(),
                                                                                          n}(i, i));
      *p   = T(2);
    }
  }

  template<typename F> void with_part(mbs::uplo u, auto const& storage, F f)
  {
    if(u == mbs::uplo::upper) f(mbs::upper(storage));
    else f(mbs::lower(storage));
  }

  template<typename F>
  void with_triangle(mbs::uplo u, bool unit, bool trans, auto const& storage, F f)
  {
    with_part(u,
              storage,
              [ & ](auto t)
              {
                auto const g = [ & ](auto tt)
                {
                  if(trans) f(mbs::transpose(tt));
                  else f(tt);
                };
                if(unit) g(mbs::unit_diagonal(t));
                else g(t);
              });
  }
}

TTS_CASE_TPL("Check mbs::gemv against the BLAS", float, double)
<typename T>(tts::type<T>)
{
  for(auto l: mbs_test::layouts)
    for(bool t: choices)
      for(std::ptrdiff_t m: orders)
        for(std::ptrdiff_t n: {std::ptrdiff_t(0), std::ptrdiff_t(3), std::ptrdiff_t(70)})
          for(auto inc: incs)
            for(T beta: {T(0), T(0.5)})
            {
              std::ptrdiff_t const ld = (l == mbs::layout::col_major ? m : n) + 2;
              auto                 a  = mbs_test::random<T>(ld * std::max(m, n) + 1, 10);
              auto const           nx = t ? m : n;
              auto const           ny = t ? n : m;
              auto                 x  = mbs_test::random<T>(mbs_test::extent<T>(nx, inc), 11);
              auto                 y  = mbs_test::random<T>(mbs_test::extent<T>(ny, inc), 12);
              auto                 ry = y;
              auto const           A  = mbs_test::matrix(a, m, n, l, ld);

              if(t)
                mbs::gemv(T(1.5),
                          mbs::transpose(A),
                          mbs_test::view(x, nx, inc),
                          beta,
                          mbs_test::view(y, ny, inc));
              else
                mbs::gemv(T(1.5), A, mbs_test::view(x, nx, inc), beta, mbs_test::view(y, ny, inc));
              if(nx != 0)
                oracle::gemv(oracle::order(l),
                             oracle::trans(t),
                             int(m),
                             int(n),
                             T(1.5),
                             a.data(),
                             int(std::max<std::ptrdiff_t>(1, ld)),
                             x.data(),
                             int(inc),
                             beta,
                             ry.data(),
                             int(inc));
              TTS_LESS_EQUAL(mbs_test::distance(y, ry), bound<T>(nx));
            }
};

TTS_CASE_TPL("Check that mbs::gemv reads neither x when alpha is zero nor y when beta is zero",
             float,
             double)
<typename T>(tts::type<T>)
{
  std::vector<T> a(16, T(1));
  std::vector<T> y {T(1), T(-1), T(2), T(-2), T(3), T(-3), T(4), T(-4)};
  auto const     A = mbs::matrix_view<T const>(a.data(), 4, 4, mbs::layout::col_major);
  mbs::gemv(T(0), A, mbs::vector_view<T const>(nullptr, 4, 2), T(0.5), mbs_test::view(y, 4, 2));
  TTS_EQUAL(y, (std::vector<T> {T(0.5), T(-1), T(1), T(-2), T(1.5), T(-3), T(2), T(-4)}));

  T const        nan = std::numeric_limits<T>::quiet_NaN();
  std::vector<T> x {T(1), T(2), T(3), T(4)};
  std::vector<T> z {nan, T(7), nan, T(7), nan, T(7), nan, T(7)};
  mbs::gemv(T(1), A, mbs_test::view(x, 4, 1), T(0), mbs_test::view(z, 4, 2));
  TTS_EQUAL(z, (std::vector<T> {T(10), T(7), T(10), T(7), T(10), T(7), T(10), T(7)}));
};

TTS_CASE_TPL("Check mbs::gbmv against the BLAS", float, double)
<typename T>(tts::type<T>)
{
  for(auto l: mbs_test::layouts)
    for(bool t: choices)
      for(std::ptrdiff_t m: {std::ptrdiff_t(1), std::ptrdiff_t(9), std::ptrdiff_t(40)})
        for(std::ptrdiff_t n: {std::ptrdiff_t(1), std::ptrdiff_t(7), std::ptrdiff_t(40)})
          for(std::ptrdiff_t kl: {0, 2})
            for(std::ptrdiff_t ku: {0, 3})
              for(auto inc: incs)
              {
                std::ptrdiff_t const ld = kl + ku + 1 + 1;
                auto                 a  = mbs_test::random<T>(ld * std::max(m, n), 13);
                auto const           nx = t ? m : n;
                auto const           ny = t ? n : m;
                auto                 x  = mbs_test::random<T>(mbs_test::extent<T>(nx, inc), 14);
                auto                 y  = mbs_test::random<T>(mbs_test::extent<T>(ny, inc), 15);
                auto                 ry = y;
                auto const           B  = mbs_test::band(a, l, m, n, kl, ku, ld);

                if(t)
                  mbs::gbmv(T(1.5),
                            mbs::transpose(B),
                            mbs_test::view(x, nx, inc),
                            T(0.5),
                            mbs_test::view(y, ny, inc));
                else
                  mbs::gbmv(
                      T(1.5), B, mbs_test::view(x, nx, inc), T(0.5), mbs_test::view(y, ny, inc));
                oracle::gbmv(oracle::order(l),
                             oracle::trans(t),
                             int(m),
                             int(n),
                             int(kl),
                             int(ku),
                             T(1.5),
                             a.data(),
                             int(ld),
                             x.data(),
                             int(inc),
                             T(0.5),
                             ry.data(),
                             int(inc));
                TTS_LESS_EQUAL(mbs_test::distance(y, ry), bound<T>(kl + ku + 1));
              }
};

TTS_CASE_TPL("Check mbs::symv, mbs::sbmv, and mbs::spmv against the BLAS", float, double)
<typename T>(tts::type<T>)
{
  for(auto l: mbs_test::layouts)
    for(auto u: parts)
      for(std::ptrdiff_t n: orders)
        for(auto inc: incs)
          for(T beta: {T(0), T(0.5)})
          {
            std::ptrdiff_t const ld = n + 1;
            std::ptrdiff_t const k =
                std::min<std::ptrdiff_t>(3, std::max<std::ptrdiff_t>(0, n - 1));
            auto       a  = mbs_test::random<T>(ld * std::max<std::ptrdiff_t>(n, 1), 16);
            auto       x  = mbs_test::random<T>(mbs_test::extent<T>(n, inc), 17);
            auto       y  = mbs_test::random<T>(mbs_test::extent<T>(n, inc), 18);
            auto const vx = mbs_test::view(x, n, inc);
            auto const ni = int(n);
            auto const li = int(std::max<std::ptrdiff_t>(1, ld));

            auto       ry = y;
            with_part(u,
                      mbs_test::matrix(a, n, n, l, ld),
                      [ & ](auto A) { mbs::symv(T(1.5), A, vx, beta, mbs_test::view(y, n, inc)); });
            oracle::symv(oracle::order(l),
                         oracle::uplo(u),
                         ni,
                         T(1.5),
                         a.data(),
                         li,
                         x.data(),
                         int(inc),
                         beta,
                         ry.data(),
                         int(inc));
            TTS_LESS_EQUAL(mbs_test::distance(y, ry), bound<T>(n));

            ry            = y;
            auto const kl = u == mbs::uplo::lower ? k : 0;
            auto const ku = u == mbs::uplo::upper ? k : 0;
            with_part(u,
                      mbs_test::band(a, l, n, n, kl, ku, k + 1),
                      [ & ](auto A) { mbs::sbmv(T(1.5), A, vx, beta, mbs_test::view(y, n, inc)); });
            oracle::sbmv(oracle::order(l),
                         oracle::uplo(u),
                         ni,
                         int(k),
                         T(1.5),
                         a.data(),
                         int(k + 1),
                         x.data(),
                         int(inc),
                         beta,
                         ry.data(),
                         int(inc));
            TTS_LESS_EQUAL(mbs_test::distance(y, ry), bound<T>(2 * k + 1));

            ry = y;
            with_part(u,
                      mbs::packed(a.data(), n, l),
                      [ & ](auto A) { mbs::spmv(T(1.5), A, vx, beta, mbs_test::view(y, n, inc)); });
            oracle::spmv(oracle::order(l),
                         oracle::uplo(u),
                         ni,
                         T(1.5),
                         a.data(),
                         x.data(),
                         int(inc),
                         beta,
                         ry.data(),
                         int(inc));
            TTS_LESS_EQUAL(mbs_test::distance(y, ry), bound<T>(n));
          }
};

TTS_CASE_TPL("Check mbs::trmv, mbs::tbmv, and mbs::tpmv against the BLAS", float, double)
<typename T>(tts::type<T>)
{
  for(auto l: mbs_test::layouts)
    for(auto u: parts)
      for(bool t: choices)
        for(bool d: choices)
          for(std::ptrdiff_t n: orders)
            for(auto inc: incs)
            {
              std::ptrdiff_t const ld = n + 1;
              std::ptrdiff_t const k =
                  std::min<std::ptrdiff_t>(3, std::max<std::ptrdiff_t>(0, n - 1));
              auto       a  = mbs_test::random<T>(ld * std::max<std::ptrdiff_t>(n, 1), 19);
              auto       x  = mbs_test::random<T>(mbs_test::extent<T>(n, inc), 20);
              auto       rx = x;
              auto const ni = int(n);
              auto const li = int(std::max<std::ptrdiff_t>(1, ld));
              auto const ox = x;

              with_triangle(u,
                            d,
                            t,
                            mbs_test::matrix(a, n, n, l, ld),
                            [ & ](auto A) { mbs::trmv(A, mbs_test::view(x, n, inc)); });
              oracle::trmv(oracle::order(l),
                           oracle::uplo(u),
                           oracle::trans(t),
                           oracle::diag(d),
                           ni,
                           a.data(),
                           li,
                           rx.data(),
                           int(inc));
              TTS_LESS_EQUAL(mbs_test::distance(x, rx), bound<T>(n));

              x = rx        = ox;
              auto const kl = u == mbs::uplo::lower ? k : 0;
              auto const ku = u == mbs::uplo::upper ? k : 0;
              with_triangle(u,
                            d,
                            t,
                            mbs_test::band(a, l, n, n, kl, ku, k + 1),
                            [ & ](auto A) { mbs::tbmv(A, mbs_test::view(x, n, inc)); });
              oracle::tbmv(oracle::order(l),
                           oracle::uplo(u),
                           oracle::trans(t),
                           oracle::diag(d),
                           ni,
                           int(k),
                           a.data(),
                           int(k + 1),
                           rx.data(),
                           int(inc));
              TTS_LESS_EQUAL(mbs_test::distance(x, rx), bound<T>(k + 1));

              x = rx = ox;
              with_triangle(u,
                            d,
                            t,
                            mbs::packed(a.data(), n, l),
                            [ & ](auto A) { mbs::tpmv(A, mbs_test::view(x, n, inc)); });
              oracle::tpmv(oracle::order(l),
                           oracle::uplo(u),
                           oracle::trans(t),
                           oracle::diag(d),
                           ni,
                           a.data(),
                           rx.data(),
                           int(inc));
              TTS_LESS_EQUAL(mbs_test::distance(x, rx), bound<T>(n));
            }
};

TTS_CASE_TPL("Check mbs::trsv, mbs::tbsv, and mbs::tpsv against the BLAS", float, double)
<typename T>(tts::type<T>)
{
  for(auto l: mbs_test::layouts)
    for(auto u: parts)
      for(bool t: choices)
        for(bool d: choices)
          for(std::ptrdiff_t n: orders)
            for(auto inc: incs)
            {
              std::ptrdiff_t const ld = n + 1;
              std::ptrdiff_t const k =
                  std::min<std::ptrdiff_t>(3, std::max<std::ptrdiff_t>(0, n - 1));
              auto const ni = int(n);
              auto const li = int(std::max<std::ptrdiff_t>(1, ld));
              auto       x  = mbs_test::random<T>(mbs_test::extent<T>(n, inc), 21);
              auto const ox = x;
              auto       rx = x;

              auto       a  = diagonal_heavy<T>(ld * std::max<std::ptrdiff_t>(n, 1), n, 22);
              auto       A  = mbs_test::matrix(a, n, n, l, ld);
              for(std::ptrdiff_t i = 0; i < n; ++i) A(i, i) = T(2);
              with_triangle(u, d, t, A, [ & ](auto V) { mbs::trsv(V, mbs_test::view(x, n, inc)); });
              oracle::trsv(oracle::order(l),
                           oracle::uplo(u),
                           oracle::trans(t),
                           oracle::diag(d),
                           ni,
                           a.data(),
                           li,
                           rx.data(),
                           int(inc));
              TTS_LESS_EQUAL(mbs_test::distance(x, rx), bound<T>(n));

              x = rx        = ox;
              auto const kl = u == mbs::uplo::lower ? k : 0;
              auto const ku = u == mbs::uplo::upper ? k : 0;
              auto       b  = diagonal_heavy<T>((k + 1) * std::max<std::ptrdiff_t>(n, 1), n, 23);
              auto const B  = mbs_test::band(b, l, n, n, kl, ku, k + 1);
              for(std::ptrdiff_t i = 0; i < n; ++i) B(i, i) = T(2);
              with_triangle(u, d, t, B, [ & ](auto V) { mbs::tbsv(V, mbs_test::view(x, n, inc)); });
              oracle::tbsv(oracle::order(l),
                           oracle::uplo(u),
                           oracle::trans(t),
                           oracle::diag(d),
                           ni,
                           int(k),
                           b.data(),
                           int(k + 1),
                           rx.data(),
                           int(inc));
              TTS_LESS_EQUAL(mbs_test::distance(x, rx), bound<T>(k + 1));

              x = rx = ox;
              auto p = diagonal_heavy<T>(std::max<std::ptrdiff_t>(1, n * (n + 1) / 2), n, 24);
              set_packed_diagonal(p, n, l, u);
              with_triangle(u,
                            d,
                            t,
                            mbs::packed(p.data(), n, l),
                            [ & ](auto V) { mbs::tpsv(V, mbs_test::view(x, n, inc)); });
              oracle::tpsv(oracle::order(l),
                           oracle::uplo(u),
                           oracle::trans(t),
                           oracle::diag(d),
                           ni,
                           p.data(),
                           rx.data(),
                           int(inc));
              TTS_LESS_EQUAL(mbs_test::distance(x, rx), bound<T>(n));
            }
};

TTS_CASE_TPL("Check that mbs::trmv and mbs::trsv skip a column whose element of x is zero",
             float,
             double)
<typename T>(tts::type<T>)
{
  T const              inf = std::numeric_limits<T>::infinity();
  std::ptrdiff_t const n   = 7;
  std::vector<T>       a(std::size_t(n * n), T(0));
  for(std::ptrdiff_t j = 0; j < n; ++j) a[ std::size_t(j * n + j) ] = T(1);
  a[ std::size_t(1 * n + 5) ] = inf;
  a[ std::size_t(2 * n + 3) ] = inf;
  a[ std::size_t(2 * n + 2) ] = T(0);
  a[ std::size_t(4 * n + 6) ] = inf;
  auto const           A      = mbs::matrix_view<T const>(a.data(), n, n, mbs::layout::col_major);
  std::vector<T> const expected {T(1), T(0), T(0), T(1), T(0), T(1), T(1)};

  std::vector<T>       x = expected;
  mbs::trmv(mbs::lower(A), mbs_test::view(x, n, 1));
  TTS_EQUAL(x, expected);

  x = expected;
  mbs::trsv(mbs::lower(A), mbs_test::view(x, n, 1));
  TTS_EQUAL(x, expected);
};

TTS_CASE_TPL("Check mbs::ger, mbs::syr, mbs::spr, mbs::syr2, and mbs::spr2 against the BLAS",
             float,
             double)
<typename T>(tts::type<T>)
{
  for(auto l: mbs_test::layouts)
    for(std::ptrdiff_t n: orders)
      for(auto inc: incs)
      {
        std::ptrdiff_t const m  = n + 3;
        std::ptrdiff_t const ld = (l == mbs::layout::col_major ? m : n) + 1;
        auto                 a  = mbs_test::random<T>(ld * std::max(m, n), 25);
        auto                 ra = a;
        auto                 x  = mbs_test::random<T>(mbs_test::extent<T>(m, inc), 26);
        auto                 y  = mbs_test::random<T>(mbs_test::extent<T>(m, inc), 27);

        mbs::ger(T(1.5),
                 mbs_test::view(x, m, inc),
                 mbs_test::view(y, n, inc),
                 mbs_test::matrix(a, m, n, l, ld));
        oracle::ger(oracle::order(l),
                    int(m),
                    int(n),
                    T(1.5),
                    x.data(),
                    int(inc),
                    y.data(),
                    int(inc),
                    ra.data(),
                    int(ld));
        TTS_LESS_EQUAL(mbs_test::distance(a, ra), 4 * eps<T>);

        for(auto u: parts)
        {
          auto const ni = int(n);
          auto const li = int(n + 1);
          auto const vx = mbs_test::view(x, n, inc);
          auto const vy = mbs_test::view(y, n, inc);

          ra            = a;
          with_part(
              u, mbs_test::matrix(a, n, n, l, n + 1), [ & ](auto A) { mbs::syr(T(1.5), vx, A); });
          oracle::syr(
              oracle::order(l), oracle::uplo(u), ni, T(1.5), x.data(), int(inc), ra.data(), li);
          TTS_LESS_EQUAL(mbs_test::distance(a, ra), 4 * eps<T>);

          ra = a;
          with_part(u, mbs::packed(a.data(), n, l), [ & ](auto A) { mbs::spr(T(1.5), vx, A); });
          oracle::spr(oracle::order(l), oracle::uplo(u), ni, T(1.5), x.data(), int(inc), ra.data());
          TTS_LESS_EQUAL(mbs_test::distance(a, ra), 4 * eps<T>);

          ra = a;
          with_part(u,
                    mbs_test::matrix(a, n, n, l, n + 1),
                    [ & ](auto A) { mbs::syr2(T(1.5), vx, vy, A); });
          oracle::syr2(oracle::order(l),
                       oracle::uplo(u),
                       ni,
                       T(1.5),
                       x.data(),
                       int(inc),
                       y.data(),
                       int(inc),
                       ra.data(),
                       li);
          TTS_LESS_EQUAL(mbs_test::distance(a, ra), 8 * eps<T>);

          ra = a;
          with_part(
              u, mbs::packed(a.data(), n, l), [ & ](auto A) { mbs::spr2(T(1.5), vx, vy, A); });
          oracle::spr2(oracle::order(l),
                       oracle::uplo(u),
                       ni,
                       T(1.5),
                       x.data(),
                       int(inc),
                       y.data(),
                       int(inc),
                       ra.data());
          TTS_LESS_EQUAL(mbs_test::distance(a, ra), 8 * eps<T>);
        }
      }
};

TTS_CASE("Check that a triangular routine refuses a plain matrix")
{
  double                   v = 0;
  mbs::matrix_view<double> a(&v, 1, 1, mbs::layout::col_major);
  mbs::vector_view<double> x(&v, 1);
  TTS_EXPECT_NOT_COMPILES(a, x, { mbs::trsv(a, x); });
  TTS_EXPECT_NOT_COMPILES(a, x, { mbs::symv(1., mbs::unit_diagonal(mbs::upper(a)), x, 0., x); });
  TTS_EXPECT_COMPILES(a, x, { mbs::trsv(mbs::unit_diagonal(mbs::lower(a)), x); });
};
