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
  // Column j of the band storage contains the elements (j - 1, j), (j, j), and (j + 1, j)
  std::vector<double> s = {0, 2, 8, 5, 2, 9, 6, 2, 0};
  std::vector<double> x = {1, 1, 1}, y(3);

  auto const A = mbs::band(mbs::matrix_view(s.data(), 3, 3, mbs::layout::col_major), 3, 3, 1, 1);
  mbs::gbmv(1., A, std::span(x), 0., std::span(y));

  std::cout << "y = " << y[ 0 ] << " " << y[ 1 ] << " " << y[ 2 ] << "\n";
}
//! [snippet]
