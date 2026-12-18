//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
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
  std::cout << mbs::version << "\n";

  return mbs::version.empty() ? 1 : 0;
}
