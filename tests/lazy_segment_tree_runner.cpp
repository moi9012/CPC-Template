#include <bits/stdc++.h>
#include <CPCL/DS/LazySegmentTree.hpp>
using namespace std;

int main(int argc, char** argv) {
#ifdef CPCL_FILE_IO
  if (argc != 2) return 2;
  string name = argv[1];
  if (freopen((name + ".in").c_str(), "r", stdin) == nullptr) return 2;
  if (freopen((name + ".out").c_str(), "w", stdout) == nullptr) return 2;
#endif
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, q;
  if (!(cin >> n >> q)) return 0;
  vector<long long> a(n);
  for (auto& x : a) cin >> x;
  CPCL::LazySegmentTree st(a);

  while (q--) {
    int type, l, r;
    cin >> type >> l >> r;  // 0-based, half-open [l, r)
    if (type == 0) {
      long long b, c;
      cin >> b >> c;
      st.range_affine(l, r, b, c);
    } else if (type == 1) {
      cout << st.range_sum(l, r) << '\n';
    } else if (type == 2) {
      cout << st.range_max(l, r) << '\n';
    } else {
      return 1;
    }
  }
  return 0;
}
