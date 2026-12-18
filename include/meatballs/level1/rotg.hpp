//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <meatballs/concepts.hpp>

#include <eve/module/core.hpp>
#include <eve/module/math.hpp>

namespace mbs
{
  //================================================================================================
  //! @defgroup meatballs_rotg mbs::rotg
  //! @ingroup meatballs_level1
  //! @brief Builds a Givens rotation that zeroes the second component of a vector.
  //================================================================================================
  //! @ingroup meatballs_rotg
  //!
  //! Computes the cosine `c` and the sine `s` of the plane rotation that maps the vector (a, b) to
  //! (r, 0).
  //!
  //! The value r is the Euclidean norm of (a, b), with the sign of `a` if |a| is greater than |b|,
  //! and with the sign of `b` otherwise. A zero `b` gives c = 1 and s = 0, and leaves `a`
  //! unchanged. A zero `a` and a nonzero `b` give c = 0 and s = 1.
  //!
  //! On return, `a` contains r, and `b` contains the value z of the reference BLAS, from which a
  //! caller rebuilds `c` and `s`. The value z is `s` if |a| is greater than |b|, 1 / c if c is not
  //! zero, and 1 otherwise.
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
  //!   template<real T> void rotg(T& a, T& b, T& c, T& s) noexcept;
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `a`: first component, replaced by \f$r\f$.
  //! - `b`: second component, replaced by \f$z\f$.
  //! - `c`: cosine of the rotation.
  //! - `s`: sine of the rotation.
  //!
  //! @groupheader{Example}
  //! @snippet doc/level1/rotg.cpp snippet
  //================================================================================================
  template<real T> void rotg(T& a, T& b, T& c, T& s) noexcept
  {
    T const aa  = eve::abs(a);
    T const ab  = eve::abs(b);
    T const roe = aa > ab ? a : b;
    if(ab == T(0))
    {
      c = T(1);
      s = T(0);
      b = T(0);
      return;
    }
    if(aa == T(0))
    {
      c = T(0);
      s = T(1);
      a = b;
      b = T(1);
      return;
    }
    T const r = eve::copysign(eve::hypot[ eve::pedantic ](a, b), roe);
    c         = a / r;
    s         = b / r;
    T z       = T(1);
    if(aa > ab) z = s;
    if(aa <= ab && c != T(0)) z = T(1) / c;
    a = r;
    b = z;
  }
}
