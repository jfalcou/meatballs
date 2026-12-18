//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <meatballs/detail/kernels.hpp>

#include <array>
#include <concepts>
#include <type_traits>

namespace mbs::detail
{
  template<typename X, typename Y>
  concept same_element =
      std::same_as<std::remove_const_t<element_t<X>>, std::remove_const_t<element_t<Y>>>;

  inline double dot_double(float const* x, float const* y, std::ptrdiff_t n) noexcept
  {
    using wd         = eve::wide<double>;
    constexpr auto N = wd::size();
    auto           s = zeros<double, 2>();
    auto const     i = for_vectors<2, N>(
        n,
        [ & ](auto q, std::ptrdiff_t o)
        {
          auto const a = eve::convert(eve::wide<float, N>(x + o), eve::as<double> {});
          auto const b = eve::convert(eve::wide<float, N>(y + o), eve::as<double> {});
          s[ q ]       = eve::fma(a, b, s[ q ]);
        });
    double r = eve::reduce(tree_sum(s));
    for(std::ptrdiff_t j = i; j < n; ++j) r = eve::fma(double(x[ j ]), double(y[ j ]), r);
    return r;
  }

  template<typename VX, typename VY, typename T>
  void apply_rotation(VX const& vx, VY const& vy, std::array<T, 4> h)
  {
    auto const     n = vx.size();
    std::ptrdiff_t i = 0;
    if(vx.stride() == 1 && vy.stride() == 1)
    {
      T* px = vx.data();
      T* py = vy.data();
      i     = for_vectors<1, lanes<T>>(n,
                                       [ & ](auto, std::ptrdiff_t j)
                                       {
                                     wide<T> const a(px + j);
                                     wide<T> const b(py + j);
                                     eve::store(eve::fma(h[ 0 ], a, h[ 1 ] * b), px + j);
                                     eve::store(eve::fma(h[ 2 ], a, h[ 3 ] * b), py + j);
                                       });
    }
    for(; i < n; ++i)
    {
      T const a = vx[ i ];
      T const b = vy[ i ];
      vx[ i ]   = eve::fma(h[ 0 ], a, h[ 1 ] * b);
      vy[ i ]   = eve::fma(h[ 2 ], a, h[ 3 ] * b);
    }
  }
}
