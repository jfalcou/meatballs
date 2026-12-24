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
  // The lower triangle of [[2, 1], [1, 3]], packed column by column
  std::vector<double> ap = {2, 1, 3};
  std::vector<double> x  = {1, 1}, y(2);

  mbs::spmv(1., mbs::lower(mbs::packed(ap.data(), 2)), std::span(x), 0., std::span(y));

  std::cout << "y = " << y[ 0 ] << " " << y[ 1 ] << "\n";
}
//! [snippet]
