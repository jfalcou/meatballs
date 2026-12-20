//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <meatballs/level1/common.hpp>

#include <eve/module/core.hpp>

#include <cstddef>

namespace mbs::detail
{
  template<typename V> struct blue_sums
  {
    static constexpr double tsml = 0x1p-511;
    static constexpr double tbig = 0x1p486;
    static constexpr double ssml = 0x1p537;
    static constexpr double sbig = 0x1p-538;

    V                       small {0};
    V                       medium {0};
    V                       big {0};

    void                    add(V e)
    {
      auto const is_big   = eve::is_greater(e, V(tbig));
      auto const is_small = eve::is_less(e, V(tsml));
      auto const b        = eve::if_else(is_big, e * sbig, eve::zero);
      auto const s        = eve::if_else(is_small, e * ssml, eve::zero);
      auto const m        = eve::if_else(eve::logical_or(is_big, is_small), eve::zero, e);
      big                 = eve::fma(b, b, big);
      small               = eve::fma(s, s, small);
      medium              = eve::fma(m, m, medium);
    }

    blue_sums& operator+=(blue_sums const& o)
    {
      small  += o.small;
      medium += o.medium;
      big    += o.big;
      return *this;
    }

    V norm() const
    {
      bool const has_medium = medium > 0 || eve::is_nan(medium);
      if(big > 0) return eve::sqrt(has_medium ? eve::fma(medium * sbig, sbig, big) : big) / sbig;
      if(small > 0)
      {
        if(!has_medium) return eve::sqrt(small) / ssml;
        V const m    = eve::sqrt(medium);
        V const s    = eve::sqrt(small) / ssml;
        V const ymax = eve::max(m, s);
        V const ymin = eve::min(m, s);
        return eve::sqrt(eve::sqr(ymax) * (1 + eve::sqr(ymin / ymax)));
      }
      return eve::sqrt(medium);
    }
  };

  inline blue_sums<double> blue(double const* p, std::ptrdiff_t n) noexcept
  {
    using wd                       = eve::wide<double>;
    constexpr auto               N = wd::size();
    std::array<blue_sums<wd>, 2> a;
    auto                         i =
        for_vectors<2, N>(n, [ & ](auto q, std::ptrdiff_t o) { a[ q ].add(eve::abs(wd(p + o))); });
    auto const        t = tree_sum(a);
    blue_sums<double> r {eve::reduce(t.small), eve::reduce(t.medium), eve::reduce(t.big)};
    for(; i < n; ++i) r.add(eve::abs(p[ i ]));
    return r;
  }
}

namespace mbs
{
  //================================================================================================
  //! @defgroup meatballs_nrm2 mbs::nrm2
  //! @ingroup meatballs_level1
  //! @brief Computes the Euclidean norm of a vector.
  //================================================================================================
  //! @ingroup meatballs_nrm2
  //!
  //! \f[ \|x\|_2 = \sqrt{\sum_{i=0}^{n-1} x_i^2}. \f]
  //!
  //! The sum of the squares does not overflow for a vector of finite elements. For `float`, it is
  //! computed in `double`.
  //!
  //! For `double`, the sum is split into three sums of squares, one per magnitude range, as in
  //! @ref biblio "Anderson (2017)" and in the reference BLAS since LAPACK 3.10. Each element is
  //! multiplied by a power of 2 chosen according to its magnitude, so that its square neither
  //! overflows nor underflows. That square is then added to the sum for its magnitude, and the
  //! three sums are combined after the loop.
  //!
  //! The result is NaN when an element is NaN, and infinite when an element is infinite and none is
  //! NaN.
  //!
  //! The routine performs between \f$2n\f$ and \f$3n\f$ operations and one square root.
  //!
  //! @groupheader{Header file}
  //! @code
  //! #include <meatballs/meatballs.hpp>
  //! @endcode
  //!
  //! @groupheader{Call Signature}
  //! @code
  //! namespace mbs
  //! {
  //!   template<strided_vector X> value_t<X> nrm2(X const& x) noexcept;
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `x`: vector to measure.
  //!
  //! @subgroupheader{Return value} \f$\sqrt{\sum_i x_i^2}\f$, or zero for an empty vector.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: nrm2](https://www.netlib.org/lapack/explore-html/d1/d2a/group__nrm2.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level1/nrm2.cpp}
  //================================================================================================
  template<strided_vector X> value_t<X> nrm2(X const& x) noexcept
  {
    using T      = value_t<X>;
    auto const v = as_vector(x);
    auto const n = v.size();
    if constexpr(std::same_as<T, float>)
    {
      double s = 0;
      if(v.stride() == 1)
      {
        s = detail::blocked_reduce<double>(
            n,
            [ & ](std::ptrdiff_t lo, std::ptrdiff_t len)
            { return detail::dot_double(v.data() + lo, v.data() + lo, len); });
      }
      else
      {
        for(std::ptrdiff_t i = 0; i < n; ++i) s = eve::fma(double(v[ i ]), double(v[ i ]), s);
      }
      return static_cast<float>(eve::sqrt(s));
    }
    else
    {
      if(v.stride() == 1)
      {
        return detail::blocked_reduce<detail::blue_sums<double>>(
                   n,
                   [ & ](std::ptrdiff_t lo, std::ptrdiff_t len)
                   { return detail::blue(v.data() + lo, len); })
            .norm();
      }
      detail::blue_sums<double> sums;
      for(std::ptrdiff_t i = 0; i < n; ++i) sums.add(eve::abs(v[ i ]));
      return sums.norm();
    }
  }
}
