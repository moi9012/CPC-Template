#include <bits/stdc++.h>
using namespace std;

struct TarjanSCC {
  vector<vector<int>> adj;
  vector<int> dfn, low, stk, comp;
  vector<bool> in_stk;
  int timer, scc_cnt;

  TarjanSCC(int n)
      : adj(n), dfn(n, 0), low(n, 0), comp(n, -1),
        in_stk(n, false), timer(0), scc_cnt(0) {}

  void add_edge(int u, int v) { adj[u].push_back(v); }

  void dfs(int u) {
    dfn[u] = low[u] = ++timer;
    stk.push_back(u);
    in_stk[u] = true;
    for (int v : adj[u]) {
      if (!dfn[v]) {
        dfs(v);
        low[u] = min(low[u], low[v]);
      } else if (in_stk[v]) {
        low[u] = min(low[u], dfn[v]);
      }
    }
    if (dfn[u] == low[u]) {
      ++scc_cnt;
      while (true) {
        int v = stk.back();
        stk.pop_back();
        in_stk[v] = false;
        comp[v] = scc_cnt;
        if (v == u) break;
      }
    }
  }

  void run() {
    for (int i = 0; i < (int)adj.size(); ++i)
      if (!dfn[i]) dfs(i);
  }
};

struct TwoSAT {
  int n;
  TarjanSCC g;

  TwoSAT(int n) : n(n), g(2 * n) {}

  void add_edge(int u, int v) { g.add_edge(u, v); }

  void add_clause(int a, bool val_a, int b, bool val_b) {
    int node_a = val_a ? a : a + n;
    int node_b = val_b ? b : b + n;
    int neg_node_a = val_a ? a + n : a;
    int neg_node_b = val_b ? b + n : b;
    add_edge(neg_node_a, node_b);
    add_edge(neg_node_b, node_a);
  }

  vector<int> solve() {
    g.run();
    for (int i = 0; i < n; ++i)
      if (g.comp[i] == g.comp[i + n]) return {};
    vector<int> res(n);
    for (int i = 0; i < n; ++i)
      res[i] = (g.comp[i] < g.comp[i + n]) ? 1 : 0;
    return res;
  }
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int tests;
  if (!(cin >> tests)) return 0;
  while (tests--) {
    int n, m;
    cin >> n >> m;
    TwoSAT solver(n);
    for (int i = 0; i < m; ++i) {
      int a, va, b, vb;
      cin >> a >> va >> b >> vb;
      solver.add_clause(a - 1, va != 0, b - 1, vb != 0);
    }
    const auto answer = solver.solve();
    if (answer.empty()) {
      cout << "IMPOSSIBLE\n";
    } else {
      cout << "POSSIBLE\n";
      for (int x : answer) cout << x << ' ';
      cout << '\n';
    }
  }
}
