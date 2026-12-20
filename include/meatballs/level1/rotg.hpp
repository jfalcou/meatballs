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
  //! Computes the cosine `c` and the sine `s` of the plane rotation that maps the vector
  //! \f$(a, b)\f$ to \f$(r, 0)\f$.
  //!
  //! \f[ r = \sigma \sqrt{a^2 + b^2}, \qquad c = \frac{a}{r}, \qquad s = \frac{b}{r}, \f]
  //! where \f$\sigma\f$ is the sign of \f$a\f$ if \f$\vert a \vert > \vert b \vert\f$, and the sign
  //! of \f$b\f$ otherwise. Then \f$c^2 + s^2 = 1\f$ and
  //!
  //! \f[ \begin{pmatrix} c & s \\ -s & c \end{pmatrix} \begin{pmatrix} a \\ b \end{pmatrix} =
  //!     \begin{pmatrix} r \\ 0 \end{pmatrix}. \f]
  //!
  //! The norm \f$\sqrt{a^2 + b^2}\f$ does not overflow even when \f$a^2 + b^2\f$ exceeds the
  //! largest value of the type.
  //!
  //! If `b` is zero, \f$c = 1\f$, \f$s = 0\f$, \f$z = 0\f$, and `a` is unchanged. If `a` is zero
  //! and `b` is not, \f$c = 0\f$ and \f$s = 1\f$.
  //!
  //! On return, `a` contains \f$r\f$, and `b` contains the value \f$z\f$ defined by the reference
  //! BLAS, from which `c` and `s` can be recovered. Unless `b` is zero, \f$z\f$ is \f$s\f$ if
  //! \f$\vert a \vert > \vert b \vert\f$, \f$1 / c\f$ if \f$c\f$ is not zero, and 1 otherwise.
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
  //! - `c`: set to the cosine of the rotation.
  //! - `s`: set to the sine of the rotation.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: rotg](https://www.netlib.org/lapack/explore-html/d7/dc5/group__rotg.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level1/rotg.cpp}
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
