#include <cstdio>
#include <iostream>
#include <string>

#include <CPCL/Graph/Tarjan.hpp>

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
    CPCL::TwoSAT solver(n);
    for (int i = 0; i < m; ++i) {
      int a, va, b, vb;
      std::cin >> a >> va >> b >> vb;
      solver.add_clause(a - 1, va != 0, b - 1, vb != 0);
    }
    std::cout << (solver.solve().empty() ? "IMPOSSIBLE" : "POSSIBLE") << '\n';
  }
}
