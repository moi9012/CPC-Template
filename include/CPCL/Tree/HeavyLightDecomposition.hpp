#pragma once

#include <cassert>
#include <utility>
#include <vector>

namespace CPCL {

// Heavy-light decomposition with range-add / range-sum operations.
// Vertices are 0-indexed; dfn values are 0-indexed and ranges are [l, r).
// Build: O(n); each path / subtree operation: O(log^2 n) / O(log n).
class HeavyLightDecomposition {
 public:
  explicit HeavyLightDecomposition(int n)
      : graph_(n), fa_(n, -1), dep_(n, 0), sz_(n, 0), son_(n, -1),
        top_(n, -1), dfn_(n, -1), rnk_(n, -1), tim_(0), built_(false),
        seg_(4 * n, 0), tag_(4 * n, 0) {
    assert(n > 0);
  }

  int size() const { return static_cast<int>(graph_.size()); }

  void add_edge(int u, int v) {
    assert(!built_);
    check_index(u);
    check_index(v);
    assert(u != v);
    graph_[u].push_back(v);
    graph_[v].push_back(u);
  }

  // Initialize the decomposition and the segment tree.
  // values[u] is the initial value of vertex u.
  void build(const std::vector<long long>& values, int root = 0) {
    check_index(root);
    assert(static_cast<int>(values.size()) == size());

    dfs1(root);
    dfs2(root, root);

    std::vector<long long> base(size());
    for (int u = 0; u < size(); ++u) base[dfn_[u]] = values[u];
    build(1, 1, size(), base);
    built_ = true;
  }

  int fa(int u) const { check_vertex(u); return fa_[u]; }
  int dep(int u) const { check_vertex(u); return dep_[u]; }
  int sz(int u) const { check_vertex(u); return sz_[u]; }
  int son(int u) const { check_vertex(u); return son_[u]; }
  int top(int u) const { check_vertex(u); return top_[u]; }
  int dfn(int u) const { check_vertex(u); return dfn_[u]; }
  int rnk(int p) const {
    check_built();
    assert(0 <= p && p < size());
    return rnk_[p];
  }

  // Add val to every vertex on the path from u to v.
  void path_update(int u, int v, long long val) {
    check_vertex(u);
    check_vertex(v);
    while (top_[u] != top_[v]) {
      if (dep_[top_[u]] < dep_[top_[v]]) std::swap(u, v);
      update(1, 1, size(), dfn_[top_[u]] + 1, dfn_[u] + 1, val);
      u = fa_[top_[u]];
    }
    if (dep_[u] > dep_[v]) std::swap(u, v);
    update(1, 1, size(), dfn_[u] + 1, dfn_[v] + 1, val);
  }

  // Return the sum of vertex values on the path from u to v.
  long long path_query(int u, int v) {
    check_vertex(u);
    check_vertex(v);
    long long res = 0;
    while (top_[u] != top_[v]) {
      if (dep_[top_[u]] < dep_[top_[v]]) std::swap(u, v);
      res += query(1, 1, size(), dfn_[top_[u]] + 1, dfn_[u] + 1);
      u = fa_[top_[u]];
    }
    if (dep_[u] > dep_[v]) std::swap(u, v);
    res += query(1, 1, size(), dfn_[u] + 1, dfn_[v] + 1);
    return res;
  }

  // Add val to every vertex in the subtree rooted at u.
  void subtree_update(int u, long long val) {
    check_vertex(u);
    update(1, 1, size(), dfn_[u] + 1, dfn_[u] + sz_[u], val);
  }

  // Return the sum of vertex values in the subtree rooted at u.
  long long subtree_query(int u) {
    check_vertex(u);
    return query(1, 1, size(), dfn_[u] + 1, dfn_[u] + sz_[u]);
  }

 private:
  void check_index(int u) const {
    assert(0 <= u && u < size());
  }

  void check_built() const { assert(built_); }

  void check_vertex(int u) const {
    check_built();
    check_index(u);
  }

  // Segment tree: copied from 02-Tree/tree_chain.cpp.
  void push_up(int p) { seg_[p] = seg_[p << 1] + seg_[p << 1 | 1]; }

  void build(int p, int l, int r, const std::vector<long long>& base) {
    if (l == r) {
      seg_[p] = base[l - 1];
      return;
    }
    int mid = (l + r) >> 1;
    build(p << 1, l, mid, base);
    build(p << 1 | 1, mid + 1, r, base);
    push_up(p);
  }

  void add_tag(int p, int l, int r, long long v) {
    seg_[p] += v * (r - l + 1);
    tag_[p] += v;
  }

  void push_down(int p, int l, int r) {
    if (!tag_[p]) return;
    int mid = (l + r) >> 1;
    add_tag(p << 1, l, mid, tag_[p]);
    add_tag(p << 1 | 1, mid + 1, r, tag_[p]);
    tag_[p] = 0;
  }

  void update(int p, int l, int r, int ql, int qr, long long v) {
    if (ql <= l && r <= qr) {
      add_tag(p, l, r, v);
      return;
    }
    push_down(p, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) update(p << 1, l, mid, ql, qr, v);
    if (qr > mid) update(p << 1 | 1, mid + 1, r, ql, qr, v);
    push_up(p);
  }

  long long query(int p, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return seg_[p];
    push_down(p, l, r);
    int mid = (l + r) >> 1;
    long long res = 0;
    if (ql <= mid) res += query(p << 1, l, mid, ql, qr);
    if (qr > mid) res += query(p << 1 | 1, mid + 1, r, ql, qr);
    return res;
  }

  // First tree traversal: fa, dep, sz and son.
  // The iterative order avoids stack overflow on a chain-shaped tree.
  void dfs1(int root) {
    fa_.assign(size(), -1);
    dep_.assign(size(), 0);
    sz_.assign(size(), 1);
    son_.assign(size(), -1);
    order_.clear();
    order_.reserve(size());

    fa_[root] = root;
    order_.push_back(root);
    for (int i = 0; i < static_cast<int>(order_.size()); ++i) {
      int u = order_[i];
      for (int v : graph_[u]) {
        if (v == fa_[u]) continue;
        assert(fa_[v] == -1);
        fa_[v] = u;
        dep_[v] = dep_[u] + 1;
        order_.push_back(v);
      }
    }
    assert(static_cast<int>(order_.size()) == size());

    for (int i = static_cast<int>(order_.size()) - 1; i >= 0; --i) {
      int u = order_[i];
      int best = 0;
      for (int v : graph_[u]) {
        if (fa_[v] != u) continue;
        sz_[u] += sz_[v];
        if (sz_[v] > best) {
          best = sz_[v];
          son_[u] = v;
        }
      }
    }
  }

  // Second traversal: heavy child first, so every subtree is contiguous.
  // This is the iterative equivalent of the original recursive dfs2().
  void dfs2(int root, int chain_top) {
    top_.assign(size(), -1);
    dfn_.assign(size(), -1);
    rnk_.assign(size(), -1);
    tim_ = 0;

    std::vector<std::pair<int, int>> st{{root, chain_top}};
    while (!st.empty()) {
      auto [u, tp] = st.back();
      st.pop_back();

      top_[u] = tp;
      dfn_[u] = tim_;
      rnk_[tim_++] = u;

      // Push light children in reverse adjacency order. The heavy child is
      // pushed last, therefore processed first, matching recursive dfs2().
      for (int i = static_cast<int>(graph_[u].size()) - 1; i >= 0; --i) {
        int v = graph_[u][i];
        if (fa_[v] == u && v != son_[u]) st.push_back({v, v});
      }
      if (son_[u] != -1) st.push_back({son_[u], tp});
    }
    assert(tim_ == size());
  }

  std::vector<std::vector<int>> graph_;
  std::vector<int> fa_, dep_, sz_, son_;
  std::vector<int> top_, dfn_, rnk_, order_;
  int tim_;
  bool built_;
  std::vector<long long> seg_, tag_;
};

}  // namespace CPCL
