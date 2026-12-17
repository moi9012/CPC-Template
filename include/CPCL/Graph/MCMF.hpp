#pragma once

#include <algorithm>
#include <cassert>
#include <climits>
#include <queue>
#include <utility>
#include <vector>

namespace CPCL {

using ll = long long;

struct Edge {
  int to;   // 边的终点
  ll cap;   // 剩余容量
  ll cost;  // 单位流量费用
  int rev;  // 反向边在 G[to] 中的下标
};

// ===================== 最小费用流模板 =====================
// 支持两种模式：
//   run(s, t, false) -> 最小费用最大流
//   run(s, t, true)  -> 最小费用流（只增广费用为负的路径，即最大收益）
// =========================================================
struct MCMF {
  int n;
  std::vector<std::vector<Edge>> G;
  std::vector<ll> dist;
  std::vector<int> iter;
  std::vector<bool> inq, visited;

  MCMF(int n) : n(n) {
    assert(n > 0);
    G.resize(n);
    dist.resize(n);
    iter.resize(n);
    inq.resize(n);
    visited.resize(n);
  }

  // 加有向边 from -> to，容量 cap，单位费用 cost
  void add_edge(int from, int to, ll cap, ll cost) {
    assert(0 <= from && from < n);
    assert(0 <= to && to < n);
    assert(from != to);
    assert(cap >= 0);
    assert(cost != LLONG_MIN);
    G[from].push_back({to, cap, cost, (int)G[to].size()});
    G[to].push_back({from, 0, -cost, (int)G[from].size() - 1});
  }

  // SPFA 求最短路（支持负权边，不支持负环）
  bool spfa(int s, int t) {
    std::fill(dist.begin(), dist.end(), LLONG_MAX);
    std::fill(inq.begin(), inq.end(), false);
    std::queue<int> q;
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
        const ll nd = dist[v] + e.cost;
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

  // DFS 多路增广，返回本次增广的流量
  ll dfs(int v, int t, ll f, ll& total_cost) {
    if (v == t) return f;
    visited[v] = true;
    for (int& i = iter[v]; i < (int)G[v].size(); i++) {
      Edge& e = G[v][i];
      if (e.cap <= 0 || dist[v] == LLONG_MAX || visited[e.to]) continue;
      if (e.cost > 0 && dist[v] > LLONG_MAX - e.cost) continue;
      if (e.cost < 0 && dist[v] < LLONG_MIN - e.cost) continue;
      if (dist[e.to] == dist[v] + e.cost) {
        ll d = dfs(e.to, t, std::min(f, e.cap), total_cost);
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

  // 主函数
  // stop_on_positive = true  : 只增广费用为负的路径，用于最大收益问题
  // stop_on_positive = false : 最小费用最大流
  // 返回 {总流量, 总费用}
  std::pair<ll, ll> run(int s, int t, bool stop_on_positive = false) {
    assert(0 <= s && s < n);
    assert(0 <= t && t < n);
    assert(s != t);
    ll flow = 0, cost = 0;
    while (spfa(s, t)) {
      if (stop_on_positive && dist[t] >= 0) break;
      // Tight edges can contain zero-cost cycles. Search simple augmenting
      // paths and restart current-arc pointers after each augmentation.
      while (true) {
        std::fill(iter.begin(), iter.end(), 0);
        std::fill(visited.begin(), visited.end(), false);
        ll f = dfs(s, t, LLONG_MAX, cost);
        if (f == 0) break;
        flow += f;
      }
    }
    return {flow, cost};
  }
};

}  // namespace CPCL
