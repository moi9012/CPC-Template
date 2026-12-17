#include <algorithm>
#include <cassert>
#include <random>
#include <vector>
#include <CPCL/DS/LazySegmentTree.hpp>

using ll = long long;
static constexpr ll MOD = CPCL::LazySegmentTree::MOD;

static ll norm(ll x) {
  x %= MOD;
  if (x < 0) x += MOD;
  return x;
}

static void test_basic() {
  std::vector<ll> a{1, 2, 3, 4, 5};
  CPCL::LazySegmentTree st(a);
  assert(st.range_sum(0, 5) == 15);
  assert(st.range_max(0, 5) == 5);
  st.range_affine(1, 4, 2, 3);  // 1, 7, 9, 11, 5
  assert(st.range_sum(0, 5) == 33);
  assert(st.range_sum(1, 4) == 27);
  assert(st.range_max(0, 5) == 11);
  assert(st.range_max(1, 4) == 11);
  st.range_affine(0, 5, 1, 4);
  assert(st.range_max(0, 5) == 15);
  assert(st.range_sum(0, 5) == 53);
}

static void test_composed_tags() {
  CPCL::LazySegmentTree st(std::vector<ll>{2, 3, 5, 7});
  st.range_affine(0, 4, 2, 1);  // 5, 7, 11, 15
  st.range_affine(1, 3, 3, 2);  // 5, 23, 35, 15
  assert(st.range_sum(0, 4) == 78);
  assert(st.range_max(0, 4) == 35);
  assert(st.range_max(1, 3) == 35);
  assert(st.range_sum(1, 3) == 58);
}

static void test_modulo_and_negative_initial_values() {
  CPCL::LazySegmentTree st(std::vector<ll>{-1, MOD + 2, 3});
  assert(st.range_sum(0, 3) == 4);
  assert(st.range_max(0, 3) == MOD + 2);
  st.range_affine(0, 3, 1, 2);
  assert(st.range_sum(0, 3) == 10);
  assert(st.range_max(0, 3) == MOD + 4);
}

static void test_randomized() {
  std::mt19937_64 rng(712367821);
  for (int n = 1; n <= 35; ++n) {
    std::vector<ll> a(n);
    for (auto& x : a) x = static_cast<ll>(rng() % 101);
    CPCL::LazySegmentTree st(a);
    std::vector<ll> actual = a;
    for (int step = 0; step < 300; ++step) {
      int l = rng() % (n + 1), r = rng() % (n + 1);
      if (l > r) std::swap(l, r);
      if (rng() % 3 != 0) {
        ll b = rng() % 2, c = rng() % 11;
        st.range_affine(l, r, b, c);
        for (int i = l; i < r; ++i) actual[i] = b * actual[i] + c;
      } else {
        ll sum = 0, mx = CPCL::LazySegmentTree::NEG_INF;
        for (int i = l; i < r; ++i) {
          sum = (sum + norm(actual[i])) % MOD;
          mx = std::max(mx, actual[i]);
        }
        assert(st.range_sum(l, r) == sum);
        assert(st.range_max(l, r) == mx);
      }
    }
    for (int l = 0; l <= n; ++l) {
      for (int r = l; r <= n; ++r) {
        ll sum = 0, mx = CPCL::LazySegmentTree::NEG_INF;
        for (int i = l; i < r; ++i) {
          sum = (sum + norm(actual[i])) % MOD;
          mx = std::max(mx, actual[i]);
        }
        assert(st.range_sum(l, r) == sum);
        assert(st.range_max(l, r) == mx);
      }
    }
  }
}

int main() {
  test_basic();
  test_composed_tags();
  test_modulo_and_negative_initial_values();
  test_randomized();
}
