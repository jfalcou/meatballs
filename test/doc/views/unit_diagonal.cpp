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
  std::vector<double>    a = {9, 1, 0, 9}, x = {1, 1};

  // The diagonal is taken as ones, so the two 9s in the storage are never read
  mbs::matrix_view const A(a.data(), 2, 2, mbs::layout::col_major);
  mbs::trmv(mbs::unit_diagonal(mbs::lower(A)), std::span(x));

  std::cout << "x = " << x[ 0 ] << " " << x[ 1 ] << "\n";
}
//! [snippet]
