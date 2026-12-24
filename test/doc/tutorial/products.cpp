//======================================================================================================================
/*
  SPDX-FileCopyrightText: MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <iostream>
#include <meatballs/meatballs.hpp>
#include <vector>

int main()
{
  // The symmetric S and the general B by columns, with 99 above the diagonal of S
  std::vector<double>    s = {2, 1, 99, 3}, b = {1, 3, 2, 4}, c(4), d(4);

  mbs::matrix_view const S(s.data(), 2, 2, mbs::layout::col_major);
  mbs::matrix_view const B(b.data(), 2, 2, mbs::layout::col_major);
  mbs::matrix_view const C(c.data(), 2, 2, mbs::layout::col_major);
  mbs::matrix_view const D(d.data(), 2, 2, mbs::layout::col_major);

  mbs::symm(1., mbs::lower(S), B, 0., C);
  mbs::symm(1., B, mbs::lower(S), 0., D);

  std::cout << "S B = " << C(0, 0) << " " << C(0, 1) << "\n";
  std::cout << "      " << C(1, 0) << " " << C(1, 1) << "\n";
  std::cout << "B S = " << D(0, 0) << " " << D(0, 1) << "\n";
  std::cout << "      " << D(1, 0) << " " << D(1, 1) << "\n";
}
//! [snippet]
