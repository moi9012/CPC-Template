#include <iostream>
#include <vector>
#include <CPCL/DS/BIT.hpp>
int main() {
  std::vector<long long> a = {3, 2, 4, 5, 1, 1, 5, 3};
  CPCL::BIT<long long> bit(a);
  std::cout << bit.range_sum(0, 4) << '\n';  // 14
  bit.add(2, -3);
  std::cout << bit.range_sum(0, 4) << '\n';  // 11
}
