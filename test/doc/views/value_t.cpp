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
  std::vector<double> const x   = {1, 2, 3};
  auto const                v   = std::span(x);

  // The sum has the element type without its const, so the loop can update it
  mbs::value_t<decltype(v)> sum = 0;
  for(double e: v) sum += e;

  std::cout << "sum = " << sum << "\n";
}
//! [snippet]
