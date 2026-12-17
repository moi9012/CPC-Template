#include <algorithm>
#include <cassert>
#include <queue>
#include <random>
#include <vector>

#include <CPCL/Tree/TreeDiameter.hpp>

static int brute_diameter(const std::vector<std::vector<int>>& graph) {
  int answer = 0;
  for (int source = 0; source < static_cast<int>(graph.size()); ++source) {
    std::vector<int> dist(graph.size(), -1);
    std::queue<int> que;
    que.push(source);
    dist[source] = 0;
    while (!que.empty()) {
      int u = que.front();
      que.pop();
      answer = std::max(answer, dist[u]);
      for (int v : graph[u]) if (dist[v] == -1) {
        dist[v] = dist[u] + 1;
        que.push(v);
      }
    }
  }
  return answer;
}

static void check_tree(const std::vector<std::pair<int, int>>& edges, int n) {
  CPCL::TreeDiameter diameter(n);
  std::vector<std::vector<int>> graph(n);
  for (auto [u, v] : edges) {
    diameter.add_edge(u, v);
    graph[u].push_back(v);
    graph[v].push_back(u);
  }
  diameter.build();
  assert(diameter.length() == brute_diameter(graph));

  const auto [a, b] = diameter.endpoints();
  const auto& path = diameter.path();
  assert(path.size() == static_cast<std::size_t>(diameter.length() + 1));
  assert(path.front() == a && path.back() == b);
  for (std::size_t i = 1; i < path.size(); ++i) {
    bool adjacent = false;
    for (int v : graph[path[i - 1]]) adjacent |= (v == path[i]);
    assert(adjacent);
  }
}

int main() {
  check_tree({}, 1);
  check_tree({{0, 1}}, 2);
  check_tree({{0, 1}, {1, 2}, {2, 3}, {3, 4}}, 5);
  check_tree({{0, 1}, {0, 2}, {0, 3}, {0, 4}, {0, 5}}, 6);
  check_tree({{0, 1}, {0, 2}, {1, 3}, {1, 4},
              {2, 5}, {2, 6}, {3, 7}, {3, 8}}, 9);

  std::mt19937 rng(0x7D1A2026);
  for (int trial = 0; trial < 500; ++trial) {
    const int n = 1 + static_cast<int>(rng() % 100);
    std::vector<std::pair<int, int>> edges;
    for (int v = 1; v < n; ++v) {
      const int p = static_cast<int>(rng() % v);
      edges.push_back({p, v});
    }
    check_tree(edges, n);
  }

  // A long chain verifies that the implementation is iterative.
  const int n = 100000;
  CPCL::TreeDiameter chain(n);
  for (int v = 1; v < n; ++v) chain.add_edge(v - 1, v);
  chain.build();
  assert(chain.length() == n - 1);
  assert(chain.path().size() == static_cast<std::size_t>(n));
}
