#include <cassert>
#include <algorithm>
#include <random>
#include <vector>

#include <CPCL/Math/ModularArithmetic.hpp>

static long long brute_pow(long long a, long long b, long long p) {
  long long result = 1 % p;
  for (long long i = 0; i < b; ++i) result = result * a % p;
  return result;
}

int main() {
  using CPCL::ModularArithmetic::get_inv;
  using CPCL::ModularArithmetic::inv;
  using CPCL::ModularArithmetic::qpow;

  assert(qpow(2, 10, 1000) == 24);
  assert(qpow(0, 0, 7) == 1);
  assert(inv(3, 7) == 5);
  assert(inv(1, 2) == 1);
  assert((get_inv(6, 7) == std::vector<long long>{0, 1, 4, 5, 2, 3, 6}));

  std::mt19937_64 rng(0xA11CE);
  const std::vector<int> primes = {2, 3, 5, 7, 11, 97, 1009, 10007, 1000003};
  for (int trial = 0; trial < 5000; ++trial) {
    long long p = primes[rng() % primes.size()];
    long long a = static_cast<long long>(rng() % (p * 4));
    long long b = static_cast<long long>(rng() % 100);
    assert(qpow(a, b, p) == brute_pow(a % p, b, p));
    if (a % p != 0) assert(a * inv(a, p) % p == 1);

    int n = 1 + static_cast<int>(rng() % std::min<long long>(p - 1, 1000));
    const auto values = get_inv(n, p);
    for (int i = 1; i <= n; ++i) {
      assert(values[i] > 0 && values[i] < p);
      assert(1LL * i * values[i] % p == 1);
      assert(values[i] == inv(i, p));
    }
  }
}
