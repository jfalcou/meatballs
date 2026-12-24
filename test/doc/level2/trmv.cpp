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
  // The lower element, 99, is outside the upper triangle and is not read
  std::vector<double>    a = {1, 99, 2, 3};
  std::vector<double>    x = {1, 1};

  mbs::matrix_view const A(a.data(), 2, 2, mbs::layout::col_major);
  mbs::trmv(mbs::upper(A), std::span(x));

  std::cout << "x = " << x[ 0 ] << " " << x[ 1 ] << "\n";
}
//! [snippet]
