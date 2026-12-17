#include <cassert>
#include <random>
#include <vector>

#include <CPCL/Math/PhiMobius.hpp>

static int brute_phi(int n) {
  int result = n;
  int x = n;
  for (int p = 2; p * p <= x; ++p) {
    if (x % p) continue;
    result -= result / p;
    while (x % p == 0) x /= p;
  }
  if (x > 1) result -= result / x;
  return result;
}

static int brute_mu(int n) {
  int sign = 1;
  for (int p = 2; p * p <= n; ++p) {
    if (n % p) continue;
    n /= p;
    sign = -sign;
    if (n % p == 0) return 0;
    while (n % p == 0) n /= p;
  }
  if (n > 1) sign = -sign;
  return sign;
}

int main() {
  using CPCL::PhiMobius::get_num_theory;
  using CPCL::PhiMobius::phi;
  using CPCL::PhiMobius::mu;
  using CPCL::PhiMobius::primes;

  get_num_theory(0);
  assert(phi.size() == 1 && mu.size() == 1 && primes.empty());
  get_num_theory(1);
  assert(phi[1] == 1 && mu[1] == 1 && primes.empty());
  get_num_theory(10);
  assert((phi == std::vector<int>{0, 1, 1, 2, 2, 4, 2, 6, 4, 6, 4}));
  assert((mu == std::vector<int>{0, 1, -1, -1, 0, -1, 1, -1, 0, 0, 1}));

  // Repeated calls clear the prime list and rebuild both arithmetic functions.
  get_num_theory(100);
  assert(primes.size() == 25 && primes.back() == 97);
  get_num_theory(5);
  assert((primes == std::vector<int>{2, 3, 5}));

  std::mt19937 rng(0xF1B0B1);
  for (int trial = 0; trial < 400; ++trial) {
    int n = static_cast<int>(rng() % 3001);
    get_num_theory(n);
    for (int x = 1; x <= n; ++x) {
      assert(phi[x] == brute_phi(x));
      assert(mu[x] == brute_mu(x));
    }
  }
}
