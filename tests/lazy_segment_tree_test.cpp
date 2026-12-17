#include <algorithm>
#include <cassert>
#include <cstdint>
#include <random>
#include <vector>

#include <CPCL/DS/LazySegmentTree.hpp>

static void test_empty_tree() {
  CPCL::LazySegmentTree st(0);
  assert(st.size() == 0);
  assert(st.range_sum(0, 0) == 0);
  st.range_add(0, 0, 123);
  assert(st.range_sum(0, 0) == 0);

  const std::vector<long long> empty;
  CPCL::LazySegmentTree from_vector(empty);
  assert(from_vector.size() == 0);
  assert(from_vector.range_sum(0, 0) == 0);
}

static void test_basic_operations() {
  std::vector<long long> values{1, 2, 3, 4, 5};
  CPCL::LazySegmentTree st(values);

  assert(st.size() == 5);
  assert(st.range_sum(0, 5) == 15);
  assert(st.range_sum(1, 4) == 9);
  assert(st.range_sum(2, 2) == 0);

  st.range_add(1, 4, 10);
  assert(st.range_sum(0, 5) == 45);
  assert(st.range_sum(1, 4) == 39);
  assert(st.range_sum(0, 1) == 1);
  assert(st.range_sum(4, 5) == 5);

  st.range_add(0, 5, -2);
  assert(st.range_sum(0, 5) == 35);
  assert(st.range_sum(2, 3) == 11);
  assert(st.range_sum(0, 2) == 11);
}

static void test_boundaries_and_overlapping_updates() {
  CPCL::LazySegmentTree st(std::vector<long long>{7});

  assert(st.range_sum(0, 1) == 7);
  st.range_add(0, 1, 5);
  st.range_add(0, 1, -3);
  assert(st.range_sum(0, 1) == 9);

  std::vector<long long> values(8, 0);
  CPCL::LazySegmentTree tree(values);
  tree.range_add(0, 8, 3);
  tree.range_add(2, 7, 4);
  tree.range_add(4, 8, -2);
  assert(tree.range_sum(0, 8) == 34);
  assert(tree.range_sum(0, 2) == 6);
  assert(tree.range_sum(2, 4) == 14);
  assert(tree.range_sum(4, 7) == 15);
  assert(tree.range_sum(7, 8) == 1);

  tree.range_add(3, 3, 100);
  assert(tree.range_sum(3, 3) == 0);
  assert(tree.range_sum(0, 8) == 34);
}

static void test_zero_initialized_tree() {
  CPCL::LazySegmentTree st(4);
  assert(st.size() == 4);
  assert(st.range_sum(0, 4) == 0);

  st.range_add(1, 3, 6);
  assert(st.range_sum(0, 4) == 12);
  assert(st.range_sum(1, 2) == 6);
  assert(st.range_sum(2, 4) == 6);
}

static void test_randomized_against_vector() {
  std::mt19937_64 rng(0xC0FFEEULL);

  for (int n = 1; n <= 40; ++n) {
    std::vector<long long> values(n);
    for (long long& value : values) {
      value = static_cast<long long>(rng() % 201) - 100;
    }

    CPCL::LazySegmentTree st(values);
    for (int step = 0; step < 500; ++step) {
      int l = static_cast<int>(rng() % (n + 1));
      int r = static_cast<int>(rng() % (n + 1));
      if (l > r) std::swap(l, r);

      if (rng() % 2 == 0) {
        const long long delta =
            static_cast<long long>(rng() % 201) - 100;
        st.range_add(l, r, delta);
        for (int i = l; i < r; ++i) values[i] += delta;
      } else {
        long long expected = 0;
        for (int i = l; i < r; ++i) expected += values[i];
        assert(st.range_sum(l, r) == expected);
      }
    }

    for (int l = 0; l <= n; ++l) {
      for (int r = l; r <= n; ++r) {
        long long expected = 0;
        for (int i = l; i < r; ++i) expected += values[i];
        assert(st.range_sum(l, r) == expected);
      }
    }
  }
}

int main() {
  test_empty_tree();
  test_basic_operations();
  test_boundaries_and_overlapping_updates();
  test_zero_initialized_tree();
  test_randomized_against_vector();
}
