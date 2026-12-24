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
  // Each column contains the superdiagonal and the diagonal of the upper band
  std::vector<double> s = {0, 1, 2, 1, 2, 1};
  std::vector<double> x = {1, 1, 1};

  auto const A = mbs::band(mbs::matrix_view(s.data(), 2, 3, mbs::layout::col_major), 3, 3, 0, 1);
  mbs::tbmv(mbs::upper(A), std::span(x));

  std::cout << "x = " << x[ 0 ] << " " << x[ 1 ] << " " << x[ 2 ] << "\n";
}
//! [snippet]
