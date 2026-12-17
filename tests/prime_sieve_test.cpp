#include <cassert>
#include <random>
#include <vector>

#include <CPCL/Math/PrimeSieve.hpp>

static bool is_prime(int x) {
  if (x < 2) return false;
  for (int d = 2; 1LL * d * d <= x; ++d)
    if (x % d == 0) return false;
  return true;
}

int main() {
  using CPCL::PrimeSieve::get_primes;
  using CPCL::PrimeSieve::is_comp;
  using CPCL::PrimeSieve::primes;

  get_primes(0);
  assert(primes.empty() && is_comp.size() == 1);
  get_primes(1);
  assert(primes.empty() && is_comp.size() == 2);
  get_primes(2);
  assert((primes == std::vector<int>{2}));
  get_primes(10);
  assert((primes == std::vector<int>{2, 3, 5, 7}));
  assert(is_comp[0] == false && is_comp[1] == false);
  assert(is_comp[4] && is_comp[6] && !is_comp[7]);

  // Repeated calls must not retain primes from the previous larger limit.
  get_primes(100);
  assert(primes.size() == 25 && primes.back() == 97);
  get_primes(5);
  assert((primes == std::vector<int>{2, 3, 5}));

  std::mt19937 rng(0x51E7E);
  for (int trial = 0; trial < 500; ++trial) {
    int n = static_cast<int>(rng() % 5001);
    get_primes(n);
    std::vector<int> expected;
    for (int x = 2; x <= n; ++x)
      if (is_prime(x)) expected.push_back(x);
    assert(primes == expected);
    for (int x = 0; x <= n; ++x)
      assert(is_comp[x] == (x >= 2 && !is_prime(x)));
  }
}
