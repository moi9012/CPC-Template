#include <cstdio>
#include <iostream>
#include <string>

#include <CPCL/Math/Matrix.hpp>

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
    int type, n, m, k;
    long long p, exponent;
    std::cin >> type;
    if (type == 1) {
      std::cin >> n >> m >> k >> p;
      CPCL::Matrix::Matrix A(n, m), B(m, k);
      for (auto& row : A.mat) for (auto& x : row) std::cin >> x;
      for (auto& row : B.mat) for (auto& x : row) std::cin >> x;
      const auto C = CPCL::Matrix::mul(A, B, p);
      for (const auto& row : C.mat) {
        for (int j = 0; j < C.m; ++j)
          std::cout << (j ? " " : "") << row[j];
        std::cout << '\n';
      }
    } else {
      std::cin >> n >> exponent >> p;
      CPCL::Matrix::Matrix A(n, n);
      for (auto& row : A.mat) for (auto& x : row) std::cin >> x;
      const auto R = CPCL::Matrix::mat_pow(A, exponent, p);
      for (const auto& row : R.mat) {
        for (int j = 0; j < R.m; ++j)
          std::cout << (j ? " " : "") << row[j];
        std::cout << '\n';
      }
    }
  }
}
