#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

#include <CPCL/DS/BIT.hpp>

int main(int argc, char** argv) {
#ifdef CPCL_FILE_IO
  if (argc != 2) return 2;
  const std::string name = argv[1];
  if (std::freopen((name + ".in").c_str(), "r", stdin) == nullptr) return 2;
  if (std::freopen((name + ".out").c_str(), "w", stdout) == nullptr) return 2;
#endif
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, q;
  if (!(std::cin >> n >> q)) return 0;
  std::vector<long long> a(n);
  for (auto& x : a) std::cin >> x;
  CPCL::BIT<long long> bit(a);

  while (q--) {
    int type, x;\n    long long y;
    std::cin >> type >> x >> y;
    if (type == 1) {
      bit.add(x, static_cast<long long>(y) - a[x - 1]);
      a[x - 1] = y;
    } else {
      std::cout << bit.query(x, y) << '\\n';
    }
  }
}
