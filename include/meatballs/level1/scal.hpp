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
  //! Computes \f$x \leftarrow \alpha x\f$.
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
  //! @groupheader{Example}
  //! @snippet doc/level1/scal.cpp snippet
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
