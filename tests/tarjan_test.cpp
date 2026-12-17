#include <algorithm>
#include <cassert>
#include <queue>
#include <random>
#include <tuple>
#include <vector>

#include <CPCL/Graph/Tarjan.hpp>

static std::vector<std::vector<bool>> reachability(
    const std::vector<std::vector<int>>& graph) {
  int n = static_cast<int>(graph.size());
  std::vector<std::vector<bool>> reach(n, std::vector<bool>(n, false));
  for (int s = 0; s < n; ++s) {
    std::queue<int> q;
    q.push(s);
    reach[s][s] = true;
    while (!q.empty()) {
      int u = q.front();
      q.pop();
      for (int v : graph[u]) {
        if (!reach[s][v]) {
          reach[s][v] = true;
          q.push(v);
        }
      }
    }
  }
  return reach;
}

static bool satisfies(int mask,
                      const std::vector<std::tuple<int, bool, int, bool>>& clauses) {
  for (const auto& [a, va, b, vb] : clauses) {
    bool xa = ((mask >> a) & 1) != 0;
    bool xb = ((mask >> b) & 1) != 0;
    if ((xa == va) || (xb == vb)) continue;
    return false;
  }
  return true;
}

int main() {
  // SCC: one non-trivial component and two singleton components.
  CPCL::TarjanSCC scc(4);
  scc.add_edge(0, 1);
  scc.add_edge(1, 2);
  scc.add_edge(2, 0);
  scc.add_edge(2, 3);
  scc.run();
  assert(scc.comp[0] == scc.comp[1]);
  assert(scc.comp[1] == scc.comp[2]);
  assert(scc.comp[2] != scc.comp[3]);
  assert(scc.scc_cnt == 2);

  // Forced true and contradictory 2-SAT instances.
  CPCL::TwoSAT forced(1);
  forced.add_clause(0, true, 0, true);
  assert(forced.solve() == std::vector<int>{1});

  CPCL::TwoSAT impossible(1);
  impossible.add_clause(0, true, 0, true);
  impossible.add_clause(0, false, 0, false);
  assert(impossible.solve().empty());

  // Randomized SCC differential tests against mutual reachability.
  std::mt19937 rng(0x7A2A4);
  for (int trial = 0; trial < 400; ++trial) {
    int n = 1 + static_cast<int>(rng() % 10);
    CPCL::TarjanSCC graph(n);
    std::vector<std::vector<int>> adj(n);
    int m = static_cast<int>(rng() % (n * n + 1));
    for (int i = 0; i < m; ++i) {
      int u = static_cast<int>(rng() % n);
      int v = static_cast<int>(rng() % n);
      graph.add_edge(u, v);
      adj[u].push_back(v);
    }
    graph.run();
    const auto reach = reachability(adj);
    for (int u = 0; u < n; ++u) {
      for (int v = 0; v < n; ++v) {
        assert((graph.comp[u] == graph.comp[v]) ==
               (reach[u][v] && reach[v][u]));
      }
      for (int v : adj[u]) {
        if (graph.comp[u] != graph.comp[v])
          assert(graph.comp[u] > graph.comp[v]);
      }
    }
  }

  // Randomized 2-SAT differential tests against exhaustive assignments.
  for (int trial = 0; trial < 500; ++trial) {
    int n = 1 + static_cast<int>(rng() % 9);
    int m = static_cast<int>(rng() % 25);
    CPCL::TwoSAT solver(n);
    std::vector<std::tuple<int, bool, int, bool>> clauses;
    for (int i = 0; i < m; ++i) {
      int a = static_cast<int>(rng() % n);
      int b = static_cast<int>(rng() % n);
      bool va = rng() & 1;
      bool vb = rng() & 1;
      clauses.push_back({a, va, b, vb});
      solver.add_clause(a, va, b, vb);
    }

    bool possible = false;
    for (int mask = 0; mask < (1 << n); ++mask)
      if (satisfies(mask, clauses)) possible = true;

    const auto answer = solver.solve();
    assert(answer.empty() == !possible);
    if (possible) {
      int mask = 0;
      for (int i = 0; i < n; ++i) mask |= answer[i] << i;
      assert(satisfies(mask, clauses));
    }
  }
}
