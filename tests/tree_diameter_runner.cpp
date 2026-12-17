#include <cstdio>
#include <iostream>
#include <string>

#include <CPCL/Tree/TreeDiameter.hpp>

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
    int n;
    std::cin >> n;
    CPCL::TreeDiameter diameter(n);
    for (int i = 1; i < n; ++i) {
      int u, v;
      std::cin >> u >> v;
      diameter.add_edge(u - 1, v - 1);
    }
    diameter.build();
    std::cout << diameter.length() << '\n';
  }
}
