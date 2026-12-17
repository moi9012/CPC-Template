#include <cstdio>
#include <iostream>
#include <string>

#include <CPCL/Graph/MCMF.hpp>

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
    int n, m, s, t, mode;
    std::cin >> n >> m >> s >> t >> mode;
    --s;
    --t;
    CPCL::MCMF graph(n);
    for (int i = 0; i < m; ++i) {
      int u, v;
      long long cap, cost;
      std::cin >> u >> v >> cap >> cost;
      graph.add_edge(u - 1, v - 1, cap, cost);
    }
    const auto result = graph.run(s, t, mode != 0);
    if (mode == 0) std::cout << result.first << ' ' << result.second << '\n';
    else std::cout << result.second << '\n';
  }
}
