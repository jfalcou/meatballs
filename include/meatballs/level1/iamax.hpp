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
  //! @defgroup meatballs_iamax mbs::iamax
  //! @ingroup meatballs_level1
  //! @brief Finds the element of largest absolute value in a vector.
  //================================================================================================
  //! @ingroup meatballs_iamax
  //!
  //! When the vector has a NaN element, the result is the index of the first one.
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
  //!   template<strided_vector X> std::ptrdiff_t iamax(X const& x) noexcept;
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `x`: vector to search.
  //!
  //! @subgroupheader{Return value}
  //! Index from zero of the first element of largest absolute value, and zero for an empty vector.
  //!
  //! @groupheader{Example}
  //! @snippet doc/level1/iamax.cpp snippet
  //================================================================================================
  template<strided_vector X> std::ptrdiff_t iamax(X const& x) noexcept
  {
    using T      = value_t<X>;
    auto const v = as_vector(x);
    if(v.size() <= 0) return 0;
    if(v.stride() == 1)
    {
      std::span<T const> r(v.data(), v.size());
      auto const         larger = [](auto a, auto b)
      {
        return eve::logical_andnot(eve::is_not_less_equal(eve::abs(a), eve::abs(b)),
                                   eve::is_nan(b));
      };
      return eve::algo::min_element(r, larger) - r.begin();
    }
    std::ptrdiff_t k    = 0;
    T              best = eve::abs(v[ 0 ]);
    for(std::ptrdiff_t i = 1; i < v.size() && !eve::is_nan(best); ++i)
    {
      if(eve::is_not_less_equal(eve::abs(v[ i ]), best)) best = eve::abs(v[ k = i ]);
    }
    return k;
  }
}
