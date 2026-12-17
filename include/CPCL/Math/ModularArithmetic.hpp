#pragma once

#include <cassert>
#include <vector>

namespace CPCL {
namespace ModularArithmetic {

using ll = long long;

inline ll qpow(ll a, ll b, ll p) {
  assert(p > 0);
  ll res = 1 % p;
  a %= p;
  while (b > 0) {
    if (b & 1) res = res * a % p;
    a = a * a % p;
    b >>= 1;
  }
  return res;
}

// 费马小定理求单个逆元 (p为质数，且 a 与 p 互质)
inline ll inv(ll a, ll p) { return qpow(a, p - 2, p); }

// 线性递推求 1~n 的逆元 (p为质数，且 1 <= n < p)
inline std::vector<ll> get_inv(int n, ll p) {
  assert(n >= 1 && p > n);
  std::vector<ll> f(n + 1);
  f[1] = 1;
  for (int i = 2; i <= n; ++i) {
    f[i] = (p - (p / i) * f[p % i] % p) % p;
  }
  return f;
}

}  // namespace ModularArithmetic
}  // namespace CPCL
