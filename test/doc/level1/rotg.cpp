//======================================================================================================================
/*
  SPDX-FileCopyrightText: MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <iostream>
#include <meatballs/meatballs.hpp>

int main()
{
  double a = 3, b = 4, c = 0, s = 0;

  // a is replaced by the norm of (a, b), with the sign of b since |b| > |a|
  mbs::rotg(a, b, c, s);

  std::cout << "a = " << a << "\n";
  std::cout << "c = " << c << "\n";
  std::cout << "s = " << s << "\n";
}
//! [snippet]
