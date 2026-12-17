#pragma once

#include <cassert>
#include <vector>

namespace CPCL {
namespace Matrix {

using ll = long long;

struct Matrix {
  int n, m;
  std::vector<std::vector<ll>> mat;
  Matrix(int _n, int _m) : n(_n), m(_m) {
    mat.assign(n, std::vector<ll>(m, 0));
  }
};

/*
 * ================== 矩阵乘法 ==================
 * C[i][j] = sum(A[i][k] * B[k][j])
 *
 * 采用 i-k-j 的循环顺序，使内层遍历连续内存；
 * 当 A[i][k] 为 0 时跳过对应计算。
 *
 * 时间复杂度：O(A.n * A.m * B.m)
 */
inline Matrix mul(const Matrix &A, const Matrix &B, ll p) {
  assert(A.m == B.n && p > 0);
  Matrix C(A.n, B.m);
  for (int i = 0; i < A.n; ++i)
    for (int k = 0; k < A.m; ++k)
      if (A.mat[i][k])
        for (int j = 0; j < B.m; ++j)
          C.mat[i][j] = (C.mat[i][j] + A.mat[i][k] * B.mat[k][j]) % p;
  return C;
}

/*
 * ================== 矩阵快速幂 ==================
 * 利用二进制快速幂计算方阵 A 的 n 次幂。
 *
 * 时间复杂度：O(k^3 log n)，其中 k 为矩阵阶数。
 */
inline Matrix mat_pow(Matrix A, ll n, ll p) {
  assert(A.n == A.m && n >= 0 && p > 0);
  Matrix res(A.n, A.n);
  for (int i = 0; i < A.n; ++i) res.mat[i][i] = 1;

  while (n > 0) {
    if (n & 1) res = mul(res, A, p);
    A = mul(A, A, p);
    n >>= 1;
  }
  return res;
}

}  // namespace Matrix
}  // namespace CPCL
