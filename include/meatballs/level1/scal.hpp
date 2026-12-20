//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <meatballs/level1/common.hpp>

namespace mbs
{
  //================================================================================================
  //! @defgroup meatballs_scal mbs::scal
  //! @ingroup meatballs_level1
  //! @brief Multiplies a vector by a scalar.
  //================================================================================================
  //! @ingroup meatballs_scal
  //!
  //! \f[ x_i \leftarrow \alpha\, x_i, \qquad i = 0, \ldots, n-1. \f]
  //!
  //! The routine performs \f$n\f$ operations.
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
  //!   template<writable_vector X> void scal(value_t<X> alpha, X const& x) noexcept;
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `alpha`: scalar factor.
  //! - `x`: vector to scale.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: scal](https://www.netlib.org/lapack/explore-html/d2/de8/group__scal.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level1/scal.cpp}
  //================================================================================================
  template<writable_vector X> void scal(value_t<X> alpha, X const& x) noexcept
  {
    auto const v = as_vector(x);
    if(alpha == value_t<X>(1)) return;
    if(v.stride() == 1)
    {
      return detail::blocked(v.size(),
                             [ & ](std::ptrdiff_t lo, std::ptrdiff_t len)
                             { detail::scale(alpha, v.data() + lo, len); });
    }
    for(std::ptrdiff_t i = 0; i < v.size(); ++i) v[ i ] *= alpha;
  }
}
