#pragma once

#include <cassert>
#include <vector>

namespace CPCL {
namespace PrimeSieve {

inline std::vector<int> primes;    // 存储筛选出的素数
inline std::vector<bool> is_comp;  // 标记数组，is_comp[i] = true 表示 i 是合数

using ll = long long;

/*
 * ================== 线性筛 (欧拉筛) ==================
 * 每个合数只会被它的最小质因子筛掉，时间复杂度 O(n)。
 */
inline void get_primes(int n) {
  assert(n >= 0);
  primes.clear();
  is_comp.assign(n + 1, false);
  for (int i = 2; i <= n; ++i) {
    if (!is_comp[i]) primes.push_back(i);

    for (int p : primes) {
      if ((ll)i * p > n) break;
      is_comp[i * p] = true;
      if (i % p == 0) break;
    }
  }
}

}  // namespace PrimeSieve
}  // namespace CPCL
