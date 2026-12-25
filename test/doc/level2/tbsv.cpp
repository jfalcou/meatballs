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
  std::vector<double> s = {2, 1, 4, 1, 4, 0};
  std::vector<double> x = {2, 5, 5};

  auto const A = mbs::band(mbs::matrix_view(s.data(), 2, 3, mbs::layout::col_major), 3, 3, 1, 0);
  mbs::tbsv(mbs::lower(A), std::span(x));

  std::cout << "x = " << x[ 0 ] << " " << x[ 1 ] << " " << x[ 2 ] << "\n";
}
//! [snippet]
