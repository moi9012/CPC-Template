#pragma once

#include <numeric>
#include <utility>
#include <vector>

namespace CPCL {

// Disjoint Set Union with path compression and union by size.
// Indexing is 0-based. Amortized O(alpha(n)) per operation.
class DSU {
 public:
  explicit DSU(int n = 0) : parent_(n), size_(n, 1), components_(n) {
    std::iota(parent_.begin(), parent_.end(), 0);
  }

  int find(int x) {
    return parent_[x] == x ? x : parent_[x] = find(parent_[x]);
  }

  bool unite(int a, int b) {
    a = find(a);
    b = find(b);
    if (a == b) return false;
    if (size_[a] < size_[b]) {
      int tmp = a;
      a = b;
      b = tmp;
    }
    parent_[b] = a;
    size_[a] += size_[b];
    --components_;
    return true;
  }

  bool connected(int a, int b) { return find(a) == find(b); }
  int size(int x) { return size_[find(x)]; }
  int count() const { return components_; }

 private:
  std::vector<int> parent_;
  std::vector<int> size_;
  int components_;
};

// Weighted DSU.
// diff[x] stores the potential difference from x to parent[x].
// unite(x, y, w) imposes potential(x) - potential(y) = w.
// The structure uses additive integer potentials.
class WeightedDSU {
 public:
  explicit WeightedDSU(int n = 0)
      : parent_(n), diff_(n, 0), size_(n, 1) {
    std::iota(parent_.begin(), parent_.end(), 0);
  }

  int find(int x) {
    if (parent_[x] == x) return x;
    int p = parent_[x];
    int root = find(p);
    diff_[x] += diff_[p];
    return parent_[x] = root;
  }

  // Returns false if x and y were already connected.
  bool unite(int x, int y, long long w) {
    int rx = find(x), ry = find(y);
    if (rx == ry) return false;
    // diff[x] - diff[y] must equal w.
    if (size_[rx] < size_[ry]) {
      parent_[rx] = ry;
      diff_[rx] = diff_[y] + w - diff_[x];
      size_[ry] += size_[rx];
    } else {
      parent_[ry] = rx;
      diff_[ry] = diff_[x] - diff_[y] - w;
      size_[rx] += size_[ry];
    }
    return true;
  }

  bool connected(int x, int y) {
    return find(x) == find(y);
  }

  // Requires x and y to be connected.
  long long difference(int x, int y) {
    find(x);
    find(y);
    return diff_[x] - diff_[y];
  }

 private:
  std::vector<int> parent_;
  std::vector<long long> diff_;
  std::vector<int> size_;
};

// Rollback DSU. Path compression is intentionally omitted.
// snapshot() + rollback(snapshot) supports offline divide-and-conquer.
class RollbackDSU {
 public:
  explicit RollbackDSU(int n = 0)
      : parent_(n), size_(n, 1), components_(n) {
    std::iota(parent_.begin(), parent_.end(), 0);
  }

  int find(int x) const {
    while (parent_[x] != x) x = parent_[x];
    return x;
  }

  bool unite(int a, int b) {
    a = find(a);
    b = find(b);
    if (a == b) {
      history_.push_back({-1, -1});
      return false;
    }
    if (size_[a] < size_[b]) {
      int tmp = a;
      a = b;
      b = tmp;
    }
    history_.push_back({b, a});
    parent_[b] = a;
    size_[a] += size_[b];
    --components_;
    return true;
  }

  int snapshot() const { return static_cast<int>(history_.size()); }

  void rollback(int snap) {
    while (static_cast<int>(history_.size()) > snap) {
      auto [child, root] = history_.back();
      history_.pop_back();
      if (child == -1) continue;
      parent_[child] = child;
      size_[root] -= size_[child];
      ++components_;
    }
  }

  bool connected(int a, int b) const { return find(a) == find(b); }
  int count() const { return components_; }

 private:
  std::vector<int> parent_;
  std::vector<int> size_;
  int components_;
  std::vector<std::pair<int, int>> history_;
};

}  // namespace CPCL
