#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Edge {
  int to;
  ll cap, cost;
  int rev;
};

struct MCMF {
  int n;
  vector<vector<Edge>> G;
  vector<ll> dist;
  vector<int> iter;
  vector<bool> inq, visited;

  MCMF(int n) : n(n), G(n), dist(n), iter(n), inq(n), visited(n) {}

  void add_edge(int from, int to, ll cap, ll cost) {
    G[from].push_back({to, cap, cost, (int)G[to].size()});
    G[to].push_back({from, 0, -cost, (int)G[from].size() - 1});
  }

  bool spfa(int s, int t) {
    fill(dist.begin(), dist.end(), LLONG_MAX);
    fill(inq.begin(), inq.end(), false);
    queue<int> q;
    dist[s] = 0;
    q.push(s);
    inq[s] = true;
    while (!q.empty()) {
      int v = q.front();
      q.pop();
      inq[v] = false;
      for (auto& e : G[v]) {
        if (e.cap <= 0 || dist[v] == LLONG_MAX) continue;
        if (e.cost > 0 && dist[v] > LLONG_MAX - e.cost) continue;
        if (e.cost < 0 && dist[v] < LLONG_MIN - e.cost) continue;
        ll nd = dist[v] + e.cost;
        if (dist[e.to] > nd) {
          dist[e.to] = nd;
          if (!inq[e.to]) {
            inq[e.to] = true;
            q.push(e.to);
          }
        }
      }
    }
    return dist[t] != LLONG_MAX;
  }

  ll dfs(int v, int t, ll f, ll& total_cost) {
    if (v == t) return f;
    visited[v] = true;
    for (int& i = iter[v]; i < (int)G[v].size(); i++) {
      Edge& e = G[v][i];
      if (e.cap <= 0 || dist[v] == LLONG_MAX || visited[e.to]) continue;
      if (e.cost > 0 && dist[v] > LLONG_MAX - e.cost) continue;
      if (e.cost < 0 && dist[v] < LLONG_MIN - e.cost) continue;
      if (dist[e.to] == dist[v] + e.cost) {
        ll d = dfs(e.to, t, min(f, e.cap), total_cost);
        if (d > 0) {
          e.cap -= d;
          G[e.to][e.rev].cap += d;
          total_cost += d * e.cost;
          visited[v] = false;
          return d;
        }
      }
    }
    visited[v] = false;
    return 0;
  }

  pair<ll, ll> run(int s, int t, bool stop_on_positive = false) {
    ll flow = 0, cost = 0;
    while (spfa(s, t)) {
      if (stop_on_positive && dist[t] >= 0) break;
      while (true) {
        fill(iter.begin(), iter.end(), 0);
        fill(visited.begin(), visited.end(), false);
        ll f = dfs(s, t, LLONG_MAX, cost);
        if (f == 0) break;
        flow += f;
      }
    }
    return {flow, cost};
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
    int n, m, s, t, mode;
    cin >> n >> m >> s >> t >> mode;
    --s;
    --t;
    MCMF graph(n);
    for (int i = 0; i < m; ++i) {
      int u, v;
      ll cap, cost;
      cin >> u >> v >> cap >> cost;
      graph.add_edge(u - 1, v - 1, cap, cost);
    }
    auto result = graph.run(s, t, mode != 0);
    if (mode == 0) cout << result.first << ' ' << result.second << '\n';
    else cout << result.second << '\n';
  }
}
