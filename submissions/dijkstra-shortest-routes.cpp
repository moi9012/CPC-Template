#include <bits/stdc++.h>
using namespace std;

class Dijkstra {
 public:
  static constexpr long long INF = numeric_limits<long long>::max() / 4;

  explicit Dijkstra(int n) : graph_(n), dist_(n, INF) {}

  void add_edge(int u, int v, long long w) {
    graph_[u].push_back({v, w});
  }

  const vector<long long>& run(int src) {
    fill(dist_.begin(), dist_.end(), INF);
    using State = pair<long long, int>;
    priority_queue<State, vector<State>, greater<State>> pq;
    dist_[src] = 0;
    pq.push({0, src});
    while (!pq.empty()) {
      auto [d, u] = pq.top();
      pq.pop();
      if (d != dist_[u]) continue;
      for (auto [v, w] : graph_[u]) {
        if (w > INF - d) continue;
        long long nd = d + w;
        if (nd < dist_[v]) {
          dist_[v] = nd;
          pq.push({nd, v});
        }
      }
    }
    return dist_;
  }

 private:
  vector<vector<pair<int, long long>>> graph_;
  vector<long long> dist_;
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
    int n, m;
    cin >> n >> m;
    Dijkstra graph(n);
    for (int i = 0; i < m; ++i) {
      int u, v;
      long long w;
      cin >> u >> v >> w;
      graph.add_edge(u - 1, v - 1, w);
    }
    const auto& dist = graph.run(0);
    for (int i = 0; i < n; ++i) {
      if (i) cout << ' ';
      cout << (dist[i] == Dijkstra::INF ? -1 : dist[i]);
    }
    cout << '\n';
  }
}
