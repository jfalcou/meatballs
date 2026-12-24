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
  std::vector<double>    a = {1, 2, 3, 4, 5, 6};
  std::vector<double>    x = {1, 1, 1}, y(2);

  // The 2-by-3 matrix is stored row by row
  mbs::matrix_view const A(a.data(), 2, 3, mbs::layout::row_major);
  mbs::gemv(1., A, std::span(x), 0., std::span(y));

  std::cout << "y = " << y[ 0 ] << " " << y[ 1 ] << "\n";
}
//! [snippet]
