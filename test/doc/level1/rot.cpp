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
  std::vector<double> x = {1, 0}, y = {0, 1};

  // With c = 0 and s = 1, x is replaced by y and y by -x
  mbs::rot(std::span(x), std::span(y), 0., 1.);

  std::cout << "x = " << x[ 0 ] << " " << x[ 1 ] << "\n";
  std::cout << "y = " << y[ 0 ] << " " << y[ 1 ] << "\n";
}
//! [snippet]
