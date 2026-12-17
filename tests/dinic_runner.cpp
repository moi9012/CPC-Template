#include <cstdio>
#include <iostream>
#include <string>

#include <CPCL/Graph/Dinic.hpp>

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
    int n, m, s, t;
    std::cin >> n >> m >> s >> t;
    --s;
    --t;
    CPCL::Dinic dinic(n);
    for (int i = 0; i < m; ++i) {
      int type, u, v;
      long long cap;
      std::cin >> type >> u >> v >> cap;
      --u;
      --v;
      if (type == 0) dinic.add_edge(u, v, cap);
      else dinic.add_undirected_edge(u, v, cap);
    }
    std::cout << dinic.max_flow(s, t) << '\n';
  }
}
