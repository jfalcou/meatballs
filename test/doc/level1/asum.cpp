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
