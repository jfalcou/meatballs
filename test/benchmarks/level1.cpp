//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include "bench.hpp"

#include <cmath>

namespace
{
  constexpr std::size_t  lengths[] = {1u << 10, 1u << 16, 1u << 22};

  template<typename T> T oracle_dot(std::span<T> x, std::span<T> y)
  {
    int const n = static_cast<int>(x.size());
    if constexpr(std::same_as<T, float>) return cblas_sdot(n, x.data(), 1, y.data(), 1);
    else return cblas_ddot(n, x.data(), 1, y.data(), 1);
  }

  template<typename T> T oracle_nrm2(std::span<T> x)
  {
    int const n = static_cast<int>(x.size());
    if constexpr(std::same_as<T, float>) return cblas_snrm2(n, x.data(), 1);
    else return cblas_dnrm2(n, x.data(), 1);
  }

  template<typename T> void oracle_axpy(T a, std::span<T> x, std::span<T> y)
  {
    int const n = static_cast<int>(x.size());
    if constexpr(std::same_as<T, float>) cblas_saxpy(n, a, x.data(), 1, y.data(), 1);
    else cblas_daxpy(n, a, x.data(), 1, y.data(), 1);
  }
}

TTS_CASE_TPL("Benchmark mbs::axpy, mbs::dot, and mbs::nrm2", float, double)
<typename T>(tts::type<T>)
{
  for(std::size_t n: lengths)
  {
    auto                                             x = tts::bench::random<T>(T(-1), T(1), n);
    auto                                             y = tts::bench::random<T>(T(-1), T(1), n);
    T const                                          a = T(1) / T(1024);
    std::span                                        sx(x.data(), n), sy(y.data(), n);

    tts::bench::basic_benchmark<mbs_bench::flops<2>> axpy(
        mbs_bench::title<T>("axpy", n), mbs_bench::epochs(n), mbs_bench::warmup(n));
    TTS_REGISTER_BENCHMARK(
        axpy, T, "OpenBLAS", [ a ](std::span<T> u, std::span<T> v) { oracle_axpy(a, u, v); }, x, y);
    TTS_REGISTER_BENCHMARK(
        axpy, T, "mbs::axpy", [ a ](std::span<T> u, std::span<T> v) { mbs::axpy(a, u, v); }, x, y);
    axpy.run();

    tts::bench::basic_benchmark<mbs_bench::flops<2>> dot(
        mbs_bench::title<T>("dot", n), mbs_bench::epochs(n), mbs_bench::warmup(n));
    TTS_REGISTER_BENCHMARK(
        dot, T, "OpenBLAS", [](std::span<T> u, std::span<T> v) { return oracle_dot(u, v); }, x, y);
    TTS_REGISTER_BENCHMARK(
        dot, T, "mbs::dot", [](std::span<T> u, std::span<T> v) { return mbs::dot(u, v); }, x, y);
    dot.run();

    tts::bench::basic_benchmark<mbs_bench::flops<2>> nrm2(
        mbs_bench::title<T>("nrm2", n), mbs_bench::epochs(n), mbs_bench::warmup(n));
    TTS_REGISTER_BENCHMARK(nrm2, T, "OpenBLAS", [](std::span<T> u) { return oracle_nrm2(u); }, x);
    TTS_REGISTER_BENCHMARK(nrm2, T, "mbs::nrm2", [](std::span<T> u) { return mbs::nrm2(u); }, x);
    nrm2.run();

    TTS_RELATIVE_EQUAL(mbs::dot(sx, sy), oracle_dot(sx, sy), T(1e-3));
    TTS_RELATIVE_EQUAL(mbs::nrm2(sx), oracle_nrm2(sx), T(1e-5));
  }
};
