#pragma once

#include <cassert>
#include <vector>

namespace CPCL {

// Fenwick Tree (Binary Indexed Tree).
// Indices are 1-based. query(x) returns the sum on [1, x],
// and query(l, r) returns the sum on the closed interval [l, r].
// add / query: O(log n); vector construction: O(n).
template <class T = long long>
class BIT {
 public:
  int n;
  std::vector<T> tr;

  explicit BIT(int _n = 0) : n(_n), tr(n + 1, T{}) {
    assert(n >= 0);
  }

  // Convenience constructor; values[0] corresponds to Fenwick index 1.
  explicit BIT(const std::vector<T>& values)
      : n(static_cast<int>(values.size())), tr(n + 1, T{}) {
    for (int i = 1; i <= n; ++i) {
      tr[i] += values[i - 1];
      const int p = i + lowbit(i);
      if (p <= n) tr[p] += tr[i];
    }
  }

  int size() const { return n; }

  // Extract the lowest set bit.
  int lowbit(int x) const { return x & -x; }

  // Add c to position x (1 <= x <= n).
  void add(int x, T c) {
    assert(1 <= x && x <= n);
    for (; x <= n; x += lowbit(x)) tr[x] += c;
  }

  // Prefix sum on [1, x]. query(0) is the empty prefix.
  T query(int x) const {
    assert(0 <= x && x <= n);
    T res{};
    for (; x > 0; x -= lowbit(x)) res += tr[x];
    return res;
  }

  // Range sum on the closed interval [l, r].
  T query(int l, int r) const {
    assert(1 <= l && l <= r && r <= n);
    return query(r) - query(l - 1);
  }
};

// Backward-compatible type name; it follows BIT's 1-based interface.
template <class T = long long>
using FenwickTree = BIT<T>;

}  // namespace CPCL
