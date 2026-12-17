#include <cassert>
#include <random>
#include <tuple>
#include <vector>

#include <CPCL/Graph/Dinic.hpp>

static long long brute_min_cut(
    int n, int s, int t,
    const std::vector<std::tuple<int, int, long long, bool>>& edges) {
  long long best = (1LL << 60);
  for (int mask = 0; mask < (1 << n); ++mask) {
    if (!(mask >> s & 1) || (mask >> t & 1)) continue;
    long long cut = 0;
    for (const auto& [u, v, cap, undirected] : edges) {
      if ((mask >> u & 1) && !(mask >> v & 1)) cut += cap;
      if (undirected && (mask >> v & 1) && !(mask >> u & 1)) cut += cap;
    }
    if (cut < best) best = cut;
  }
  return best;
}

int main() {
  // Original CLRS directed network: maximum flow = 23.
  CPCL::Dinic dinic(6);
  dinic.add_edge(0, 1, 16);
  dinic.add_edge(0, 2, 13);
  dinic.add_edge(1, 2, 10);
  dinic.add_edge(1, 3, 12);
  dinic.add_edge(2, 1, 4);
  dinic.add_edge(2, 4, 14);
  dinic.add_edge(3, 2, 9);
  dinic.add_edge(3, 5, 20);
  dinic.add_edge(4, 3, 7);
  dinic.add_edge(4, 5, 4);
  assert(dinic.max_flow(0, 5) == 23);
  dinic.get_min_cut_partition(0);
  assert(dinic.visited[0]);
  assert(!dinic.visited[5]);

  // Original minimum-cut partition example.
  CPCL::Dinic cut_graph(4);
  cut_graph.add_edge(0, 1, 3);
  cut_graph.add_edge(0, 2, 2);
  cut_graph.add_edge(1, 3, 2);
  cut_graph.add_edge(2, 3, 5);
  assert(cut_graph.max_flow(0, 3) == 4);
  cut_graph.get_min_cut_partition(0);
  assert(cut_graph.visited[0] && !cut_graph.visited[3]);

  // Original undirected triangle example: maximum flow = 7.
  CPCL::Dinic undirected(3);
  int undirected_edge = static_cast<int>(undirected.G[0].size());
  undirected.add_undirected_edge(0, 1, 5);
  undirected.add_undirected_edge(1, 2, 3);
  undirected.add_undirected_edge(0, 2, 4);
  assert(undirected.max_flow(0, 2) == 7);
  assert(undirected.get_edge_flow(0, undirected_edge) == 3);

  // Edge-flow query also works before the edge is fully saturated.
  CPCL::Dinic edge_flow(3);
  int edge_idx = static_cast<int>(edge_flow.G[0].size());
  edge_flow.add_edge(0, 1, 10);
  edge_flow.add_edge(1, 2, 3);
  assert(edge_flow.max_flow(0, 2) == 3);
  assert(edge_flow.get_edge_flow(0, edge_idx) == 3);

  // Randomized differential tests against exhaustive minimum cut.
  std::mt19937 rng(0xD1A1C);
  for (int trial = 0; trial < 500; ++trial) {
    int n = 2 + static_cast<int>(rng() % 7);
    int s = 0, t = n - 1;
    CPCL::Dinic flow(n);
    std::vector<std::tuple<int, int, long long, bool>> edges;
    int m = static_cast<int>(rng() % 25);
    for (int i = 0; i < m; ++i) {
      int u = static_cast<int>(rng() % n);
      int v = static_cast<int>(rng() % n);
      if (u == v) continue;
      long long cap = rng() % 20;
      bool und = (rng() % 4 == 0);
      if (und) flow.add_undirected_edge(u, v, cap);
      else flow.add_edge(u, v, cap);
      edges.push_back({u, v, cap, und});
    }
    assert(flow.max_flow(s, t) == brute_min_cut(n, s, t, edges));
  }
}
