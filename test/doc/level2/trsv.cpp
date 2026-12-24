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
  // A = [[2, 0], [1, 4]], with 99 outside the lower triangle
  std::vector<double>    a = {2, 1, 99, 4};
  std::vector<double>    x = {2, 5};

  mbs::matrix_view const A(a.data(), 2, 2, mbs::layout::col_major);
  mbs::trsv(mbs::lower(A), std::span(x));

  std::cout << "x = " << x[ 0 ] << " " << x[ 1 ] << "\n";
}
//! [snippet]
