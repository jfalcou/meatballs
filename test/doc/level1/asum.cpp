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
  std::vector<double> x = {1, -2, 3};

  double const        s = mbs::asum(std::span(x));

  std::cout << "s = " << s << "\n";
}
//! [snippet]
