#include <cstdio>
#include <iostream>
#include <string>

#include <CPCL/Math/Euclid.hpp>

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
    std::cin >> type;
    if (type == 1) {
      long long a, b;
      std::cin >> a >> b;
      std::cout << CPCL::Euclid::gcd(a, b) << '\n';
    } else if (type == 2) {
      long long a, b, x, y;
      std::cin >> a >> b;
      std::cout << CPCL::Euclid::exgcd(a, b, x, y) << '\n';
    } else {
      long long n, a, b, c;
      std::cin >> n >> a >> b >> c;
      std::cout << CPCL::Euclid::floor_sum(n, a, b, c) << '\n';
    }
  }
}
