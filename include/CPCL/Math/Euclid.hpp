#pragma once

#include <cassert>

namespace CPCL {
namespace Euclid {

using ll = long long;

// 1. 欧几里得算法 (GCD)
inline ll gcd(ll a, ll b) { return b == 0 ? a : gcd(b, a % b); }

// 2. 扩展欧几里得算法 (exgcd)
// 求解 ax + by = gcd(a, b)，返回 gcd(a, b)，并更新 x, y
inline ll exgcd(ll a, ll b, ll& x, ll& y) {
  if (b == 0) {
    x = 1;
    y = 0;
    return a;
  }
  ll d = exgcd(b, a % b, y, x);
  y -= (a / b) * x;
  return d;
}

// 3. 类欧几里得算法：求 sum_{i=0}^{n} floor((a*i+b)/c)
// 假设 a, b, c, n >= 0 且 c > 0。
inline ll floor_sum(ll n, ll a, ll b, ll c) {
  if (n < 0) return 0;
  assert(a >= 0 && b >= 0 && c > 0);

  ll ans = 0;
  if (a >= c) {
    ans += (n * (n + 1) / 2) * (a / c);
    a %= c;
  }
  if (b >= c) {
    ans += (n + 1) * (b / c);
    b %= c;
  }

  ll m = (a * n + b) / c;
  if (m == 0) return ans;

  ans += m * n - floor_sum(m - 1, c, c - b - 1, a);
  return ans;
}

}  // namespace Euclid
}  // namespace CPCL
