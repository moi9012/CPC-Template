#include <algorithm>
#include <cassert>
#include <cstdint>
#include <queue>
#include <random>
#include <utility>
#include <vector>

#include <CPCL/Tree/HeavyLightDecomposition.hpp>

static void check_tree(int n, const std::vector<std::pair<int, int>>& edges,
                       int root) {
  std::vector<std::vector<int>> graph(n);
  CPCL::HeavyLightDecomposition hld(n);
  for (auto [u, v] : edges) {
    graph[u].push_back(v);
    graph[v].push_back(u);
    hld.add_edge(u, v);
  }

  std::vector<long long> values(n);
  for (int u = 0; u < n; ++u) values[u] = u * 7LL - 13;
  hld.build(values, root);

  std::vector<int> parent(n, -1), depth(n), order{root};
  parent[root] = root;
  for (int i = 0; i < static_cast<int>(order.size()); ++i) {
    int u = order[i];
    for (int v : graph[u]) {
      if (v == parent[u]) continue;
      parent[v] = u;
      depth[v] = depth[u] + 1;
      order.push_back(v);
    }
  }

  std::vector<int> subtree_size(n, 1), heavy(n, -1);
  for (int i = n - 1; i >= 0; --i) {
    int u = order[i], best = 0;
    for (int v : graph[u]) {
      if (parent[v] != u) continue;
      subtree_size[u] += subtree_size[v];
      if (subtree_size[v] > best) {
        best = subtree_size[v];
        heavy[u] = v;
      }
    }
  }

  std::vector<int> seen(n, 0);
  for (int u = 0; u < n; ++u) {
    assert(hld.fa(u) == parent[u]);
    assert(hld.dep(u) == depth[u]);
    assert(hld.sz(u) == subtree_size[u]);
    assert(hld.son(u) == heavy[u]);
    assert(0 <= hld.dfn(u) && hld.dfn(u) < n);
    assert(hld.rnk(hld.dfn(u)) == u);
    assert(++seen[hld.rnk(hld.dfn(u))] == 1);
    if (heavy[u] != -1) assert(hld.top(heavy[u]) == hld.top(u));
    if (u == root) assert(hld.top(u) == root);
    else if (heavy[parent[u]] != u) assert(hld.top(u) == u);

    int inside = 0;
    for (int v = 0; v < n; ++v) {
      int x = v;
      while (x != root && x != u) x = parent[x];
      if (x == u) {
        ++inside;
        assert(hld.dfn(u) <= hld.dfn(v));
        assert(hld.dfn(v) < hld.dfn(u) + hld.sz(u));
      }
    }
    assert(inside == hld.sz(u));
  }

  std::mt19937_64 rng(0x5EED1234ULL + n * 97 + root);
  for (int step = 0; step < 500; ++step) {
    int type = static_cast<int>(rng() % 4) + 1;
    int u = static_cast<int>(rng() % n);
    int v = static_cast<int>(rng() % n);
    long long delta = static_cast<long long>(rng() % 101) - 50;

    if (type <= 2) {
      std::vector<int> prev(n, -1);
      std::queue<int> q;
      q.push(u);
      prev[u] = u;
      while (!q.empty() && prev[v] == -1) {
        int x = q.front();
        q.pop();
        for (int y : graph[x]) {
          if (prev[y] == -1) {
            prev[y] = x;
            q.push(y);
          }
        }
      }
      std::vector<int> path;
      for (int x = v;; x = prev[x]) {
        path.push_back(x);
        if (x == u) break;
      }
      if (type == 1) {
        hld.path_update(u, v, delta);
        for (int x : path) values[x] += delta;
      } else {
        long long expected = 0;
        for (int x : path) expected += values[x];
        assert(hld.path_query(u, v) == expected);
      }
    } else {
      std::vector<int> nodes;
      for (int x = 0; x < n; ++x) {
        int y = x;
        while (y != root && y != u) y = parent[y];
        if (y == u) nodes.push_back(x);
      }
      if (type == 3) {
        hld.subtree_update(u, delta);
        for (int x : nodes) values[x] += delta;
      } else {
        long long expected = 0;
        for (int x : nodes) expected += values[x];
        assert(hld.subtree_query(u) == expected);
      }
    }
  }

  for (int u = 0; u < n; ++u) {
    long long expected = 0;
    for (int v = 0; v < n; ++v) {
      int x = v;
      while (x != root && x != u) x = parent[x];
      if (x == u) expected += values[v];
    }
    assert(hld.subtree_query(u) == expected);
  }
}

int main() {
  check_tree(1, {}, 0);
  check_tree(2, {{0, 1}}, 1);
  check_tree(9, {{0, 1}, {0, 2}, {1, 3}, {1, 4},
                 {2, 5}, {5, 6}, {5, 7}, {7, 8}}, 5);

  std::mt19937 rng(0xA11CE2026);
  for (int test = 0; test < 150; ++test) {
    int n = 1 + static_cast<int>(rng() % 45);
    std::vector<std::pair<int, int>> edges;
    for (int v = 1; v < n; ++v) {
      edges.push_back({static_cast<int>(rng() % v), v});
    }
    check_tree(n, edges, static_cast<int>(rng() % n));
  }

  const int n = 100000;
  CPCL::HeavyLightDecomposition chain(n);
  for (int v = 1; v < n; ++v) chain.add_edge(v - 1, v);
  chain.build(std::vector<long long>(n, 1));
  assert(chain.dep(n - 1) == n - 1);
  assert(chain.sz(0) == n);
  assert(chain.path_query(0, n - 1) == n);
  chain.path_update(0, n - 1, 2);
  assert(chain.subtree_query(0) == 3LL * n);
}
