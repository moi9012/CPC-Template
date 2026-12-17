#pragma once

#include <algorithm>
#include <cassert>
#include <vector>

namespace CPCL {

// Binary-lifting LCA for a rooted, undirected tree.
// Vertices are 0-indexed. Call build(root) after adding all edges.
// Preprocessing: O(n log n); query / kth_ancestor: O(log n); space: O(n log n).
class LCA {
 public:
  explicit LCA(int n) : graph_(n), depth_(n, 0), built_(false) {
    assert(n > 0);
  }

  int size() const {
    return static_cast<int>(graph_.size());
  }

  void add_edge(int u, int v) {
    assert(!built_);
    assert(0 <= u && u < size());
    assert(0 <= v && v < size());
    assert(u != v);
    graph_[u].push_back(v);
    graph_[v].push_back(u);
  }

  // Iterative traversal avoids recursion-depth problems on chain-shaped trees.
  void build(int root = 0) {
    assert(0 <= root && root < size());

    int levels = 1;
    while ((1LL << levels) <= size()) ++levels;
    up_.assign(levels, std::vector<int>(size(), root));
    depth_.assign(size(), 0);

    std::vector<int> parent(size(), -1);
    std::vector<int> order;
    order.reserve(size());
    order.push_back(root);
    parent[root] = root;

    for (int i = 0; i < static_cast<int>(order.size()); ++i) {
      const int u = order[i];
      for (int v : graph_[u]) {
        if (v == parent[u]) continue;
        parent[v] = u;
        depth_[v] = depth_[u] + 1;
        order.push_back(v);
      }
    }

    assert(static_cast<int>(order.size()) == size());
    up_[0] = parent;

    for (int k = 1; k < levels; ++k) {
      for (int v = 0; v < size(); ++v) {
        up_[k][v] = up_[k - 1][up_[k - 1][v]];
      }
    }
    root_ = root;
    built_ = true;
  }

  int query(int u, int v) const {
    check_vertex(u);
    check_vertex(v);

    if (depth_[u] < depth_[v]) std::swap(u, v);
    u = lift(u, depth_[u] - depth_[v]);
    if (u == v) return u;

    for (int k = static_cast<int>(up_.size()) - 1; k >= 0; --k) {
      if (up_[k][u] != up_[k][v]) {
        u = up_[k][u];
        v = up_[k][v];
      }
    }
    return up_[0][u];
  }

  // Returns the k-th ancestor; k must not exceed depth(u).
  int kth_ancestor(int u, int k) const {
    check_vertex(u);
    assert(0 <= k && k <= depth_[u]);
    return lift(u, k);
  }

  int depth(int u) const {
    check_vertex(u);
    return depth_[u];
  }

  int distance(int u, int v) const {
    const int p = query(u, v);
    return depth_[u] + depth_[v] - 2 * depth_[p];
  }

 private:
  void check_vertex(int u) const {
    assert(built_);
    assert(0 <= u && u < size());
  }

  int lift(int u, int steps) const {
    for (int k = 0; steps > 0; ++k, steps >>= 1) {
      if (steps & 1) u = up_[k][u];
    }
    return u;
  }

  std::vector<std::vector<int>> graph_;
  std::vector<std::vector<int>> up_;
  std::vector<int> depth_;
  int root_ = 0;
  bool built_;
};

}  // namespace CPCL
