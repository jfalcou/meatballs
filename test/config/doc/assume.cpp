//======================================================================================================================
/*
  SPDX-FileCopyrightText: MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#undef NDEBUG
#include <iostream>
#include <meatballs/meatballs.hpp>
#include <span>
#include <stdexcept>
#include <vector>

int main()
{
  std::vector<double> x = {1, 2, 3}, y = {4, 5};

  // With NDEBUG undefined, the size check runs and the handler in mbs_config.hpp throws
  try
  {
    mbs::axpy(2., std::span(x), std::span(y));
  }
  catch(std::logic_error const& e)
  {
    std::cout << "failed check: " << e.what() << "\n";
  }
}
//! [snippet]
