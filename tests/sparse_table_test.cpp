#include <cassert>
#include <climits>
#include <random>
#include <vector>

#include <CPCL/DS/SparseTable.hpp>

int main() {
  CPCL::SparseTable empty({});
  assert(empty.size() == 0);

  CPCL::SparseTable one({42});
  assert(one.size() == 1);
  assert(one.range_min(0, 1) == 42);
  assert(one.range_max(0, 1) == 42);

  const std::vector<long long> values = {5, -2, 7, -2, 9, 0, -10};
  CPCL::SparseTable st(values);
  assert(st.size() == 7);
  assert(st.range_min(0, 7) == -10);
  assert(st.range_max(0, 7) == 9);
  assert(st.range_min(1, 4) == -2);
  assert(st.range_max(1, 4) == 7);
  assert(st.range_min(2, 3) == 7);
  assert(st.range_max(2, 3) == 7);
  assert(st.range_min(3, 7) == -10);
  assert(st.range_max(3, 7) == 9);

  CPCL::SparseTable extremes({LLONG_MIN, 0, LLONG_MAX, -1});
  assert(extremes.range_min(0, 4) == LLONG_MIN);
  assert(extremes.range_max(0, 4) == LLONG_MAX);
  assert(extremes.range_min(1, 4) == -1);
  assert(extremes.range_max(1, 4) == LLONG_MAX);

  CPCL::SparseTable same({-7, -7, -7, -7, -7});
  assert(same.range_min(0, 5) == -7);
  assert(same.range_max(1, 4) == -7);

  std::mt19937_64 rng(0x5A17B1EULL);
  for (int trial = 0; trial < 300; ++trial) {
    const int n = 1 + static_cast<int>(rng() % 300);
    std::vector<long long> a(n);
    for (auto& x : a) x = static_cast<long long>(rng() % 2000000001ULL) - 1000000000LL;
    CPCL::SparseTable table(a);
    for (int query = 0; query < 500; ++query) {
      int l = static_cast<int>(rng() % n);
      int r = l + 1 + static_cast<int>(rng() % (n - l));
      long long mn = a[l], mx = a[l];
      for (int i = l + 1; i < r; ++i) {
        mn = std::min(mn, a[i]);
        mx = std::max(mx, a[i]);
      }
      assert(table.range_min(l, r) == mn);
      assert(table.range_max(l, r) == mx);
    }
  }
}
