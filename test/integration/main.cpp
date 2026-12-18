//======================================================================================================================
/*
  MEATBALLS - BLAS levels 1, 2, and 3 in C++20, with EVE and OpenMP
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <iostream>

#if defined MEATBALLS_STANDALONE
#include "meatballs.hpp"
#else
#include <meatballs/meatballs.hpp>
#endif

int main()
{
  std::cout << "meatballs ";
  std::cout << meatballs::version << "\n";

  return meatballs::version.empty() ? 1 : 0;
}
