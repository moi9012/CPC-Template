#include <cassert>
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
  assert(dsu.components == 3);

  CPCL::WeightedDSU weighted(4);
  weighted.unite(0, 1, 7);
  weighted.unite(1, 2, -2);
  assert(weighted.connected(0, 2));
  assert(weighted.diff(0, 2) == 5);
  assert(weighted.diff(2, 0) == -5);
  assert(!weighted.connected(0, 3));

  CPCL::RollbackDSU rollback(4);
  int snap = rollback.snapshot();
  assert(rollback.unite(0, 1));
  assert(rollback.unite(1, 2));
  assert(rollback.connected(0, 2));
  assert(rollback.components == 2);
  rollback.rollback(snap);
  assert(!rollback.connected(0, 2));
  assert(rollback.components == 4);

  rollback.unite(0, 1);
  int after_merge = rollback.snapshot();
  assert(!rollback.unite(0, 1));
  assert(rollback.snapshot() == after_merge + 1);
  rollback.revert();
  assert(rollback.connected(0, 1));
  rollback.revert();
  assert(!rollback.connected(0, 1));
  assert(rollback.components == 4);
}
