#include <iostream>
#include <meatballs/meatballs.hpp>
#include <stdexcept>

int main()
{
  // The handler in mbs_config.hpp throws instead of printing the report to std::cerr
  try
  {
    MEATBALLS_ASSERT(1 + 1 == 3, "arithmetic");
  }
  catch(std::logic_error const& e)
  {
    std::cout << "failed check: " << e.what() << "\n";
  }
}
