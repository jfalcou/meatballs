//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include "test.hpp"

#include <array>
#include <limits>
#include <vector>

using mbs_test::eps;

namespace
{
  constexpr bool                          choices[] = {false, true};

  constexpr std::array<std::ptrdiff_t, 3> shapes[]  = {
      {  0,   3,   4},
      {  3,   0,   4},
      {  3,   4,   0},
      {  1,   1,   1},
      {  5,   7,   3},
      { 33,  17,  65},
      {130,  70, 300},
      {203, 301,  97},
      { 17, 513,   9}
  };

  template<typename T> T                  bound(std::ptrdiff_t k) { return 4 * T(k + 2) * eps<T>; }

  constexpr std::array<std::ptrdiff_t, 2> pairs[] = {
      {  1,   1},
      {  5,   3},
      { 33,  70},
      {130,  17},
      {203, 301}
  };

  constexpr mbs::uplo       parts[] = {mbs::uplo::lower, mbs::uplo::upper};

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

  template<typename T>
  auto square(std::vector<T>& a, std::ptrdiff_t n, mbs::layout l, bool heavy, unsigned seed)
  {
    std::ptrdiff_t const ld = n + 2;
    a                       = mbs_test::random<T>(std::size_t(ld * n + 1), seed);
    if(heavy)
    {
      for(auto& e: a) e /= T(n + 1);
      for(std::ptrdiff_t i = 0; i < n; ++i) a[ std::size_t(i * ld + i) ] = T(2);
    }
    return std::pair {mbs::matrix_view<T const>(a.data(), n, n, l, ld), int(ld)};
  }

  template<typename T>
  void poison(std::vector<T>& a, std::ptrdiff_t n, mbs::layout l, mbs::uplo u, bool unit)
  {
    std::ptrdiff_t const ld = n + 2;
    for(std::ptrdiff_t j = 0; j < n; ++j)
      for(std::ptrdiff_t i = 0; i < n; ++i)
        if((u == mbs::uplo::lower ? i < j : i > j) || (unit && i == j))
          a[ std::size_t(l == mbs::layout::col_major ? i + j * ld : i * ld + j) ] =
              std::numeric_limits<T>::quiet_NaN();
  }

  template<typename T>
  auto general(std::vector<T>& c, std::ptrdiff_t m, std::ptrdiff_t n, mbs::layout l, unsigned seed)
  {
    std::ptrdiff_t const ld =
        std::max<std::ptrdiff_t>(1, (l == mbs::layout::col_major ? m : n) + 1);
    c = mbs_test::random<T>(std::size_t(ld * std::max(m, n) + 1), seed);
    return std::pair {mbs_test::matrix(c, m, n, l, ld), int(ld)};
  }

  template<typename T>
  auto operand(std::vector<T>& a,
               std::ptrdiff_t  r,
               std::ptrdiff_t  c,
               bool            t,
               mbs::layout     l,
               unsigned        seed = 0)
  {
    auto const rows = t ? c : r;
    auto const cols = t ? r : c;
    auto const ld   = std::max<std::ptrdiff_t>(1, (l == mbs::layout::col_major ? rows : cols) + 3);
    a = mbs_test::random<T>(std::size_t(ld * std::max(rows, cols) + 1), unsigned(r + 7 * c) + seed);
    return std::pair {mbs::matrix_view<T const>(a.data(), rows, cols, l, ld), int(ld)};
  }
}

TTS_CASE_TPL("Check mbs::gemm against the BLAS", float, double)
<typename T>(tts::type<T>)
{
  for(auto l: mbs_test::layouts)
    for(bool ta: choices)
      for(bool tb: choices)
        for(auto [ m, n, k ]: shapes)
          for(T beta: {T(0), T(0.5)})
          {
            std::vector<T> a, b;
            auto const [ A, lda ] = operand(a, m, k, ta, l);
            auto const [ B, ldb ] = operand(b, k, n, tb, l);
            std::ptrdiff_t const ldc =
                std::max<std::ptrdiff_t>(1, (l == mbs::layout::col_major ? m : n) + 1);
            auto       c   = mbs_test::random<T>(std::size_t(ldc * std::max(m, n) + 1), 5);
            auto       rc  = c;
            auto const C   = mbs_test::matrix(c, m, n, l, ldc);

            auto const opa = [ & ](auto f) { return ta ? f(mbs::transpose(A)) : f(A); };
            opa(
                [ & ](auto const& oa)
                {
                  if(tb) mbs::gemm(T(1.5), oa, mbs::transpose(B), beta, C);
                  else mbs::gemm(T(1.5), oa, B, beta, C);
                  return 0;
                });
            oracle::gemm(oracle::order(l),
                         oracle::trans(ta),
                         oracle::trans(tb),
                         int(m),
                         int(n),
                         int(k),
                         T(1.5),
                         a.data(),
                         lda,
                         b.data(),
                         ldb,
                         beta,
                         rc.data(),
                         int(ldc));
            TTS_LESS_EQUAL(mbs_test::distance(c, rc), bound<T>(k));
          }
};

TTS_CASE_TPL("Check mbs::gemm on a matrix with no contiguous dimension", float, double)
<typename T>(tts::type<T>)
{
  std::ptrdiff_t const m = 37, n = 29, k = 41;
  auto const           a = mbs_test::random<T>(std::size_t(m * k), 1);
  auto const           b = mbs_test::random<T>(std::size_t(k * n), 2);
  auto                 c = mbs_test::random<T>(std::size_t(2 * m * n), 3);
  std::vector<T>       r(std::size_t(m * n));
  for(std::ptrdiff_t j = 0; j < n; ++j)
    for(std::ptrdiff_t i = 0; i < m; ++i)
      r[ std::size_t(i + j * m) ] = c[ std::size_t(2 * (i + j * m)) ];

  mbs::matrix_view<T const> const A(a.data(), m, k, mbs::layout::col_major);
  mbs::matrix_view<T const> const B(b.data(), k, n, mbs::layout::col_major);
  mbs::gemm(T(2), A, B, T(-1), mbs::matrix_view<T>(c.data(), m, n, 2, 2 * m));
  oracle::gemm(CblasColMajor,
               CblasNoTrans,
               CblasNoTrans,
               int(m),
               int(n),
               int(k),
               T(2),
               a.data(),
               int(m),
               b.data(),
               int(k),
               T(-1),
               r.data(),
               int(m));

  std::vector<T> got(std::size_t(m * n));
  for(std::ptrdiff_t j = 0; j < n; ++j)
    for(std::ptrdiff_t i = 0; i < m; ++i)
      got[ std::size_t(i + j * m) ] = c[ std::size_t(2 * (i + j * m)) ];
  TTS_LESS_EQUAL(mbs_test::distance(got, r), bound<T>(k));
};

TTS_CASE_TPL(
    "Check that mbs::gemm reads neither a nor b when alpha is zero nor c when beta is zero",
    float,
    double)
<typename T>(tts::type<T>)
{
  T const        nan = std::numeric_limits<T>::quiet_NaN();
  std::vector<T> a(16, nan), c(16, T(2));
  auto const     A = mbs::matrix_view<T const>(a.data(), 4, 4, mbs::layout::col_major);
  mbs::gemm(T(0), A, A, T(0.5), mbs::matrix_view<T>(c.data(), 4, 4, mbs::layout::col_major));
  TTS_EQUAL(c, std::vector<T>(16, T(1)));

  std::vector<T> one(16, T(1)), z(16, nan);
  auto const     O = mbs::matrix_view<T const>(one.data(), 4, 4, mbs::layout::col_major);
  mbs::gemm(T(1), O, O, T(0), mbs::matrix_view<T>(z.data(), 4, 4, mbs::layout::col_major));
  TTS_EQUAL(z, std::vector<T>(16, T(4)));
};

TTS_CASE_TPL("Check mbs::symm against the BLAS", float, double)
<typename T>(tts::type<T>)
{
  for(auto l: mbs_test::layouts)
    for(bool right: choices)
      for(auto u: parts)
        for(auto [ m, n ]: pairs)
          for(T beta: {T(0), T(0.5)})
          {
            std::vector<T> a, b, c;
            auto const     order  = right ? n : m;
            auto const [ A, lda ] = square(a, order, l, false, 3);
            auto const [ B, ldb ] = general(b, m, n, l, 4);
            auto const [ C, ldc ] = general(c, m, n, l, 5);
            auto rc               = c;
            poison(a, order, l, u, false);
            with_part(u,
                      A,
                      [ & ](auto t)
                      {
                        if(right) mbs::symm(T(1.5), B, t, beta, C);
                        else mbs::symm(T(1.5), t, B, beta, C);
                      });
            oracle::symm(oracle::order(l),
                         oracle::side(right),
                         oracle::uplo(u),
                         int(m),
                         int(n),
                         T(1.5),
                         a.data(),
                         lda,
                         b.data(),
                         ldb,
                         beta,
                         rc.data(),
                         ldc);
            TTS_LESS_EQUAL(mbs_test::distance(c, rc), bound<T>(order));
          }
};

TTS_CASE_TPL("Check mbs::syrk and mbs::syr2k against the BLAS", float, double)
<typename T>(tts::type<T>)
{
  for(auto l: mbs_test::layouts)
    for(bool t: choices)
      for(auto u: parts)
        for(auto [ n, k ]: pairs)
          for(T beta: {T(0), T(0.5)})
          {
            std::vector<T> a, b, c;
            auto const [ A, lda ] = operand(a, n, k, t, l);
            auto const [ B, ldb ] = operand(b, n, k, t, l, 11);
            auto const [ C, ldc ] = general(c, n, n, l, 6);
            auto       rc         = c;
            auto       c2         = c;
            auto       rc2        = c;
            auto const C2         = mbs_test::matrix(c2, n, n, l, ldc);
            auto const op         = [ & ](auto const& x) { return t ? mbs::transpose(x) : x; };
            with_part(u, C, [ & ](auto tc) { mbs::syrk(T(1.5), op(A), beta, tc); });
            with_part(u, C2, [ & ](auto tc) { mbs::syr2k(T(1.5), op(A), op(B), beta, tc); });
            oracle::syrk(oracle::order(l),
                         oracle::uplo(u),
                         oracle::trans(t),
                         int(n),
                         int(k),
                         T(1.5),
                         a.data(),
                         lda,
                         beta,
                         rc.data(),
                         ldc);
            oracle::syr2k(oracle::order(l),
                          oracle::uplo(u),
                          oracle::trans(t),
                          int(n),
                          int(k),
                          T(1.5),
                          a.data(),
                          lda,
                          b.data(),
                          ldb,
                          beta,
                          rc2.data(),
                          ldc);
            TTS_LESS_EQUAL(mbs_test::distance(c, rc), bound<T>(k));
            TTS_LESS_EQUAL(mbs_test::distance(c2, rc2), bound<T>(2 * k));
          }
};

TTS_CASE_TPL("Check mbs::trmm and mbs::trsm against the BLAS", float, double)
<typename T>(tts::type<T>)
{
  for(auto l: mbs_test::layouts)
    for(bool right: choices)
      for(auto u: parts)
        for(bool t: choices)
          for(bool unit: choices)
            for(auto [ m, n ]: pairs)
            {
              std::vector<T> a, b;
              auto const     order  = right ? n : m;
              auto const [ A, lda ] = square(a, order, l, true, 7);
              poison(a, order, l, u, unit);
              auto const [ B, ldb ] = general(b, m, n, l, 8);
              auto       rb         = b;
              auto       x          = b;
              auto       rx         = b;
              auto const X          = mbs_test::matrix(x, m, n, l, ldb);
              with_triangle(u,
                            unit,
                            t,
                            A,
                            [ & ](auto tri)
                            {
                              if(right)
                              {
                                mbs::trmm(T(1.5), B, tri);
                                mbs::trsm(T(1.5), X, tri);
                              }
                              else
                              {
                                mbs::trmm(T(1.5), tri, B);
                                mbs::trsm(T(1.5), tri, X);
                              }
                            });
              oracle::trmm(oracle::order(l),
                           oracle::side(right),
                           oracle::uplo(u),
                           oracle::trans(t),
                           oracle::diag(unit),
                           int(m),
                           int(n),
                           T(1.5),
                           a.data(),
                           lda,
                           rb.data(),
                           ldb);
              oracle::trsm(oracle::order(l),
                           oracle::side(right),
                           oracle::uplo(u),
                           oracle::trans(t),
                           oracle::diag(unit),
                           int(m),
                           int(n),
                           T(1.5),
                           a.data(),
                           lda,
                           rx.data(),
                           ldb);
              TTS_LESS_EQUAL(mbs_test::distance(b, rb), bound<T>(order));
              TTS_LESS_EQUAL(mbs_test::distance(x, rx), 4 * bound<T>(order));
            }
};

TTS_CASE_TPL(
    "Check that mbs::trmm and mbs::trsm set b to zero without reading a when alpha is zero",
    float,
    double)
<typename T>(tts::type<T>)
{
  T const        nan = std::numeric_limits<T>::quiet_NaN();
  std::vector<T> a(16, nan), b(12, T(3)), x(12, T(3));
  auto const     A = mbs::matrix_view<T const>(a.data(), 4, 4, mbs::layout::col_major);
  mbs::trmm(T(0), mbs::lower(A), mbs::matrix_view<T>(b.data(), 4, 3, mbs::layout::col_major));
  mbs::trsm(T(0), mbs::matrix_view<T>(x.data(), 3, 4, mbs::layout::col_major), mbs::upper(A));
  TTS_EQUAL(b, std::vector<T>(12, T(0)));
  TTS_EQUAL(x, std::vector<T>(12, T(0)));
};

TTS_CASE_TPL("Check mbs::gemm called by the threads of an OpenMP loop", float, double)
<typename T>(tts::type<T>)
{
  std::vector<T>                  a(32 * 32, T(1));
  std::vector<std::vector<T>>     c(8, std::vector<T>(32 * 32));
  mbs::matrix_view<T const> const A(a.data(), 32, 32, mbs::layout::col_major);
#if defined(_OPENMP)
#pragma omp parallel for schedule(static, 1) num_threads(4)
#endif
  for(int i = 0; i < 8; ++i)
    for(int r = 0; r <= i; ++r)
      mbs::gemm(
          T(1), A, A, T(0), mbs::matrix_view<T>(c[ i ].data(), 32, 32, mbs::layout::col_major));
  for(auto const& v: c) TTS_EQUAL(v, std::vector<T>(32 * 32, T(32)));
};
