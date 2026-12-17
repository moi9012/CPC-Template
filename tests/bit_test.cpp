#include <cassert>
#include <vector>
#include <CPCL/DS/BIT.hpp>
int main() {
  CPCL::FenwickTree<long long> empty(0);
  assert(empty.size() == 0 && empty.prefix_sum(0) == 0);
  std::vector<long long> a = {3, -2, 7, 0, 5};
  CPCL::BIT<long long> bit(a);
  assert(bit.size() == 5 && bit.prefix_sum(0) == 0);
  assert(bit.prefix_sum(3) == 8 && bit.range_sum(1, 4) == 5);
  assert(bit.range_sum(0, 5) == 13);
  bit.add(1, 10);
  assert(bit.range_sum(0, 5) == 23 && bit.range_sum(1, 2) == 8);
  CPCL::BIT<long long> wide(3);
  wide.add(0, 3000000000LL); wide.add(1, 4000000000LL); wide.add(2, 5000000000LL);
  assert(wide.range_sum(0, 3) == 12000000000LL);
  std::vector<long long> large(100000, 1);
  CPCL::FenwickTree<long long> built(large);
  assert(built.prefix_sum(100000) == 100000);
  built.add(99999, 9);
  assert(built.range_sum(99999, 100000) == 10);
}
