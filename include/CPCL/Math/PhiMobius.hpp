#pragma once

#include <cassert>
#include <vector>

namespace CPCL {
namespace PhiMobius {

using ll = long long;

inline std::vector<int> primes;    // 素数表
inline std::vector<bool> is_comp;  // 合数标记数组
inline std::vector<int> phi, mu;   // 欧拉函数值与莫比乌斯函数值

/*
 * ================== 线性筛求积性函数 ==================
 * phi[i * p] 与 mu[i * p] 根据 i 是否能被 p 整除递推。
 * 每个合数仅被其最小质因子筛掉一次，时间复杂度 O(n)。
 */
inline void get_num_theory(int n) {
  assert(n >= 0);
  primes.clear();
  phi.assign(n + 1, 0);
  mu.assign(n + 1, 0);
  is_comp.assign(n + 1, false);

  if (n >= 1) {
    phi[1] = 1;
    mu[1] = 1;
  }

  for (int i = 2; i <= n; ++i) {
    if (!is_comp[i]) {
      primes.push_back(i);
      phi[i] = i - 1;
      mu[i] = -1;
    }

    for (int p : primes) {
      if ((ll)i * p > n) break;
      is_comp[i * p] = true;

      if (i % p == 0) {
        phi[i * p] = phi[i] * p;
        mu[i * p] = 0;
        break;
      } else {
        phi[i * p] = phi[i] * (p - 1);
        mu[i * p] = -mu[i];
      }
    }
  }
}

}  // namespace PhiMobius
}  // namespace CPCL
