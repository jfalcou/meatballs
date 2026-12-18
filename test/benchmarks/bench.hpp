//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! @file
//! Traits shared by the benchmarks: a row runs once on whole buffers, and the table counts flops.
//! Each run prints first the number of threads of meatballs and of OpenBLAS.
#pragma once

#define TTS_MAIN
#include <tts/benchmarks.hpp>

#include <meatballs/meatballs.hpp>

#if defined(__APPLE__)
#include <Accelerate/Accelerate.h>
#else
#include <cblas.h>
#endif

#if defined(_OPENMP)
#include <omp.h>
#endif

#include <cstddef>
#include <cstdio>
#include <span>
#include <string>

namespace mbs_bench
{
  inline int const threads = []
  {
#if defined(_OPENMP)
    int const own = omp_get_max_threads();
#else
    int const own = 1;
#endif
#if defined(__APPLE__)
    std::printf("Threads: meatballs %d\n", own);
#else
    std::printf("Threads: meatballs %d, OpenBLAS %d\n", own, openblas_get_num_threads());
#endif
    return own;
  }();

  template<std::size_t Flops> struct flops
  {
    template<typename T>
    static tts::buffer<std::span<T>> input(tts::type<T>, tts::buffer<T> const& values)
    {
      return {std::span<T>(const_cast<T*>(values.data()), values.size())};
    }

    template<typename T, typename... Others>
    static std::size_t batch(tts::type<T>, tts::buffer<std::span<T>> const& first, Others const&...)
    {
      return Flops * first[ 0 ].size();
    }

    static tts::text unit() { return tts::text("flop"); }
  };

  template<typename T> tts::text title(char const* routine, std::size_t n)
  {
    auto const s = std::string(routine) + (sizeof(T) == 4 ? "<float>" : "<double>") +
                   ", n = " + std::to_string(n);
    return tts::text(s.c_str());
  }

  inline std::size_t epochs(std::size_t work) { return work > (1u << 22) ? 11 : 101; }

  inline std::size_t warmup(std::size_t work) { return work > (1u << 22) ? 2 : 100; }
}
