#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

#include <CPCL/Tree/HeavyLightDecomposition.hpp>

int main(int argc, char** argv) {
#ifdef CPCL_FILE_IO
  if (argc != 2) return 2;
  std::string name = argv[1];
  if (std::freopen((name + ".in").c_str(), "r", stdin) == nullptr) return 2;
  if (std::freopen((name + ".out").c_str(), "w", stdout) == nullptr) return 2;
#endif
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int T;
  if (!(std::cin >> T)) return 0;
  while (T--) {
    int n, q, root;
    std::cin >> n >> q >> root;
    std::vector<long long> values(n);
    for (long long& x : values) std::cin >> x;

    CPCL::HeavyLightDecomposition hld(n);
    for (int i = 1; i < n; ++i) {
      int u, v;
      std::cin >> u >> v;
      hld.add_edge(u - 1, v - 1);
    }
    hld.build(values, root - 1);

    while (q--) {
      int op, u, v;
      long long k;
      std::cin >> op;
      if (op == 1) {
        std::cin >> u >> v >> k;
        hld.path_update(u - 1, v - 1, k);
      } else if (op == 2) {
        std::cin >> u >> v;
        std::cout << hld.path_query(u - 1, v - 1) << '\n';
      } else if (op == 3) {
        std::cin >> u >> k;
        hld.subtree_update(u - 1, k);
      } else {
        std::cin >> u;
        std::cout << hld.subtree_query(u - 1) << '\n';
      }
    }
  }
}
