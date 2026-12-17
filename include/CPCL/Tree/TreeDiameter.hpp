#pragma once

#include <algorithm>
#include <cassert>
#include <queue>
#include <utility>
#include <vector>

namespace CPCL {

// Diameter of an unweighted tree.
// Vertices are 0-indexed. Call build() after adding all n-1 edges.
// build: O(n); length / endpoints / path: O(1) / O(n) / O(n).
class TreeDiameter {
 public:
  explicit TreeDiameter(int n) : graph_(n), built_(false), length_(0),
                                  endpoint_a_(0), endpoint_b_(0) {
    assert(n > 0);
  }

  int size() const { return static_cast<int>(graph_.size()); }

  void add_edge(int u, int v) {
    assert(!built_);
    assert(0 <= u && u < size());
    assert(0 <= v && v < size());
    assert(u != v);
    graph_[u].push_back(v);
    graph_[v].push_back(u);
  }

  void build() {
    const auto first = farthest(0, false);
    endpoint_a_ = first.first;
    const auto second = farthest(endpoint_a_, true);
    endpoint_b_ = second.first;
    length_ = second.second[endpoint_b_];

    path_.clear();
    for (int v = endpoint_b_; v != -1; v = second_parent_[v]) {
      path_.push_back(v);
      if (v == endpoint_a_) break;
    }
    assert(!path_.empty() && path_.back() == endpoint_a_);
    // The stored path is ordered from endpoint_a_ to endpoint_b_.
    std::reverse(path_.begin(), path_.end());
    built_ = true;
  }

  int length() const {
    check_built();
    return length_;
  }

  std::pair<int, int> endpoints() const {
    check_built();
    return {endpoint_a_, endpoint_b_};
  }

  const std::vector<int>& path() const {
    check_built();
    return path_;
  }

 private:
  // Returns {farthest vertex, distances}; optionally records its BFS parents.
  std::pair<int, std::vector<int>> farthest(int source, bool save_parent) {
    std::vector<int> dist(size(), -1);
    std::vector<int> parent(size(), -1);
    std::queue<int> que;
    que.push(source);
    dist[source] = 0;

    int best = source;
    while (!que.empty()) {
      const int u = que.front();
      que.pop();
      if (dist[u] > dist[best]) best = u;
      for (int v : graph_[u]) {
        if (dist[v] != -1) continue;
        dist[v] = dist[u] + 1;
        parent[v] = u;
        que.push(v);
      }
    }
    if (save_parent) second_parent_ = std::move(parent);
    return {best, std::move(dist)};
  }

  void check_built() const { assert(built_); }

  std::vector<std::vector<int>> graph_;
  std::vector<int> second_parent_;
  std::vector<int> path_;
  bool built_;
  int length_;
  int endpoint_a_, endpoint_b_;
};

}  // namespace CPCL
