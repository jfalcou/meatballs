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
#include <span>

namespace mbs
{
  //================================================================================================
  //! @defgroup meatballs_rotmg mbs::rotmg
  //! @ingroup meatballs_level1
  //! @brief Builds a modified Givens transformation that zeroes the second component of a scaled
  //! vector.
  //================================================================================================
  //! @ingroup meatballs_rotmg
  //!
  //! Computes the modified Givens matrix \f$H\f$ that maps the vector \f$(x_1, y_1)\f$ to
  //! \f$(x_1', 0)\f$, and the scale factors \f$d_1'\f$ and \f$d_2'\f$ that preserve the weighted
  //! norm.
  //!
  //! \f[ H \begin{pmatrix} x_1 \\ y_1 \end{pmatrix} = \begin{pmatrix} x_1' \\ 0 \end{pmatrix},
  //!     \qquad H^T D' H = D, \f]
  //! where \f$D = \mathrm{diag}(d_1, d_2)\f$ and \f$D' = \mathrm{diag}(d_1', d_2')\f$. The matrix
  //! \f$G = D'^{1/2} H D^{-1/2}\f$ is then the plane rotation that maps
  //! \f$(\sqrt{d_1}\,x_1, \sqrt{d_2}\,y_1)\f$ to \f$(\sqrt{d_1'}\,x_1', 0)\f$, and applying \f$H\f$
  //! performs this rotation on the scaled vectors without a square root.
  //!
  //! On return, `d1`, `d2`, and `x1` contain \f$d_1'\f$, \f$d_2'\f$, and \f$x_1'\f$, and the array
  //! `param` contains \f$H\f$ in the form used by mbs::rotm.
  //!
  //! The routine rescales \f$H\f$ by powers of 4096 so that \f$d_1'\f$ and \f$d_2'\f$ stay between
  //! \f$4096^{-2}\f$ and \f$4096^2\f$. This rescaling is exact.
  //!
  //! If `d1` is negative, `d1`, `d2`, `x1`, and the elements of \f$H\f$ are set to zero, and the
  //! flag to -1.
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
  //!   template<real T> void rotmg(T& d1, T& d2, T& x1, T y1, std::span<T, 5> param) noexcept;
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `d1`, `d2`: scale factors of the two components, updated.
  //! - `x1`: first component, updated.
  //! - `y1`: second component.
  //! - `param`: flag and elements of \f$H\f$, in the layout mbs::rotm takes.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: rotmg](https://www.netlib.org/lapack/explore-html/d3/dd5/group__rotmg.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level1/rotmg.cpp}
  //================================================================================================
  template<real T> void rotmg(T& d1, T& d2, T& x1, T y1, std::span<T, 5> param) noexcept
  {
    constexpr T gam    = 4096;
    constexpr T gamsq  = gam * gam;
    constexpr T rgamsq = T(1) / gamsq;

    T           flag = 0, h11 = 0, h12 = 0, h21 = 0, h22 = 0;

    if(d1 < T(0))
    {
      flag = -1;
      d1 = d2 = x1 = 0;
    }
    else
    {
      T const p2 = d2 * y1;
      if(p2 == T(0))
      {
        param[ 0 ] = -2;
        return;
      }
      T const p1 = d1 * x1;
      T const q2 = p2 * y1;
      T const q1 = p1 * x1;
      if(eve::abs(q1) > eve::abs(q2))
      {
        h21       = -y1 / x1;
        h12       = p2 / p1;
        T const u = T(1) - h12 * h21;
        if(u > T(0))
        {
          flag  = 0;
          d1   /= u;
          d2   /= u;
          x1   *= u;
        }
        else
        {
          flag = -1;
          h11 = h12 = h21 = h22 = 0;
          d1 = d2 = x1 = 0;
        }
      }
      else if(q2 < T(0))
      {
        flag = -1;
        h11 = h12 = h21 = h22 = 0;
        d1 = d2 = x1 = 0;
      }
      else
      {
        flag         = 1;
        h11          = p1 / p2;
        h22          = x1 / y1;
        T const u    = T(1) + h11 * h22;
        T const temp = d2 / u;
        d2           = d1 / u;
        d1           = temp;
        x1           = y1 * u;
      }

      auto const fix_flag = [ & ]
      {
        if(flag == T(0))
        {
          h11 = h22 = 1;
        }
        else if(flag == T(1))
        {
          h21 = -1;
          h12 = 1;
        }
        flag = -1;
      };

      if(d1 != T(0))
      {
        while(d1 <= rgamsq || d1 >= gamsq)
        {
          fix_flag();
          if(d1 <= rgamsq)
          {
            d1  *= gamsq;
            x1  /= gam;
            h11 /= gam;
            h12 /= gam;
          }
          else
          {
            d1  /= gamsq;
            x1  *= gam;
            h11 *= gam;
            h12 *= gam;
          }
        }
      }

      if(d2 != T(0))
      {
        while(eve::abs(d2) <= rgamsq || eve::abs(d2) >= gamsq)
        {
          fix_flag();
          if(eve::abs(d2) <= rgamsq)
          {
            d2  *= gamsq;
            h21 /= gam;
            h22 /= gam;
          }
          else
          {
            d2  /= gamsq;
            h21 *= gam;
            h22 *= gam;
          }
        }
      }
    }

    if(flag < T(0))
    {
      param[ 1 ] = h11;
      param[ 2 ] = h21;
      param[ 3 ] = h12;
      param[ 4 ] = h22;
    }
    else if(flag == T(0))
    {
      param[ 2 ] = h21;
      param[ 3 ] = h12;
    }
    else
    {
      param[ 1 ] = h11;
      param[ 4 ] = h22;
    }
    param[ 0 ] = flag;
  }
}
