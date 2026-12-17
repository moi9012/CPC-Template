#pragma once

#include <algorithm>
#include <cassert>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

namespace CPCL {

// Dijkstra's algorithm for directed graphs with non-negative edge weights.
// Vertices are 0-indexed. Unreachable vertices have distance INF.
// add_edge: O(1) amortized; run: O((V + E) log V); space: O(V + E).
class Dijkstra {
 public:
  static constexpr long long INF =
      std::numeric_limits<long long>::max() / 4;

  explicit Dijkstra(int n) : graph_(n), dist_(n, INF) {
    assert(n >= 0);
  }

  int size() const {
    return static_cast<int>(graph_.size());
  }

  void add_edge(int u, int v, long long w) {
    assert(0 <= u && u < size());
    assert(0 <= v && v < size());
    assert(w >= 0);
    graph_[u].push_back({v, w});
  }

  // Recomputes shortest distances from src and returns the distance array.
  const std::vector<long long>& run(int src) {
    assert(0 <= src && src < size());
    std::fill(dist_.begin(), dist_.end(), INF);

    using State = std::pair<long long, int>;
    std::priority_queue<State, std::vector<State>, std::greater<State>> pq;

    dist_[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
      const auto [d, u] = pq.top();
      pq.pop();

      if (d != dist_[u]) continue;

      for (const auto& [v, w] : graph_[u]) {
        // Avoid overflowing and keep INF reserved for unreachable/too-large paths.
        if (w > INF - d) continue;
        const long long nd = d + w;
        if (nd < dist_[v]) {
          dist_[v] = nd;
          pq.push({nd, v});
        }
      }
    }
    return dist_;
  }

  const std::vector<long long>& distances() const {
    return dist_;
  }

 private:
  std::vector<std::vector<std::pair<int, long long>>> graph_;
  std::vector<long long> dist_;
};

}  // namespace CPCL
