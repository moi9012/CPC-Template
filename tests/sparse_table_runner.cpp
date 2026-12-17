#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

#include <CPCL/DS/SparseTable.hpp>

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
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;

    CPCL::SparseTable st(a);
    while (q--) {
      int l, r;
      std::cin >> l >> r;  // 1-based, inclusive
      --l;
      std::cout << st.range_min(l, r) << ' '
                << st.range_max(l, r) << '\n';
    }
  }
}
