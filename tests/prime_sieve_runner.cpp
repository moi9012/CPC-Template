#include <cstdio>
#include <iostream>
#include <string>

#include <CPCL/Math/PrimeSieve.hpp>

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
    CPCL::PrimeSieve::get_primes(n);
    const auto& primes = CPCL::PrimeSieve::primes;
    std::cout << primes.size();
    for (int p : primes) std::cout << ' ' << p;
    std::cout << '\n';
  }
}
