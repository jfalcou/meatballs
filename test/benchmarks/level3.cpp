//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include "bench.hpp"

#include <algorithm>
#include <cmath>
#include <vector>

namespace
{
  constexpr std::size_t orders[] = {64, 512, 2048};

  template<std::size_t Flops> struct cubic : mbs_bench::flops<Flops>
  {
    template<typename T, typename... Others>
    static std::size_t batch(tts::type<T>, tts::buffer<std::span<T>> const& first, Others const&...)
    {
      auto const s = first[ 0 ].size();
      return Flops * s * static_cast<std::size_t>(std::sqrt(double(s)));
    }
  };

  template<typename T> mbs::matrix_view<T> square(std::span<T> a)
  {
    auto const n = static_cast<std::ptrdiff_t>(std::sqrt(double(a.size())));
    return mbs::matrix_view<T>(a.data(), n, n, mbs::layout::col_major);
  }

  template<typename T>
  void oracle_gemm(CBLAS_TRANSPOSE ta,
                   CBLAS_TRANSPOSE tb,
                   std::span<T>    a,
                   std::span<T>    b,
                   std::span<T>    c)
  {
    int const n = static_cast<int>(std::sqrt(double(a.size())));
    if constexpr(std::same_as<T, float>)
      cblas_sgemm(
          CblasColMajor, ta, tb, n, n, n, T(1), a.data(), n, b.data(), n, T(0.5), c.data(), n);
    else
      cblas_dgemm(
          CblasColMajor, ta, tb, n, n, n, T(1), a.data(), n, b.data(), n, T(0.5), c.data(), n);
  }

  template<typename T> void oracle_symm(std::span<T> a, std::span<T> b, std::span<T> c)
  {
    int const n = static_cast<int>(std::sqrt(double(a.size())));
    if constexpr(std::same_as<T, float>)
      cblas_ssymm(CblasColMajor,
                  CblasLeft,
                  CblasLower,
                  n,
                  n,
                  T(1),
                  a.data(),
                  n,
                  b.data(),
                  n,
                  T(0.5),
                  c.data(),
                  n);
    else
      cblas_dsymm(CblasColMajor,
                  CblasLeft,
                  CblasLower,
                  n,
                  n,
                  T(1),
                  a.data(),
                  n,
                  b.data(),
                  n,
                  T(0.5),
                  c.data(),
                  n);
  }

  template<typename T> void oracle_syrk(std::span<T> a, std::span<T> c)
  {
    int const n = static_cast<int>(std::sqrt(double(a.size())));
    if constexpr(std::same_as<T, float>)
      cblas_ssyrk(
          CblasColMajor, CblasLower, CblasNoTrans, n, n, T(1), a.data(), n, T(0.5), c.data(), n);
    else
      cblas_dsyrk(
          CblasColMajor, CblasLower, CblasNoTrans, n, n, T(1), a.data(), n, T(0.5), c.data(), n);
  }

  template<typename T> void oracle_syr2k(std::span<T> a, std::span<T> b, std::span<T> c)
  {
    int const n = static_cast<int>(std::sqrt(double(a.size())));
    if constexpr(std::same_as<T, float>)
      cblas_ssyr2k(CblasColMajor,
                   CblasLower,
                   CblasNoTrans,
                   n,
                   n,
                   T(1),
                   a.data(),
                   n,
                   b.data(),
                   n,
                   T(0.5),
                   c.data(),
                   n);
    else
      cblas_dsyr2k(CblasColMajor,
                   CblasLower,
                   CblasNoTrans,
                   n,
                   n,
                   T(1),
                   a.data(),
                   n,
                   b.data(),
                   n,
                   T(0.5),
                   c.data(),
                   n);
  }

  template<typename T> void oracle_triangular(bool solve, std::span<T> a, std::span<T> b)
  {
    int const n = static_cast<int>(std::sqrt(double(a.size())));
    if constexpr(std::same_as<T, float>)
    {
      if(solve)
        cblas_strsm(CblasColMajor,
                    CblasLeft,
                    CblasLower,
                    CblasNoTrans,
                    CblasNonUnit,
                    n,
                    n,
                    T(1),
                    a.data(),
                    n,
                    b.data(),
                    n);
      else
        cblas_strmm(CblasColMajor,
                    CblasLeft,
                    CblasLower,
                    CblasNoTrans,
                    CblasNonUnit,
                    n,
                    n,
                    T(1),
                    a.data(),
                    n,
                    b.data(),
                    n);
    }
    else
    {
      if(solve)
        cblas_dtrsm(CblasColMajor,
                    CblasLeft,
                    CblasLower,
                    CblasNoTrans,
                    CblasNonUnit,
                    n,
                    n,
                    T(1),
                    a.data(),
                    n,
                    b.data(),
                    n);
      else
        cblas_dtrmm(CblasColMajor,
                    CblasLeft,
                    CblasLower,
                    CblasNoTrans,
                    CblasNonUnit,
                    n,
                    n,
                    T(1),
                    a.data(),
                    n,
                    b.data(),
                    n);
    }
  }
}

TTS_CASE_TPL("Benchmark mbs::gemm", float, double)
<typename T>(tts::type<T>)
{
  for(std::size_t n: orders)
  {
    auto                                  a = tts::bench::random<T>(T(-1), T(1), n * n);
    auto                                  b = tts::bench::random<T>(T(-1), T(1), n * n);
    auto                                  c = tts::bench::random<T>(T(-1), T(1), n * n);
    auto const                            w = n * n * n;

    tts::bench::basic_benchmark<cubic<2>> gemm(
        mbs_bench::title<T>("gemm", n), mbs_bench::epochs(w), mbs_bench::warmup(w));
    TTS_REGISTER_BENCHMARK(
        gemm,
        T,
        "OpenBLAS",
        [](std::span<T> x, std::span<T> y, std::span<T> z)
        { oracle_gemm(CblasNoTrans, CblasNoTrans, x, y, z); },
        a,
        b,
        c);
    TTS_REGISTER_BENCHMARK(
        gemm,
        T,
        "mbs::gemm",
        [](std::span<T> x, std::span<T> y, std::span<T> z)
        { mbs::gemm(T(1), square(x), square(y), T(0.5), square(z)); },
        a,
        b,
        c);
    TTS_REGISTER_BENCHMARK(
        gemm,
        T,
        "OpenBLAS, A transposed",
        [](std::span<T> x, std::span<T> y, std::span<T> z)
        { oracle_gemm(CblasTrans, CblasNoTrans, x, y, z); },
        a,
        b,
        c);
    TTS_REGISTER_BENCHMARK(
        gemm,
        T,
        "mbs::gemm, A transposed",
        [](std::span<T> x, std::span<T> y, std::span<T> z)
        { mbs::gemm(T(1), mbs::transpose(square(x)), square(y), T(0.5), square(z)); },
        a,
        b,
        c);
    gemm.run();

    std::vector<T> u(c.begin(), c.end()), v(c.begin(), c.end());
    oracle_gemm(CblasNoTrans,
                CblasNoTrans,
                std::span(a.data(), n * n),
                std::span(b.data(), n * n),
                std::span(u));
    mbs::gemm(T(1),
              square(std::span(a.data(), n * n)),
              square(std::span(b.data(), n * n)),
              T(0.5),
              square(std::span(v)));
    T err = 0;
    for(std::size_t i = 0; i < n * n; ++i) err = std::max(err, std::abs(u[ i ] - v[ i ]));
    TTS_LESS_EQUAL(err, T(1e-2));
  }
};

TTS_CASE_TPL("Benchmark mbs::symm, mbs::syrk, mbs::syr2k, mbs::trmm, and mbs::trsm", float, double)
<typename T>(tts::type<T>)
{
  for(std::size_t n: orders)
  {
    auto       a = tts::bench::random<T>(T(-1), T(1), n * n);
    auto       b = tts::bench::random<T>(T(-1), T(1), n * n);
    auto       c = tts::bench::random<T>(T(-1), T(1), n * n);
    auto const w = n * n * n;
    for(std::size_t i = 0; i < n * n; ++i) a[ i ] = i % (n + 1) == 0 ? T(2) : a[ i ] / T(n);

    tts::bench::basic_benchmark<cubic<2>> symm(
        mbs_bench::title<T>("symm", n), mbs_bench::epochs(w), mbs_bench::warmup(w));
    TTS_REGISTER_BENCHMARK(
        symm,
        T,
        "OpenBLAS",
        [](std::span<T> x, std::span<T> y, std::span<T> z) { oracle_symm(x, y, z); },
        a,
        b,
        c);
    TTS_REGISTER_BENCHMARK(
        symm,
        T,
        "mbs::symm",
        [](std::span<T> x, std::span<T> y, std::span<T> z)
        { mbs::symm(T(1), mbs::lower(square(x)), square(y), T(0.5), square(z)); },
        a,
        b,
        c);
    symm.run();

    tts::bench::basic_benchmark<cubic<1>> syrk(
        mbs_bench::title<T>("syrk", n), mbs_bench::epochs(w), mbs_bench::warmup(w));
    TTS_REGISTER_BENCHMARK(
        syrk, T, "OpenBLAS", [](std::span<T> x, std::span<T> z) { oracle_syrk(x, z); }, b, c);
    TTS_REGISTER_BENCHMARK(
        syrk,
        T,
        "mbs::syrk",
        [](std::span<T> x, std::span<T> z)
        { mbs::syrk(T(1), square(x), T(0.5), mbs::lower(square(z))); },
        b,
        c);
    syrk.run();

    tts::bench::basic_benchmark<cubic<2>> syr2k(
        mbs_bench::title<T>("syr2k", n), mbs_bench::epochs(w), mbs_bench::warmup(w));
    TTS_REGISTER_BENCHMARK(
        syr2k,
        T,
        "OpenBLAS",
        [](std::span<T> x, std::span<T> y, std::span<T> z) { oracle_syr2k(x, y, z); },
        a,
        b,
        c);
    TTS_REGISTER_BENCHMARK(
        syr2k,
        T,
        "mbs::syr2k",
        [](std::span<T> x, std::span<T> y, std::span<T> z)
        { mbs::syr2k(T(1), square(x), square(y), T(0.5), mbs::lower(square(z))); },
        a,
        b,
        c);
    syr2k.run();

    tts::bench::basic_benchmark<cubic<1>> trmm(
        mbs_bench::title<T>("trmm", n), mbs_bench::epochs(w), mbs_bench::warmup(w));
    TTS_REGISTER_BENCHMARK(
        trmm,
        T,
        "OpenBLAS",
        [](std::span<T> x, std::span<T> y, std::span<T> z)
        {
          std::ranges::copy(z, y.begin());
          oracle_triangular(false, x, y);
        },
        a,
        c,
        b);
    TTS_REGISTER_BENCHMARK(
        trmm,
        T,
        "mbs::trmm",
        [](std::span<T> x, std::span<T> y, std::span<T> z)
        {
          std::ranges::copy(z, y.begin());
          mbs::trmm(T(1), mbs::lower(square(x)), square(y));
        },
        a,
        c,
        b);
    trmm.run();

    tts::bench::basic_benchmark<cubic<1>> trsm(
        mbs_bench::title<T>("trsm", n), mbs_bench::epochs(w), mbs_bench::warmup(w));
    TTS_REGISTER_BENCHMARK(
        trsm,
        T,
        "OpenBLAS",
        [](std::span<T> x, std::span<T> y, std::span<T> z)
        {
          std::ranges::copy(z, y.begin());
          oracle_triangular(true, x, y);
        },
        a,
        c,
        b);
    TTS_REGISTER_BENCHMARK(
        trsm,
        T,
        "mbs::trsm",
        [](std::span<T> x, std::span<T> y, std::span<T> z)
        {
          std::ranges::copy(z, y.begin());
          mbs::trsm(T(1), mbs::lower(square(x)), square(y));
        },
        a,
        c,
        b);
    trsm.run();

    std::vector<T> u(b.begin(), b.end()), v(b.begin(), b.end());
    oracle_triangular(true, std::span(a.data(), n * n), std::span(u));
    mbs::trsm(T(1), mbs::lower(square(std::span(a.data(), n * n))), square(std::span(v)));
    T err = 0;
    for(std::size_t i = 0; i < n * n; ++i) err = std::max(err, std::abs(u[ i ] - v[ i ]));
    TTS_LESS_EQUAL(err, T(1e-2));
  }
};
