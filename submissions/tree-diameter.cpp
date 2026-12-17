#include <bits/stdc++.h>
using namespace std;

static pair<int, vector<int>> bfs(const vector<vector<int>>& graph, int source,
                                  vector<int>* parent = nullptr) {
  vector<int> dist(graph.size(), -1), prev(graph.size(), -1);
  queue<int> que;
  que.push(source);
  dist[source] = 0;
  int farthest = source;
  while (!que.empty()) {
    int u = que.front();
    que.pop();
    if (dist[u] > dist[farthest]) farthest = u;
    for (int v : graph[u]) if (dist[v] == -1) {
      dist[v] = dist[u] + 1;
      prev[v] = u;
      que.push(v);
    }
  }
  if (parent) *parent = move(prev);
  return {farthest, move(dist)};
}

int main(int argc, char** argv) {
#ifdef CPCL_FILE_IO
  if (argc != 2) return 2;
  string name = argv[1];
  if (!freopen((name + ".in").c_str(), "r", stdin)) return 2;
  if (!freopen((name + ".out").c_str(), "w", stdout)) return 2;
#endif
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int tests;
  if (!(cin >> tests)) return 0;
  while (tests--) {
    int n;
    cin >> n;
    vector<vector<int>> graph(n);
    for (int i = 1; i < n; ++i) {
      int u, v;
      cin >> u >> v;
      --u; --v;
      graph[u].push_back(v);
      graph[v].push_back(u);
    }
    int a = bfs(graph, 0).first;
    auto result = bfs(graph, a);
    cout << result.second[result.first] << '\n';
  }
}
