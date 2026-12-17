#include <cstdio>
#include <iostream>
#include <string>

#include <CPCL/Math/PhiMobius.hpp>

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
    CPCL::PhiMobius::get_num_theory(n);
    const auto& phi = CPCL::PhiMobius::phi;
    const auto& mu = CPCL::PhiMobius::mu;
    std::cout << n;
    for (int i = 1; i <= n; ++i) std::cout << ' ' << phi[i];
    for (int i = 1; i <= n; ++i) std::cout << ' ' << mu[i];
    std::cout << '\n';
  }
}
