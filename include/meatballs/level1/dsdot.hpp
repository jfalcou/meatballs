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
  //! @brief Computes in `double` the dot product of two `float` vectors.
  //================================================================================================
  //! @ingroup meatballs_dsdot
  //!
  //! \f[ x^T y = \sum_{i=0}^{n-1} \hat{x}_i\, \hat{y}_i, \f]
  //! where \f$\hat{x}_i\f$ and \f$\hat{y}_i\f$ are the elements converted exactly to `double`. The
  //! routine performs \f$2n\f$ operations in `double` and does not round its result to `float`.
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
  //! - `x`, `y`: `float` vectors to multiply, of the same size.
  //!
  //! @subgroupheader{Return value} \f$\sum_i x_i\,y_i\f$, or zero for empty vectors.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: dsdot](https://www.netlib.org/lapack/explore-html/d1/dcc/group__dot.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level1/dsdot.cpp}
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
