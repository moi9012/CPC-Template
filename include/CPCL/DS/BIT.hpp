#pragma once
#include <cassert>
#include <vector>
namespace CPCL {
// 0-based Fenwick tree. prefix_sum(r) and range_sum(l,r) use half-open ranges.
// Point add and prefix/range sums: O(log n); vector construction: O(n).
template <class T = long long>
class FenwickTree {
 public:
  explicit FenwickTree(int n = 0) : n_(n), bit_(n + 1, T{}) {}
  explicit FenwickTree(const std::vector<T>& values)
      : n_(static_cast<int>(values.size())), bit_(n_ + 1, T{}) {
    for (int i = 0; i < n_; ++i) {
      bit_[i + 1] += values[i];
      int p = (i + 1) + ((i + 1) & -(i + 1));
      if (p <= n_) bit_[p] += bit_[i + 1];
    }
  }
  int size() const { return n_; }
  void add(int i, T delta) {
    assert(0 <= i && i < n_);
    for (++i; i <= n_; i += i & -i) bit_[i] += delta;
  }
  T prefix_sum(int r) const {
    assert(0 <= r && r <= n_);
    T result{};
    for (; r > 0; r -= r & -r) result += bit_[r];
    return result;
  }
  T range_sum(int l, int r) const {
    assert(0 <= l && l <= r && r <= n_);
    return prefix_sum(r) - prefix_sum(l);
  }
 private:
  int n_;
  std::vector<T> bit_;
};
template <class T = long long>
using BIT = FenwickTree<T>;
}  // namespace CPCL
