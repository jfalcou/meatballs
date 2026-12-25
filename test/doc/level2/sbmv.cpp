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
  // Each column contains the diagonal and the subdiagonal of the lower band
  std::vector<double> s = {2, -1, 2, -1, 2, 0};
  std::vector<double> x = {1, 1, 1}, y(3);

  auto const A = mbs::band(mbs::matrix_view(s.data(), 2, 3, mbs::layout::col_major), 3, 3, 1, 0);
  mbs::sbmv(1., mbs::lower(A), std::span(x), 0., std::span(y));

  std::cout << "y = " << y[ 0 ] << " " << y[ 1 ] << " " << y[ 2 ] << "\n";
}
//! [snippet]
