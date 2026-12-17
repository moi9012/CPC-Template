#include <cassert>
#include <climits>
#include <random>
#include <vector>

#include <CPCL/Graph/Dijkstra.hpp>

int main() {
  CPCL::Dijkstra empty(0);
  assert(empty.size() == 0);

  CPCL::Dijkstra one(1);
  assert(one.size() == 1);
  const auto& one_dist = one.run(0);
  assert(one_dist.size() == 1 && one_dist[0] == 0);

  CPCL::Dijkstra graph(6);
  graph.add_edge(0, 1, 7);
  graph.add_edge(0, 2, 9);
  graph.add_edge(0, 5, 14);
  graph.add_edge(1, 2, 10);
  graph.add_edge(1, 3, 15);
  graph.add_edge(2, 3, 11);
  graph.add_edge(2, 5, 2);
  graph.add_edge(3, 4, 6);
  graph.add_edge(5, 4, 9);
  const auto& d = graph.run(0);
  assert((d == std::vector<long long>{0, 7, 9, 20, 20, 11}));
  const auto& from_four = graph.run(4);
  assert(from_four[4] == 0);
  assert(from_four[0] == CPCL::Dijkstra::INF);
  assert(graph.distances()[4] == 0);

  CPCL::Dijkstra zero(4);
  zero.add_edge(0, 1, 0);
  zero.add_edge(1, 2, 0);
  zero.add_edge(0, 2, 5);
  zero.add_edge(2, 3, 1);
  assert((zero.run(0) == std::vector<long long>{0, 0, 0, 1}));

  CPCL::Dijkstra large(3);
  large.add_edge(0, 1, LLONG_MAX / 8);
  large.add_edge(1, 2, LLONG_MAX / 8);
  const auto& large_dist = large.run(0);
  assert(large_dist[1] == LLONG_MAX / 8);
  assert(large_dist[2] == LLONG_MAX / 4 - 1);

  // Randomized differential tests against Bellman-Ford.
  std::mt19937_64 rng(0xD1A57AULL);
  for (int trial = 0; trial < 300; ++trial) {
    const int n = 1 + static_cast<int>(rng() % 35);
    CPCL::Dijkstra st(n);
    struct Edge { int u, v; long long w; };
    std::vector<Edge> edges;
    const int m = static_cast<int>(rng() % (n * n + 1));
    for (int i = 0; i < m; ++i) {
      int u = static_cast<int>(rng() % n);
      int v = static_cast<int>(rng() % n);
      long long w = static_cast<long long>(rng() % 1000000);
      st.add_edge(u, v, w);
      edges.push_back({u, v, w});
    }
    const int src = static_cast<int>(rng() % n);
    std::vector<long long> bf(n, CPCL::Dijkstra::INF);
    bf[src] = 0;
    for (int it = 0; it < n - 1; ++it) {
      bool changed = false;
      for (const auto& e : edges) {
        if (bf[e.u] != CPCL::Dijkstra::INF &&
            bf[e.u] + e.w < bf[e.v]) {
          bf[e.v] = bf[e.u] + e.w;
          changed = true;
        }
      }
      if (!changed) break;
    }
    assert(st.run(src) == bf);
  }
}
