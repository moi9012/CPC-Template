#include <bits/stdc++.h>
using namespace std;

class LCA {
 public:
  explicit LCA(int n) : graph_(n), depth_(n, 0) {}

  void add_edge(int u, int v) {
    graph_[u].push_back(v);
    graph_[v].push_back(u);
  }

  void build(int root = 0) {
    int levels = 1;
    while ((1LL << levels) <= (int)graph_.size()) ++levels;
    up_.assign(levels, vector<int>(graph_.size(), root));
    vector<int> parent(graph_.size(), -1), order{root};
    parent[root] = root;
    for (int i = 0; i < (int)order.size(); ++i) {
      int u = order[i];
      for (int v : graph_[u]) if (v != parent[u]) {
        parent[v] = u;
        depth_[v] = depth_[u] + 1;
        order.push_back(v);
      }
    }
    up_[0] = parent;
    for (int k = 1; k < levels; ++k)
      for (int v = 0; v < (int)graph_.size(); ++v)
        up_[k][v] = up_[k - 1][up_[k - 1][v]];
  }

  int query(int u, int v) const {
    if (depth_[u] < depth_[v]) swap(u, v);
    u = lift(u, depth_[u] - depth_[v]);
    if (u == v) return u;
    for (int k = (int)up_.size() - 1; k >= 0; --k) {
      if (up_[k][u] != up_[k][v]) {
        u = up_[k][u];
        v = up_[k][v];
      }
    }
    return up_[0][u];
  }

 private:
  int lift(int u, int k) const {
    for (int j = 0; k; ++j, k >>= 1)
      if (k & 1) u = up_[j][u];
    return u;
  }

  vector<vector<int>> graph_, up_;
  vector<int> depth_;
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
    LCA lca(n);
    for (int v = 1; v < n; ++v) {
      int p;
      cin >> p;
      lca.add_edge(p - 1, v);
    }
    lca.build();
    while (q--) {
      int u, v;
      cin >> u >> v;
      cout << lca.query(u - 1, v - 1) + 1 << '\n';
    }
  }
}
