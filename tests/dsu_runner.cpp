#include <iostream>
#include <CPCL/DS/DSU.hpp>

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, q;
  if (!(std::cin >> n >> q)) return 0;

  CPCL::DSU dsu(n);
  while (q--) {
    char op;
    std::cin >> op;

    if (op == 'U') {
      int u, v;
      std::cin >> u >> v;
      std::cout << (dsu.unite(u, v) ? 1 : 0) << '\n';
    } else if (op == 'C') {
      int u, v;
      std::cin >> u >> v;
      std::cout << (dsu.connected(u, v) ? 1 : 0) << '\n';
    } else if (op == 'S') {
      int u;
      std::cin >> u;
      std::cout << dsu.size(u) << '\n';
    } else if (op == 'N') {
      std::cout << dsu.count() << '\n';
    } else {
      return 1;
    }
  }
}
