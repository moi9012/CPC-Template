#include <bits/stdc++.h>

#define main cpcl_segment_tree_template_main
#include <CPCL/DS/SegmentTree.hpp>
#undef main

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

  int N, Q;
  if (!(cin >> N >> Q)) return 0;

  vector<ll> a(N);
  for (int i = 0; i < N; ++i) cin >> a[i];
  st.build(1, 0, N - 1, a);

  while (Q--) {
    int T;
    cin >> T;
    if (T == 0) {
      int l, r;
      ll b, c;
      cin >> l >> r >> b >> c;
      st.update(1, l, r - 1, b % MOD, c % MOD);
    } else if (T == 1) {
      int l, r;
      cin >> l >> r;
      cout << st.query_sum(1, l, r - 1) << '\\n';
    } else if (T == 2) {
      int l, r;
      cin >> l >> r;
      cout << st.query_max(1, l, r - 1) << '\\n';
    } else {
      int l;
      ll V;
      cin >> l >> V;
      int ans = st.find_first(1, l, N - 1, V);
      cout << (ans == -1 ? N : ans) << '\\n';
    }
  }
  return 0;
}
