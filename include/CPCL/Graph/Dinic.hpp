#pragma once

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <queue>
#include <vector>

namespace CPCL {

using ll = long long;

struct Dinic {
  struct Edge {
    int to;
    ll cap;
    int rev;  // 反向边在 G[to] 中的下标
    ll initial_cap;
  };

  int n;
  std::vector<std::vector<Edge>> G;
  std::vector<int> level, iter;
  std::vector<bool> visited;  // 用于标记最小割的 S 集合

  Dinic(int _n) : n(_n) {
    assert(n > 0);
    G.resize(n);
    level.resize(n);
    iter.resize(n);
    visited.resize(n, false);
  }

  // 添加有向边 from -> to，容量为 cap
  void add_edge(int from, int to, ll cap) {
    assert(0 <= from && from < n);
    assert(0 <= to && to < n);
    assert(from != to);
    assert(cap >= 0);
    G[from].push_back({to, cap, (int)G[to].size(), cap});
    G[to].push_back({from, 0, (int)G[from].size() - 1, 0});
  }

  // 添加无向边（双向容量均为 cap）
  void add_undirected_edge(int u, int v, ll cap) {
    assert(0 <= u && u < n);
    assert(0 <= v && v < n);
    assert(u != v);
    assert(cap >= 0);
    G[u].push_back({v, cap, (int)G[v].size(), cap});
    G[v].push_back({u, cap, (int)G[u].size() - 1, cap});
  }

  // BFS 构建分层图
  bool bfs(int s, int t) {
    std::fill(level.begin(), level.end(), -1);
    std::queue<int> q;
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

  // DFS 寻找增广路
  ll dfs(int v, int t, ll f) {
    if (v == t) return f;
    for (int& i = iter[v]; i < (int)G[v].size(); i++) {
      Edge& e = G[v][i];
      if (e.cap > 0 && level[v] < level[e.to]) {
        ll d = dfs(e.to, t, std::min(f, e.cap));
        if (d > 0) {
          e.cap -= d;
          G[e.to][e.rev].cap += d;
          return d;
        }
      }
    }
    return 0;
  }

  // 计算最大流
  ll max_flow(int s, int t) {
    assert(0 <= s && s < n);
    assert(0 <= t && t < n);
    assert(s != t);
    ll flow = 0;
    while (bfs(s, t)) {
      std::fill(iter.begin(), iter.end(), 0);
      ll f;
      while ((f = dfs(s, t, LLONG_MAX)) > 0) flow += f;
    }
    return flow;
  }

  // --- 最小割与流量查询（必须在 max_flow 之后调用） ---

  // 在残量网络中从 s 出发遍历，标记 S 集合
  void dfs_min_cut(int v) {
    visited[v] = true;
    for (const auto& e : G[v]) {
      if (e.cap > 0 && !visited[e.to]) dfs_min_cut(e.to);
    }
  }

  // 获取最小割的 S 集合划分（visited[i]=true 属于 S 集合，false 属于 T 集合）
  void get_min_cut_partition(int s) {
    assert(0 <= s && s < n);
    std::fill(visited.begin(), visited.end(), false);
    dfs_min_cut(s);
  }

  // 获取某条已添加边的实际流量（建图时记录的 u 和 idx；无向边按该方向返回有符号流量）
  ll get_edge_flow(int u, int idx) {
    assert(0 <= u && u < n);
    assert(0 <= idx && idx < (int)G[u].size());
    const Edge& e = G[u][idx];
    const Edge& rev = G[e.to][e.rev];
    return rev.cap - rev.initial_cap;
  }

  // 打印最小割的具体割边（S -> T 的饱和边）
  void print_min_cut_edges(int s) {
    get_min_cut_partition(s);
    std::cout << "最小割边集 (S -> T):" << std::endl;
    for (int u = 0; u < n; u++) {
      if (!visited[u]) continue;
      for (const auto& e : G[u]) {
        if (!visited[e.to] && e.cap == 0 && G[e.to][e.rev].cap > 0) {
          std::cout << u << " -> " << e.to << " (割边, 流量: "
                    << G[e.to][e.rev].cap << ")" << std::endl;
        }
      }
    }
  }
};

}  // namespace CPCL
