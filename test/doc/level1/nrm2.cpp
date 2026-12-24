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
  std::vector<double> x = {3, 4};

  double const        r = mbs::nrm2(std::span(x));

  std::cout << "r = " << r << "\n";
}
//! [snippet]
