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

namespace mbs
{
  //================================================================================================
  //! @defgroup meatballs_dsdot mbs::dsdot
  //! @ingroup meatballs_level1
  //! @brief Computes the dot product of two vectors of `float` in `double`.
  //================================================================================================
  //! @ingroup meatballs_dsdot
  //!
  //! The products and their sum are computed in `double`.
  //!
  //! `x` and `y` have the same size.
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
  //!   template<strided_vector X, strided_vector Y> double dsdot(X const& x, Y const& y);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `x`, `y`: vectors of `float` to multiply.
  //!
  //! @subgroupheader{Return value}
  //! \f$\sum_i x_i\,y_i\f$, and zero for empty vectors.
  //!
  //! @groupheader{Example}
  //! @snippet doc/level1/dsdot.cpp snippet
  //================================================================================================
  template<strided_vector X, strided_vector Y>
    requires(detail::same_element<X, Y> && std::same_as<value_t<X>, float>)
  double dsdot(X const& x, Y const& y)
  {
    MEATBALLS_ASSUME(as_vector(x).size() == as_vector(y).size());
    auto const vx = as_vector(x);
    auto const vy = as_vector(y);
    auto const n  = vx.size();
    if(vx.stride() == 1 && vy.stride() == 1)
    {
      return detail::blocked_reduce<double>(
          n,
          [ & ](std::ptrdiff_t lo, std::ptrdiff_t len)
          { return detail::dot_double(vx.data() + lo, vy.data() + lo, len); });
    }
    double s = 0;
    for(std::ptrdiff_t i = 0; i < n; ++i) s = eve::fma(double(vx[ i ]), double(vy[ i ]), s);
    return s;
  }
}
