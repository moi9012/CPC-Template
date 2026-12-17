#include <cassert>
#include <vector>

#define main cpcl_segment_tree_template_main
#include <CPCL/DS/SegmentTree.hpp>
#undef main

int main() {
  std::vector<ll> a{1, 2, 3, 4};
  st.build(1, 0, 3, a);

  assert(st.query_sum(1, 0, 3) == 10);
  assert(st.query_sum(1, 1, 2) == 5);
  assert(st.query_max(1, 0, 3) == 4);
  assert(st.query_max(1, 1, 2) == 3);

  st.update(1, 1, 2, 2, 1);
  assert(st.query_sum(1, 0, 3) == 17);
  assert(st.query_max(1, 0, 3) == 7);
  assert(st.find_first(1, 0, 3, 6) == 2);
  assert(st.find_first(1, 3, 3, 7) == -1);

  st.update(1, 0, 3, 1, 2);
  assert(st.query_sum(1, 1, 3) == 22);
  assert(st.query_max(1, 1, 3) == 9);
  assert(st.find_first(1, 2, 3, 8) == 2);

  // find_prefix should return the first index whose prefix sum in [ql, qr]
  // reaches V. This case checks that the right subtree receives the
  // remaining threshold after the left subtree has been considered.
  std::vector<ll> b{2, 3, 4, 5};
  st.build(1, 0, 3, b);
  assert(st.find_prefix(1, 0, 3, 4) == 1);

  return 0;
}
