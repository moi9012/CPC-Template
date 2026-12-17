#include <cassert>
#include <random>
#include <vector>

#include <CPCL/Tree/LCA.hpp>

int main() {
  CPCL::LCA single(1);
  single.build(0);
  assert(single.query(0, 0) == 0);
  assert(single.kth_ancestor(0, 0) == 0);
  assert(single.depth(0) == 0);
  assert(single.distance(0, 0) == 0);

  CPCL::LCA tree(9);
  const std::vector<std::pair<int, int>> edges = {
      {0, 1}, {0, 2}, {1, 3}, {1, 4},
      {2, 5}, {5, 6}, {5, 7}, {7, 8}};
  for (auto [u, v] : edges) tree.add_edge(u, v);
  tree.build(0);
  assert(tree.query(3, 4) == 1);
  assert(tree.query(3, 6) == 0);
  assert(tree.query(6, 8) == 5);
  assert(tree.query(0, 8) == 0);
  assert(tree.query(2, 8) == 2);
  assert(tree.kth_ancestor(8, 0) == 8);
  assert(tree.kth_ancestor(8, 1) == 7);
  assert(tree.kth_ancestor(8, 2) == 5);
  assert(tree.kth_ancestor(8, 3) == 2);
  assert(tree.depth(8) == 4);
  assert(tree.distance(3, 8) == 6);
  assert(tree.distance(6, 8) == 4);

  // Re-rooting changes the LCA but preserves path distances.
  tree.build(6);
  assert(tree.query(3, 8) == 0);
  assert(tree.distance(3, 8) == 6);
  assert(tree.kth_ancestor(3, 2) == 0);

  // Random trees: compare LCA and distance against parent climbing.
  std::mt19937 rng(0x1CA2026);
  for (int trial = 0; trial < 300; ++trial) {
    const int n = 1 + static_cast<int>(rng() % 200);
    const int root = static_cast<int>(rng() % n);
    std::vector<std::vector<int>> adj(n);
    std::vector<int> parent(n, -1), dep(n, 0);
    for (int v = 1; v < n; ++v) {
      const int p = static_cast<int>(rng() % v);
      adj[p].push_back(v);
      adj[v].push_back(p);
    }

    parent[root] = root;
    std::vector<int> order{root};
    for (int i = 0; i < static_cast<int>(order.size()); ++i) {
      int u = order[i];
      for (int v : adj[u]) if (v != parent[u]) {
        parent[v] = u;
        dep[v] = dep[u] + 1;
        order.push_back(v);
      }
    }

    CPCL::LCA lca(n);
    for (int u = 0; u < n; ++u)
      for (int v : adj[u]) if (u < v) lca.add_edge(u, v);
    lca.build(root);

    for (int q = 0; q < 300; ++q) {
      int u = static_cast<int>(rng() % n);
      int v = static_cast<int>(rng() % n);
      int x = u, y = v;
      while (dep[x] > dep[y]) x = parent[x];
      while (dep[y] > dep[x]) y = parent[y];
      while (x != y) { x = parent[x]; y = parent[y]; }
      assert(lca.query(u, v) == x);
      assert(lca.distance(u, v) == dep[u] + dep[v] - 2 * dep[x]);

      int k = static_cast<int>(rng() % (dep[u] + 1));
      int ancestor = u;
      for (int i = 0; i < k; ++i) ancestor = parent[ancestor];
      assert(lca.kth_ancestor(u, k) == ancestor);
    }
  }

  // A long chain verifies that build() does not depend on recursive DFS.
  const int n = 100000;
  CPCL::LCA chain(n);
  for (int i = 1; i < n; ++i) chain.add_edge(i - 1, i);
  chain.build(0);
  assert(chain.query(n - 1, n / 2) == n / 2);
  assert(chain.kth_ancestor(n - 1, n - 1) == 0);
  assert(chain.distance(0, n - 1) == n - 1);
}
