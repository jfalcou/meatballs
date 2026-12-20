#include <iostream>
#include <meatballs/meatballs.hpp>
#include <span>
#include <vector>

int main()
{
  std::vector<double> x = {1, 2, 3}, y = {4, 5, 6};

  double const        d = mbs::dot(std::span(x), std::span(y));

  std::cout << "d = " << d << "\n";
}
