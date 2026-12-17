#include <cassert>
#include <numeric>
#include <random>

#include <CPCL/Math/Euclid.hpp>

int main() {
  using CPCL::Euclid::exgcd;
  using CPCL::Euclid::floor_sum;
  using CPCL::Euclid::gcd;

  assert(gcd(12, 18) == 6);
  assert(gcd(0, 0) == 0);
  assert(gcd(0, 17) == 17);

  long long x, y;
  long long d = exgcd(12, 18, x, y);
  assert(d == 6 && 12 * x + 18 * y == d);
  assert(floor_sum(4, 2, 3, 5) == 5);
  assert(floor_sum(-1, 2, 3, 5) == 0);
  assert(floor_sum(10, 0, 7, 3) == 22);

  std::mt19937_64 rng(0xE0C11D);
  for (int trial = 0; trial < 5000; ++trial) {
    long long a = rng() % 1000000000;
    long long b = rng() % 1000000000;
    assert(gcd(a, b) == std::gcd(a, b));
    long long xx, yy;
    long long g = exgcd(a, b, xx, yy);
    assert(g == std::gcd(a, b));
    assert(a * xx + b * yy == g);

    long long n = rng() % 30;
    long long fa = rng() % 100;
    long long fb = rng() % 100;
    long long fc = 1 + rng() % 30;
    long long expected = 0;
    for (long long i = 0; i <= n; ++i)
      expected += (fa * i + fb) / fc;
    assert(floor_sum(n, fa, fb, fc) == expected);
  }
}
