#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Dinic {
  struct Edge {
    int to;
    ll cap;
    int rev;
  };
  int n;
  vector<vector<Edge>> G;
  vector<int> level, iter;

  Dinic(int _n) : n(_n), G(n), level(n), iter(n) {}

  void add_edge(int from, int to, ll cap) {
    G[from].push_back({to, cap, (int)G[to].size()});
    G[to].push_back({from, 0, (int)G[from].size() - 1});
  }

  bool bfs(int s, int t) {
    fill(level.begin(), level.end(), -1);
    queue<int> q;
    level[s] = 0;
    q.push(s);
    while (!q.empty()) {
      int v = q.front();
      q.pop();
      for (const auto& e : G[v]) {
        if (e.cap > 0 && level[e.to] < 0) {
          level[e.to] = level[v] + 1;
          q.push(e.to);
        }
      }
    }
    return level[t] != -1;
  }

  ll dfs(int v, int t, ll f) {
    if (v == t) return f;
    for (int& i = iter[v]; i < (int)G[v].size(); i++) {
      Edge& e = G[v][i];
      if (e.cap > 0 && level[v] < level[e.to]) {
        ll d = dfs(e.to, t, min(f, e.cap));
        if (d > 0) {
          e.cap -= d;
          G[e.to][e.rev].cap += d;
          return d;
        }
      }
    }
    return 0;
  }

  ll max_flow(int s, int t) {
    ll flow = 0;
    while (bfs(s, t)) {
      fill(iter.begin(), iter.end(), 0);
      ll f;
      while ((f = dfs(s, t, LLONG_MAX)) > 0) flow += f;
    }
    return flow;
  }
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
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    --s;
    --t;
    Dinic dinic(n);
    for (int i = 0; i < m; ++i) {
      int type, u, v;
      ll cap;
      cin >> type >> u >> v >> cap;
      --u;
      --v;
      if (type == 0) dinic.add_edge(u, v, cap);
      else {
        // This problem runner also supports the template's undirected-edge mode.
        // Model it with two independent directed capacity edges.
        dinic.add_edge(u, v, cap);
        dinic.add_edge(v, u, cap);
      }
    }
    cout << dinic.max_flow(s, t) << '\n';
  }
}
