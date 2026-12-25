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
  std::vector<double>    a = {2, 1, 99, 3}, b = {1, 1, 0, 2}, c(4);
  mbs::matrix_view const A(a.data(), 2, 2, mbs::layout::col_major);
  mbs::matrix_view const B(b.data(), 2, 2, mbs::layout::col_major);
  mbs::matrix_view const C(c.data(), 2, 2, mbs::layout::col_major);

  // The lower triangle defines the matrix, and the 99 above it is never read
  mbs::symm(1., mbs::lower(A), B, 0., C);

  std::cout << "C = " << C(0, 0) << " " << C(0, 1) << "\n";
  std::cout << "    " << C(1, 0) << " " << C(1, 1) << "\n";
}
//! [snippet]
