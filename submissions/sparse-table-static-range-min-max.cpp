#include <bits/stdc++.h>
using namespace std;

class SparseTable {
 public:
  explicit SparseTable(const vector<long long>& a) : n_(static_cast<int>(a.size())) {
    log_.assign(n_ + 1, 0);
    for (int i = 2; i <= n_; ++i) log_[i] = log_[i / 2] + 1;
    int levels = n_ == 0 ? 0 : log_[n_] + 1;
    mn_.assign(levels, vector<long long>(n_));
    mx_.assign(levels, vector<long long>(n_));
    if (n_ == 0) return;
    mn_[0] = mx_[0] = a;
    for (int j = 1; j < levels; ++j) {
      int half = 1 << (j - 1), len = half * 2;
      for (int i = 0; i + len <= n_; ++i) {
        mn_[j][i] = min(mn_[j - 1][i], mn_[j - 1][i + half]);
        mx_[j][i] = max(mx_[j - 1][i], mx_[j - 1][i + half]);
      }
    }
  }

  long long range_min(int l, int r) const {
    int k = log_[r - l], offset = 1 << k;
    return min(mn_[k][l], mn_[k][r - offset]);
  }
  long long range_max(int l, int r) const {
    int k = log_[r - l], offset = 1 << k;
    return max(mx_[k][l], mx_[k][r - offset]);
  }

 private:
  int n_;
  vector<int> log_;
  vector<vector<long long>> mn_, mx_;
};

int main(int argc, char** argv) {
#ifdef CPCL_FILE_IO
  if (argc != 2) return 2;
  string name = argv[1];
  if (freopen((name + ".in").c_str(), "r", stdin) == nullptr) return 2;
  if (freopen((name + ".out").c_str(), "w", stdout) == nullptr) return 2;
#endif
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int tests;
  if (!(cin >> tests)) return 0;
  while (tests--) {
    int n, q;
    cin >> n >> q;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    SparseTable st(a);
    while (q--) {
      int l, r;
      cin >> l >> r;
      --l;
      cout << st.range_min(l, r) << ' ' << st.range_max(l, r) << '\n';
    }
  }
}
