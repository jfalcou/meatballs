//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <meatballs/level1/common.hpp>

#include <eve/module/algo.hpp>
#include <eve/module/core.hpp>

#include <span>

namespace mbs
{
  //================================================================================================
  //! @defgroup meatballs_asum mbs::asum
  //! @ingroup meatballs_level1
  //! @brief Computes the sum of the absolute values of a vector.
  //================================================================================================
  //! @ingroup meatballs_asum
  //!
  //! \f[ \sum_{i=0}^{n-1} \vert x_i \vert. \f]
  //!
  //! The routine performs \f$n\f$ additions of absolute values.
  //!
  //! Each sum is computed in a different order than in the reference BLAS and can be rounded
  //! differently.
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
  //!   template<strided_vector X> value_t<X> asum(X const& x) noexcept;
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `x`: vector to sum.
  //!
  //! @subgroupheader{Return value} \f$\sum_i |x_i|\f$, or zero for an empty vector.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: asum](https://www.netlib.org/lapack/explore-html/d5/d72/group__asum.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level1/asum.cpp}
  //================================================================================================
  template<strided_vector X> value_t<X> asum(X const& x) noexcept
  {
    using T      = value_t<X>;
    auto const v = as_vector(x);
    if(v.stride() == 1)
    {
      return detail::blocked_reduce<T>(
          v.size(),
          [ & ](std::ptrdiff_t lo, std::ptrdiff_t len)
          {
            return eve::algo::transform_reduce(
                std::span<T const>(v.data() + lo, len), [](auto e) { return eve::abs(e); }, T(0));
          });
    }
    T s = 0;
    for(std::ptrdiff_t i = 0; i < v.size(); ++i) s += eve::abs(v[ i ]);
    return s;
  }
}
