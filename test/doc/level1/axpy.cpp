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
  std::vector<double> x = {1, 2, 3}, y = {10, 20, 30};

  mbs::axpy(2., std::span(x), std::span(y));

  std::cout << "y = " << y[ 0 ] << " " << y[ 1 ] << " " << y[ 2 ] << "\n";
}
//! [snippet]
