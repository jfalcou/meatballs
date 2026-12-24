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
  // The lower triangle of the symmetric matrix [[1, 2, 4], [2, 3, 5], [4, 5, 6]], by columns
  std::vector<double> ap = {1, 2, 4, 3, 5, 6};
  std::vector<double> x  = {1, 0, 0}, y(3);

  mbs::spmv(1., mbs::lower(mbs::packed(ap.data(), 3)), std::span(x), 0., std::span(y));

  std::cout << "y = " << y[ 0 ] << " " << y[ 1 ] << " " << y[ 2 ] << "\n";
}
//! [snippet]
