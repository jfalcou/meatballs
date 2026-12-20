#include <iostream>
#include <meatballs/meatballs.hpp>
#include <span>
#include <vector>

int main()
{
  std::vector<float> x = {1, 2, 3}, y = {4, 5, 6};

  // The result is a double, accumulated in double
  double const       d = mbs::dsdot(std::span(x), std::span(y));

  std::cout << "d = " << d << "\n";
}
