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
  std::vector<double>    a = {1, 2}, b = {3, 4}, c(4);
  mbs::matrix_view const A(a.data(), 2, 1, mbs::layout::col_major);
  mbs::matrix_view const B(b.data(), 2, 1, mbs::layout::col_major);
  mbs::matrix_view const C(c.data(), 2, 2, mbs::layout::col_major);

  // Only the upper triangle of C changes
  mbs::syr2k(1., A, B, 0., mbs::upper(C));

  std::cout << "C = " << C(0, 0) << " " << C(0, 1) << "\n";
  std::cout << "    " << C(1, 0) << " " << C(1, 1) << "\n";
}
//! [snippet]
