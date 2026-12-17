#pragma once

#include <algorithm>
#include <cassert>
#include <vector>

namespace CPCL {

// Range-add / range-sum lazy segment tree.
// Indices are 0-based and all ranges are half-open [l, r).
// Build: O(n); range_add / range_sum: O(log n); space: O(n).
// Values and sums are stored in long long.
class LazySegmentTree {
 public:
  explicit LazySegmentTree(int n)
      : n_(n), tree_(4 * std::max(1, n), 0),
        lazy_(4 * std::max(1, n), 0) {
    assert(n >= 0);
  }

  explicit LazySegmentTree(const std::vector<long long>& values)
      : n_(static_cast<int>(values.size())),
        tree_(4 * std::max(1, static_cast<int>(values.size())), 0),
        lazy_(4 * std::max(1, static_cast<int>(values.size())), 0) {
    if (n_ > 0) build(1, 0, n_, values);
  }

  int size() const { return n_; }

  // Add delta to every element in [l, r).
  void range_add(int l, int r, long long delta) {
    assert(0 <= l && l <= r && r <= n_);
    if (l == r || n_ == 0) return;
    range_add(1, 0, n_, l, r, delta);
  }

  // Return the sum of elements in [l, r).
  long long range_sum(int l, int r) {
    assert(0 <= l && l <= r && r <= n_);
    if (l == r || n_ == 0) return 0;
    return range_sum(1, 0, n_, l, r);
  }

 private:
  int n_;
  std::vector<long long> tree_;
  std::vector<long long> lazy_;

  void build(int p, int l, int r,
             const std::vector<long long>& values) {
    if (r - l == 1) {
      tree_[p] = values[l];
      return;
    }
    int mid = (l + r) >> 1;
    build(p << 1, l, mid, values);
    build(p << 1 | 1, mid, r, values);
    pull(p);
  }

  void pull(int p) {
    tree_[p] = tree_[p << 1] + tree_[p << 1 | 1];
  }

  // Apply an addition to the whole segment represented by p.
  void apply(int p, int len, long long delta) {
    tree_[p] += delta * len;
    lazy_[p] += delta;
  }

  // Propagate a pending addition to the two children.
  void push(int p, int l, int r) {
    if (lazy_[p] == 0 || r - l == 1) return;
    int mid = (l + r) >> 1;
    apply(p << 1, mid - l, lazy_[p]);
    apply(p << 1 | 1, r - mid, lazy_[p]);
    lazy_[p] = 0;
  }

  void range_add(int p, int l, int r, int ql, int qr,
                 long long delta) {
    if (qr <= l || r <= ql) return;
    if (ql <= l && r <= qr) {
      apply(p, r - l, delta);
      return;
    }
    push(p, l, r);
    int mid = (l + r) >> 1;
    range_add(p << 1, l, mid, ql, qr, delta);
    range_add(p << 1 | 1, mid, r, ql, qr, delta);
    pull(p);
  }

  long long range_sum(int p, int l, int r, int ql, int qr) {
    if (qr <= l || r <= ql) return 0;
    if (ql <= l && r <= qr) return tree_[p];
    push(p, l, r);
    int mid = (l + r) >> 1;
    return range_sum(p << 1, l, mid, ql, qr) +
           range_sum(p << 1 | 1, mid, r, ql, qr);
  }
};

}  // namespace CPCL
