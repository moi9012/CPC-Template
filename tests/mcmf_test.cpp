#include <algorithm>
#include <cassert>
#include <functional>
#include <random>
#include <tuple>
#include <utility>
#include <vector>

#include <CPCL/Graph/MCMF.hpp>

struct TestEdge {
  int u, v, cap, cost;
};

static std::pair<long long, long long> brute_min_cost_max_flow(
    int n, const std::vector<TestEdge>& edges, long long& best_variable_cost) {
  std::vector<long long> balance(n, 0);
  long long best_flow = -1;
  long long best_cost = (1LL << 60);
  best_variable_cost = (1LL << 60);

  std::function<void(int, long long)> dfs = [&](int idx, long long cost) {
    if (idx == static_cast<int>(edges.size())) {
      for (int v = 1; v + 1 < n; ++v)
        if (balance[v] != 0) return;
      long long flow = -balance[0];
      if (flow < 0 || balance[n - 1] != flow) return;
      best_variable_cost = std::min(best_variable_cost, cost);
      if (flow > best_flow || (flow == best_flow && cost < best_cost)) {
        best_flow = flow;
        best_cost = cost;
      }
      return;
    }
    const auto& e = edges[idx];
    for (int f = 0; f <= e.cap; ++f) {
      balance[e.u] -= f;
      balance[e.v] += f;
      dfs(idx + 1, cost + 1LL * f * e.cost);
      balance[e.u] += f;
      balance[e.v] -= f;
    }
  };
  dfs(0, 0);
  if (best_variable_cost == (1LL << 60)) best_variable_cost = 0;
  return {best_flow, best_cost};
}

int main() {
  // A fixed minimum-cost maximum-flow example.
  CPCL::MCMF graph(4);
  graph.add_edge(0, 1, 2, 1);
  graph.add_edge(0, 2, 1, 2);
  graph.add_edge(1, 2, 1, 0);
  graph.add_edge(1, 3, 1, 3);
  graph.add_edge(2, 3, 2, 1);
  assert((graph.run(0, 3) == std::pair<long long, long long>{3, 9}));

  // Maximum-gain mode only augments paths with negative total cost.
  CPCL::MCMF gain(3);
  gain.add_edge(0, 1, 1, -5);
  gain.add_edge(1, 2, 1, 2);
  gain.add_edge(0, 2, 1, 0);
  assert((gain.run(0, 2, true) ==
          std::pair<long long, long long>{1, -3}));

  // Assignment example from the original template.
  const int N = 2, K = 1, S = 0, T = 2 * N + 1;
  const long long A[N][N] = {{5, 1}, {2, 4}};
  CPCL::MCMF assignment(T + 1);
  for (int i = 1; i <= N; ++i) assignment.add_edge(S, i, K, 0);
  for (int i = 1; i <= N; ++i)
    for (int j = 1; j <= N; ++j)
      assignment.add_edge(i, N + j, 1, -A[i - 1][j - 1]);
  for (int j = 1; j <= N; ++j) assignment.add_edge(N + j, T, K, 0);
  auto result = assignment.run(S, T, true);
  assert(result.first == 2 && result.second == -9);

  // Randomized differential tests on DAGs; exhaustive edge-flow enumeration
  // independently computes min-cost max-flow and the variable-flow optimum.
  std::mt19937 rng(0x4D434D46);
  for (int trial = 0; trial < 300; ++trial) {
    int n = 2 + static_cast<int>(rng() % 5);
    int m = static_cast<int>(rng() % 9);
    std::vector<TestEdge> edges;
    CPCL::MCMF st(n);
    for (int i = 0; i < m; ++i) {
      int u = static_cast<int>(rng() % (n - 1));
      int v = u + 1 + static_cast<int>(rng() % (n - u - 1));
      int cap = static_cast<int>(rng() % 3);
      int cost = static_cast<int>(rng() % 14) - 5;
      edges.push_back({u, v, cap, cost});
      st.add_edge(u, v, cap, cost);
    }
    long long best_variable_cost;
    const auto expected = brute_min_cost_max_flow(n, edges, best_variable_cost);
    assert(st.run(0, n - 1) == expected);

    CPCL::MCMF variable(n);
    for (const auto& e : edges) variable.add_edge(e.u, e.v, e.cap, e.cost);
    const auto got = variable.run(0, n - 1, true);
    assert(got.second == best_variable_cost);
  }
}
