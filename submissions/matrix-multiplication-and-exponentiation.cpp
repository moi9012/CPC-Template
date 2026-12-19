#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Matrix {
  int n, m;
  vector<vector<ll>> mat;
  Matrix(int _n, int _m) : n(_n), m(_m) { mat.assign(n, vector<ll>(m, 0)); }
};

Matrix mul(const Matrix &A, const Matrix &B, ll p) {
  Matrix C(A.n, B.m);
  for (int i = 0; i < A.n; ++i)
    for (int k = 0; k < A.m; ++k)
      if (A.mat[i][k])
        for (int j = 0; j < B.m; ++j)
          C.mat[i][j] = (C.mat[i][j] + A.mat[i][k] * B.mat[k][j]) % p;
  return C;
}

Matrix mat_pow(Matrix A, ll n, ll p) {
  Matrix res(A.n, A.n);
  for (int i = 0; i < A.n; ++i) res.mat[i][i] = 1 % p;
  while (n > 0) {
    if (n & 1) res = mul(res, A, p);
    A = mul(A, A, p);
    n >>= 1;
  }
  return res;
}

int main(int argc, char** argv) {
#ifdef CPCL_FILE_IO
  if (argc != 2) return 2;
  string name = argv[1];
  if (freopen((name + ".in").c_str(), "r", stdin) == nullptr) return 2;
  if (freopen((name + ".out").c_str(), "w", stdout) == nullptr) return 2;
#endif
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int tests;
  if (!(cin >> tests)) return 0;
  while (tests--) {
    int type, n, m, k;
    ll p, exponent;
    cin >> type;
    if (type == 1) {
      cin >> n >> m >> k >> p;
      Matrix A(n, m), B(m, k);
      for (auto& row : A.mat) for (auto& x : row) cin >> x;
      for (auto& row : B.mat) for (auto& x : row) cin >> x;
      Matrix C = mul(A, B, p);
      for (auto& row : C.mat) {
        for (int j = 0; j < C.m; ++j) cout << (j ? " " : "") << row[j];
        cout << '\n';
      }
    } else {
      cin >> n >> exponent >> p;
      Matrix A(n, n);
      for (auto& row : A.mat) for (auto& x : row) cin >> x;
      Matrix R = mat_pow(A, exponent, p);
      for (auto& row : R.mat) {
        for (int j = 0; j < R.m; ++j) cout << (j ? " " : "") << row[j];
        cout << '\n';
      }
    }
  }
}
