#include <cstdio>
#include <iostream>
#include <string>

#include <CPCL/Math/ModularArithmetic.hpp>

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
    int type;
    long long a, b, p;
    std::cin >> type;
    if (type == 1) {
      std::cin >> a >> b >> p;
      std::cout << CPCL::ModularArithmetic::qpow(a, b, p) << '\n';
    } else if (type == 2) {
      std::cin >> a >> p;
      std::cout << CPCL::ModularArithmetic::inv(a, p) << '\n';
    } else {
      int n;
      std::cin >> n >> p;
      const auto values = CPCL::ModularArithmetic::get_inv(n, p);
      for (int i = 1; i <= n; ++i)
        std::cout << (i == 1 ? "" : " ") << values[i];
      std::cout << '\n';
    }
  }
}
