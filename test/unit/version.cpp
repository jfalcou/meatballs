//======================================================================================================================
/*
  MEATBALLS - BLAS levels 1, 2, and 3 in C++20, with EVE and OpenMP
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <meatballs/meatballs.hpp>

#include <iostream>

int main()
{
  std::cout << "meatballs ";
  std::cout << meatballs::version << "\n";

  return meatballs::version.empty() ? 1 : 0;
}
