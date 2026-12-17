#include <cassert>
#include <CPCL/DS/DSU.hpp>
#include <CPCL/DS/DSU.hpp>

int main() {
  CPCL::DSU dsu(5);
  assert(dsu.count() == 5);
  assert(dsu.unite(0, 1));
  assert(dsu.unite(1, 2));
  assert(!dsu.unite(0, 2));
  assert(dsu.connected(0, 2));
  assert(dsu.size(1) == 3);
  assert(dsu.count() == 3);

  CPCL::WeightedDSU weighted(3);
  assert(weighted.unite(0, 1, 7));
  assert(weighted.unite(1, 2, -2));
  assert(weighted.difference(0, 2) == 5);
  assert(weighted.connected(0, 2));

  // Values beyond 32-bit range guard against accidental int arithmetic.
  CPCL::WeightedDSU weighted64(3);
  assert(weighted64.unite(0, 1, 3000000000LL));
  assert(weighted64.unite(1, 2, 4000000000LL));
  assert(weighted64.difference(0, 2) == 7000000000LL);

  CPCL::RollbackDSU rollback(4);
  int snap = rollback.snapshot();
  rollback.unite(0, 1);
  rollback.unite(1, 2);
  assert(rollback.connected(0, 2));
  rollback.rollback(snap);
  assert(!rollback.connected(0, 2));
  assert(rollback.count() == 4);
}
