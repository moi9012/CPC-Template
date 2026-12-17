#include <cassert>
#include <random>
#include <vector>

#include <CPCL/Math/Matrix.hpp>

using CPCL::Matrix::Matrix;
using CPCL::Matrix::mat_pow;
using CPCL::Matrix::mul;

static Matrix brute_mul(const Matrix& A, const Matrix& B, long long p) {
  Matrix C(A.n, B.m);
  for (int i = 0; i < A.n; ++i)
    for (int j = 0; j < B.m; ++j)
      for (int k = 0; k < A.m; ++k)
        C.mat[i][j] = (C.mat[i][j] + A.mat[i][k] * B.mat[k][j]) % p;
  return C;
}

static bool equal(const Matrix& A, const Matrix& B) {
  return A.n == B.n && A.m == B.m && A.mat == B.mat;
}

int main() {
  Matrix A(2, 3), B(3, 2);
  A.mat = {{1, 2, 0}, {3, 4, 5}};
  B.mat = {{2, 1}, {0, 3}, {4, 2}};
  assert(equal(mul(A, B, 1000000007), brute_mul(A, B, 1000000007)));

  Matrix mod_one_identity = mat_pow(Matrix(2, 2), 0, 1);
  assert((mod_one_identity.mat == std::vector<std::vector<long long>>{{0, 0}, {0, 0}}));

  Matrix F(2, 2);
  F.mat = {{1, 1}, {1, 0}};
  Matrix F0 = mat_pow(F, 0, 1000000007);
  assert((F0.mat == std::vector<std::vector<long long>>{{1, 0}, {0, 1}}));
  assert((mat_pow(F, 5, 1000000007).mat ==
          std::vector<std::vector<long long>>{{8, 5}, {5, 3}}));

  std::mt19937_64 rng(0x4D4154524958ULL);
  const long long mods[] = {2, 7, 97, 1000000007};
  for (int trial = 0; trial < 3000; ++trial) {
    int n = 1 + rng() % 5, m = 1 + rng() % 5, k = 1 + rng() % 5;
    long long p = mods[rng() % 4];
    Matrix X(n, m), Y(m, k);
    for (auto& row : X.mat) for (auto& x : row) x = rng() % p;
    for (auto& row : Y.mat) for (auto& x : row) x = rng() % p;
    assert(equal(mul(X, Y, p), brute_mul(X, Y, p)));

    Matrix S(n, n);
    for (auto& row : S.mat) for (auto& x : row) x = rng() % p;
    long long e = rng() % 12;
    Matrix expected(n, n);
    for (int i = 0; i < n; ++i) expected.mat[i][i] = 1 % p;
    for (int z = 0; z < e; ++z) expected = brute_mul(expected, S, p);
    assert(equal(mat_pow(S, e, p), expected));
  }
}
