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
  std::vector<double>    a = {2, 1, 0, 4}, x = {2, 5};

  // The lower triangle of A = [[2, 0], [1, 4]], stored by columns
  mbs::matrix_view const A(a.data(), 2, 2, mbs::layout::col_major);
  mbs::trsv(mbs::lower(A), std::span(x));

  std::cout << "x = " << x[ 0 ] << " " << x[ 1 ] << "\n";
}
//! [snippet]
