#include <cstdio>
#include <iostream>
#include <string>

#include <CPCL/Tree/LCA.hpp>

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
    int n, q;
    std::cin >> n >> q;
    CPCL::LCA lca(n);
    for (int v = 1; v < n; ++v) {
      int p;
      std::cin >> p;
      lca.add_edge(p - 1, v);
    }
    lca.build(0);

    while (q--) {
      int u, v;
      std::cin >> u >> v;
      std::cout << lca.query(u - 1, v - 1) + 1 << '\n';
    }
  }
}
