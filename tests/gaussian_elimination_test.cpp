#include <cassert>
#include <cmath>
#include <vector>

#include "CPCL/Math/GaussianElimination.hpp"

using namespace CPCL::Gaussian;

int main() {
  {
    std::vector<std::vector<double>> a = {{1, 1, 3}, {2, -1, 0}};
    assert(gauss(a, 2) == 0);
    assert(std::fabs(a[0][2] - 1.0) < EPS);
    assert(std::fabs(a[1][2] - 2.0) < EPS);
  }
  {
    std::vector<std::vector<double>> a = {{1, 1, 2}, {2, 2, 4}};
    assert(gauss(a, 2) == 1);
  }
  {
    std::vector<std::vector<double>> a = {{1, 1, 2}, {2, 2, 5}};
    assert(gauss(a, 2) == 2);
  }
  {
    std::vector<std::vector<double>> a = {{1, 2}, {3, 4}};
    assert(std::fabs(determinant(a, 2) + 2.0) < EPS);
  }
  {
    std::vector<std::vector<double>> a = {{1, 2}, {2, 4}};
    assert(std::fabs(determinant(a, 2)) < EPS);
  }
  {
    std::vector<std::bitset<MAXM>> a(2);
    a[0][0] = 1; a[0][1] = 1; a[0][2] = 1;
    a[1][0] = 1; a[1][2] = 0;
    assert(gauss_xor(a, 2, 2) == 0);
    assert(a[0][2] == 0 && a[1][2] == 1);
  }
  {
    std::vector<std::bitset<MAXM>> a(1);
    a[0][0] = 1; a[0][1] = 1; a[0][2] = 1;
    assert(gauss_xor(a, 1, 2) == 1);
  }
  {
    std::vector<std::bitset<MAXM>> a(2);
    a[0][0] = 1; a[0][1] = 0;
    a[1][0] = 1; a[1][1] = 1;
    assert(gauss_xor(a, 2, 1) == 2);
  }
  {
    std::vector<std::vector<ll>> a = {{1, 1, 3}, {2, 6, 0}};
    assert(gauss_mod(a, 2, 7) == 0);
    assert(a[0][2] == 1 && a[1][2] == 2);
  }
  {
    std::vector<std::vector<ll>> a = {{1, 1, 2}, {2, 2, 4}};
    assert(gauss_mod(a, 2, 7) == 1);
  }
  {
    std::vector<std::vector<ll>> a = {{1, 1, 2}, {2, 2, 5}};
    assert(gauss_mod(a, 2, 7) == 2);
  }
  assert(qpow(3, 4, 7) == 4);
  return 0;
}
