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
  constexpr std::size_t                    orders[] = {64, 512, 4096};

  template<typename T> mbs::matrix_view<T> square(std::span<T> a)
  {
    auto const n = static_cast<std::ptrdiff_t>(std::sqrt(double(a.size())));
    return mbs::matrix_view<T>(a.data(), n, n, mbs::layout::col_major);
  }

  template<typename T>
  void oracle_gemv(CBLAS_TRANSPOSE t, std::span<T> a, std::span<T> x, std::span<T> y)
  {
    int const n = static_cast<int>(x.size());
    if constexpr(std::same_as<T, float>)
      cblas_sgemv(CblasColMajor, t, n, n, T(1), a.data(), n, x.data(), 1, T(0.5), y.data(), 1);
    else cblas_dgemv(CblasColMajor, t, n, n, T(1), a.data(), n, x.data(), 1, T(0.5), y.data(), 1);
  }

  template<typename T> void oracle_symv(std::span<T> a, std::span<T> x, std::span<T> y)
  {
    int const n = static_cast<int>(x.size());
    if constexpr(std::same_as<T, float>)
      cblas_ssymv(
          CblasColMajor, CblasLower, n, T(1), a.data(), n, x.data(), 1, T(0.5), y.data(), 1);
    else
      cblas_dsymv(
          CblasColMajor, CblasLower, n, T(1), a.data(), n, x.data(), 1, T(0.5), y.data(), 1);
  }

  template<typename T> void oracle_trsv(std::span<T> a, std::span<T> x, std::span<T> b)
  {
    int const n = static_cast<int>(x.size());
    std::ranges::copy(b, x.begin());
    if constexpr(std::same_as<T, float>)
      cblas_strsv(
          CblasColMajor, CblasLower, CblasNoTrans, CblasNonUnit, n, a.data(), n, x.data(), 1);
    else
      cblas_dtrsv(
          CblasColMajor, CblasLower, CblasNoTrans, CblasNonUnit, n, a.data(), n, x.data(), 1);
  }

  template<typename T> void oracle_ger(std::span<T> a, std::span<T> x, std::span<T> y)
  {
    int const n = static_cast<int>(x.size());
    if constexpr(std::same_as<T, float>)
      cblas_sger(CblasColMajor, n, n, T(1e-6), x.data(), 1, y.data(), 1, a.data(), n);
    else cblas_dger(CblasColMajor, n, n, T(1e-6), x.data(), 1, y.data(), 1, a.data(), n);
  }
}

TTS_CASE_TPL("Benchmark mbs::gemv, mbs::symv, mbs::trsv, and mbs::ger", float, double)
<typename T>(tts::type<T>)
{
  for(std::size_t n: orders)
  {
    auto a = tts::bench::random<T>(T(-1), T(1), n * n);
    auto x = tts::bench::random<T>(T(-1), T(1), n);
    auto y = tts::bench::random<T>(T(-1), T(1), n);
    auto b = tts::bench::random<T>(T(-1), T(1), n);
    for(std::size_t i = 0; i < n * n; ++i) a[ i ] = i % (n + 1) == 0 ? T(2) : a[ i ] / T(n);

    auto const                                       w = n * n;

    tts::bench::basic_benchmark<mbs_bench::flops<2>> gemv(
        mbs_bench::title<T>("gemv", n), mbs_bench::epochs(w), mbs_bench::warmup(w));
    TTS_REGISTER_BENCHMARK(
        gemv,
        T,
        "OpenBLAS",
        [](std::span<T> m, std::span<T> u, std::span<T> v) { oracle_gemv(CblasNoTrans, m, u, v); },
        a,
        x,
        y);
    TTS_REGISTER_BENCHMARK(
        gemv,
        T,
        "mbs::gemv",
        [](std::span<T> m, std::span<T> u, std::span<T> v)
        { mbs::gemv(T(1), square(m), u, T(0.5), v); },
        a,
        x,
        y);
    TTS_REGISTER_BENCHMARK(
        gemv,
        T,
        "OpenBLAS, transposed",
        [](std::span<T> m, std::span<T> u, std::span<T> v) { oracle_gemv(CblasTrans, m, u, v); },
        a,
        x,
        y);
    TTS_REGISTER_BENCHMARK(
        gemv,
        T,
        "mbs::gemv, transposed",
        [](std::span<T> m, std::span<T> u, std::span<T> v)
        { mbs::gemv(T(1), mbs::transpose(square(m)), u, T(0.5), v); },
        a,
        x,
        y);
    gemv.run();

    tts::bench::basic_benchmark<mbs_bench::flops<2>> symv(
        mbs_bench::title<T>("symv", n), mbs_bench::epochs(w), mbs_bench::warmup(w));
    TTS_REGISTER_BENCHMARK(
        symv,
        T,
        "OpenBLAS",
        [](std::span<T> m, std::span<T> u, std::span<T> v) { oracle_symv(m, u, v); },
        a,
        x,
        y);
    TTS_REGISTER_BENCHMARK(
        symv,
        T,
        "mbs::symv",
        [](std::span<T> m, std::span<T> u, std::span<T> v)
        { mbs::symv(T(1), mbs::lower(square(m)), u, T(0.5), v); },
        a,
        x,
        y);
    symv.run();

    tts::bench::basic_benchmark<mbs_bench::flops<1>> trsv(
        mbs_bench::title<T>("trsv", n), mbs_bench::epochs(w), mbs_bench::warmup(w));
    TTS_REGISTER_BENCHMARK(
        trsv,
        T,
        "OpenBLAS",
        [](std::span<T> m, std::span<T> u, std::span<T> v) { oracle_trsv(m, u, v); },
        a,
        x,
        b);
    TTS_REGISTER_BENCHMARK(
        trsv,
        T,
        "mbs::trsv",
        [](std::span<T> m, std::span<T> u, std::span<T> v)
        {
          std::ranges::copy(v, u.begin());
          mbs::trsv(mbs::lower(square(m)), u);
        },
        a,
        x,
        b);
    trsv.run();

    tts::bench::basic_benchmark<mbs_bench::flops<2>> ger(
        mbs_bench::title<T>("ger", n), mbs_bench::epochs(w), mbs_bench::warmup(w));
    TTS_REGISTER_BENCHMARK(
        ger,
        T,
        "OpenBLAS",
        [](std::span<T> m, std::span<T> u, std::span<T> v) { oracle_ger(m, u, v); },
        a,
        x,
        y);
    TTS_REGISTER_BENCHMARK(
        ger,
        T,
        "mbs::ger",
        [](std::span<T> m, std::span<T> u, std::span<T> v) { mbs::ger(T(1e-6), u, v, square(m)); },
        a,
        x,
        y);
    ger.run();

    std::vector<T> u(x.begin(), x.end()), v(x.begin(), x.end());
    oracle_trsv(std::span(a.data(), n * n), std::span(u), std::span(b.data(), n));
    std::ranges::copy(std::span(b.data(), n), v.begin());
    mbs::trsv(mbs::lower(square(std::span(a.data(), n * n))), std::span(v));
    T err = 0;
    for(std::size_t i = 0; i < n; ++i) err = std::max(err, std::abs(u[ i ] - v[ i ]));
    TTS_LESS_EQUAL(err, T(1e-3));
  }
};
