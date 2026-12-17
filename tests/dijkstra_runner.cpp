#include <cstdio>
#include <iostream>
#include <string>

#include <CPCL/Graph/Dijkstra.hpp>

int main(int argc, char** argv) {
#ifdef CPCL_FILE_IO
  if (argc != 2) return 2;
  const std::string name = argv[1];
  if (std::freopen((name + ".in").c_str(), "r", stdin) == nullptr) return 2;
  if (std::freopen((name + ".out").c_str(), "w", stdout) == nullptr) return 2;
#endif
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int tests;
  if (!(std::cin >> tests)) return 0;
  while (tests--) {
    int n, m;
    std::cin >> n >> m;
    CPCL::Dijkstra graph(n);
    for (int i = 0; i < m; ++i) {
      int u, v;
      long long w;
      std::cin >> u >> v >> w;
      graph.add_edge(u - 1, v - 1, w);
    }
    const auto& dist = graph.run(0);
    for (int i = 0; i < n; ++i) {
      if (i) std::cout << ' ';
      if (dist[i] == CPCL::Dijkstra::INF) std::cout << -1;
      else std::cout << dist[i];
    }
    std::cout << '\n';
  }
}
