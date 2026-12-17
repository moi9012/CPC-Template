#pragma once

#include <algorithm>
#include <cassert>
#include <vector>

namespace CPCL {

/*
 * ================== Tarjan 求强连通分量 (SCC) ==================
 * dfn[u] is the DFS discovery time; low[u] is the earliest active
 * ancestor reachable from u or its DFS subtree.
 * Time complexity: O(n + m).
 */
struct TarjanSCC {
  std::vector<std::vector<int>> adj;
  std::vector<int> dfn;
  std::vector<int> low;
  std::vector<int> stk;
  std::vector<int> comp;
  std::vector<bool> in_stk;
  int timer;
  int scc_cnt;

  TarjanSCC(int n)
      : adj(n),
        dfn(n, 0),
        low(n, 0),
        comp(n, -1),
        in_stk(n, false),
        timer(0),
        scc_cnt(0) {
    assert(n > 0);
  }

  int size() const { return static_cast<int>(adj.size()); }

  void add_edge(int u, int v) {
    assert(0 <= u && u < size());
    assert(0 <= v && v < size());
    adj[u].push_back(v);
  }

  void dfs(int u) {
    dfn[u] = low[u] = ++timer;
    stk.push_back(u);
    in_stk[u] = true;

    for (int v : adj[u]) {
      if (!dfn[v]) {
        dfs(v);
        low[u] = std::min(low[u], low[v]);
      } else if (in_stk[v]) {
        low[u] = std::min(low[u], dfn[v]);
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
    assert(timer == 0);
    for (int i = 0; i < size(); ++i) {
      if (!dfn[i]) dfs(i);
    }
  }
};

/*
 * ================== 2-SAT 求解器 ==================
 * x_i = true  -> node i
 * x_i = false -> node i + n
 * Time complexity: O(n + m).
 */
struct TwoSAT {
  int n;
  TarjanSCC g;

  TwoSAT(int n) : n(n), g(2 * n) {
    assert(n > 0);
  }

  // 添加边：u -> v
  void add_edge(int u, int v) { g.add_edge(u, v); }

  // 添加约束：(x_a == val_a) OR (x_b == val_b)
  void add_clause(int a, bool val_a, int b, bool val_b) {
    assert(0 <= a && a < n);
    assert(0 <= b && b < n);

    int node_a = val_a ? a : a + n;
    int node_b = val_b ? b : b + n;
    int neg_node_a = val_a ? a + n : a;
    int neg_node_b = val_b ? b + n : b;

    add_edge(neg_node_a, node_b);
    add_edge(neg_node_b, node_a);
  }

  // 返回空 vector 表示无解，否则返回长度为 n 的 0/1 数组
  std::vector<int> solve() {
    g.run();

    for (int i = 0; i < n; i++) {
      if (g.comp[i] == g.comp[i + n]) return {};
    }

    std::vector<int> res(n);
    for (int i = 0; i < n; i++) {
      res[i] = (g.comp[i] < g.comp[i + n]) ? 1 : 0;
    }
    return res;
  }
};

}  // namespace CPCL
