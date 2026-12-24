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
  std::vector<double>    a = {2, 1, 0, 3}, b = {1, 1, 1, 2};
  mbs::matrix_view const A(a.data(), 2, 2, mbs::layout::col_major);
  mbs::matrix_view const B(b.data(), 2, 2, mbs::layout::col_major);

  // B is replaced by the product
  mbs::trmm(1., mbs::lower(A), B);

  std::cout << "B = " << B(0, 0) << " " << B(0, 1) << "\n";
  std::cout << "    " << B(1, 0) << " " << B(1, 1) << "\n";
}
//! [snippet]
