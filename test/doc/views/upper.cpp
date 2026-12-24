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
  std::vector<double>    a = {2, 0, 1, 3}, x = {1, 1}, y(2);

  // The symmetric matrix [[2, 1], [1, 3]] is read from its upper triangle, so a[1] is never read
  mbs::matrix_view const A(a.data(), 2, 2, mbs::layout::col_major);
  mbs::symv(1., mbs::upper(A), std::span(x), 0., std::span(y));

  std::cout << "y = " << y[ 0 ] << " " << y[ 1 ] << "\n";
}
//! [snippet]
