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
  std::vector<double>         x = {1, 2}, y = {3, 4};

  // With the flag -1, the four elements of H are read from param
  std::array<double, 5> const param = {-1, 0, -1, 1, 0};
  mbs::rotm(std::span(x), std::span(y), std::span(param));

  std::cout << "x = " << x[ 0 ] << " " << x[ 1 ] << "\n";
  std::cout << "y = " << y[ 0 ] << " " << y[ 1 ] << "\n";
}
//! [snippet]
