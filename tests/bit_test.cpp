#include <cassert>
#include <vector>

#include <CPCL/DS/BIT.hpp>

int main() {
  CPCL::BIT<long long> empty(0);
  assert(empty.size() == 0 && empty.query(0) == 0);

  std::vector<long long> values = {3, -2, 7, 0, 5};
  CPCL::BIT<long long> bit(values);
  assert(bit.size() == 5);
  assert(bit.query(0) == 0);
  assert(bit.query(3) == 8);
  assert(bit.query(2, 4) == 5);
  assert(bit.query(1, 5) == 13);

  bit.add(2, 10);
  assert(bit.query(1, 5) == 23);
  assert(bit.query(2, 2) == 8);

  CPCL::BIT<long long> wide(3);
  wide.add(1, 3000000000LL);
  wide.add(2, 4000000000LL);
  wide.add(3, 5000000000LL);
  assert(wide.query(1, 3) == 12000000000LL);

  std::vector<long long> large(100000, 1);
  CPCL::FenwickTree<long long> built(large);
  assert(built.query(100000) == 100000);
  built.add(100000, 9);
  assert(built.query(100000, 100000) == 10);
}
