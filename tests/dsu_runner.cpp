#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>
#include <CPCL/DS/DSU.hpp>

int main(int argc, char** argv) {
#ifdef CPCL_FILE_IO
  if (argc != 2) return 2;
  const std::string name = argv[1];
  if (std::freopen((name + ".in").c_str(), "r", stdin) == nullptr) return 2;
  if (std::freopen((name + ".out").c_str(), "w", stdout) == nullptr) return 2;
#endif

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, m;
  if (!(std::cin >> n >> m)) return 0;

  CPCL::DSU dsu(n);
  int largest = n ? 1 : 0;
  while (m--) {
    int u, v;
    std::cin >> u >> v;
    --u;
    --v;
    if (dsu.unite(u, v)) largest = std::max(largest, dsu.size(u));
    std::cout << dsu.count() << ' ' << largest << '\n';
  }
}
