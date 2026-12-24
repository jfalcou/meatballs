//======================================================================================================================
/*
  SPDX-FileCopyrightText: MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <array>
#include <iostream>
#include <meatballs/meatballs.hpp>
#include <span>
#include <vector>

int main()
{
  double                d1 = 1, d2 = 1, x1 = 1;
  std::array<double, 5> param {};

  // param encodes H, which mbs::rotm applies to the original components
  mbs::rotmg(d1, d2, x1, 1., std::span(param));

  std::vector<double> x = {1}, y = {1};
  mbs::rotm(std::span(x), std::span(y), param);

  std::cout << "x = " << x[ 0 ] << "\n";
  std::cout << "y = " << y[ 0 ] << "\n";
}
//! [snippet]
