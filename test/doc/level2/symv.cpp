//======================================================================================================================
/*
  SPDX-FileCopyrightText: MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <iostream>
#include <meatballs/meatballs.hpp>
#include <span>
#include <vector>

int main()
{
  // The upper element, 99, is outside the lower triangle and is not read
  std::vector<double>    a = {2, 1, 99, 3};
  std::vector<double>    x = {1, 1}, y(2);

  mbs::matrix_view const A(a.data(), 2, 2, mbs::layout::col_major);
  mbs::symv(1., mbs::lower(A), std::span(x), 0., std::span(y));

  std::cout << "y = " << y[ 0 ] << " " << y[ 1 ] << "\n";
}
//! [snippet]
