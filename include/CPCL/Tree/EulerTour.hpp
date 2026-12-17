#pragma once
#include <cassert>
#include <utility>
#include <vector>
namespace CPCL {
// DFS preorder flattening of an unweighted tree. Subtrees are half-open [tin, tout).
// Vertices are 0-indexed. build: O(n); vertex queries: O(1); space: O(n).
class EulerTour {
 public:
  explicit EulerTour(int n) : graph_(n), tin_(n,-1), tout_(n,-1),
      parent_(n,-1), depth_(n,0), subtree_size_(n,0), built_(false) { assert(n>0); }
  int size() const { return static_cast<int>(graph_.size()); }
  void add_edge(int u,int v) {
    assert(!built_); check_index(u); check_index(v); assert(u!=v);
    graph_[u].push_back(v); graph_[v].push_back(u);
  }
  // Iterative DFS; adjacency insertion order determines sibling order.
  void build(int root=0) {
    check_index(root);
    tin_.assign(size(),-1); tout_.assign(size(),-1); parent_.assign(size(),-1);
    depth_.assign(size(),0); subtree_size_.assign(size(),0);
    order_.clear(); order_.reserve(size());
    struct Frame { int u,p; bool exit; };
    std::vector<Frame> st{{root,root,false}};
    while(!st.empty()) {
      auto f=st.back(); st.pop_back(); int u=f.u;
      if(f.exit) { tout_[u]=static_cast<int>(order_.size()); subtree_size_[u]=tout_[u]-tin_[u]; continue; }
      assert(tin_[u]==-1);
      parent_[u]=f.p; tin_[u]=static_cast<int>(order_.size()); order_.push_back(u);
      st.push_back({u,f.p,true});
      for(int i=static_cast<int>(graph_[u].size())-1;i>=0;--i) {
        int v=graph_[u][i]; if(v==f.p) continue;
        assert(tin_[v]==-1); depth_[v]=depth_[u]+1; st.push_back({v,u,false});
      }
    }
    assert(static_cast<int>(order_.size())==size());
    built_=true;
  }
  int tin(int u) const { check_vertex(u); return tin_[u]; }
  int tout(int u) const { check_vertex(u); return tout_[u]; }
  int parent(int u) const { check_vertex(u); return parent_[u]; }
  int depth(int u) const { check_vertex(u); return depth_[u]; }
  int subtree_size(int u) const { check_vertex(u); return subtree_size_[u]; }
  std::pair<int,int> subtree_range(int u) const { check_vertex(u); return {tin_[u],tout_[u]}; }
  bool is_ancestor(int u,int v) const {
    check_vertex(u); check_vertex(v);
    return tin_[u]<=tin_[v] && tout_[v]<=tout_[u];
  }
  int vertex_at(int p) const { check_built(); assert(0<=p && p<size()); return order_[p]; }
  const std::vector<int>& order() const { check_built(); return order_; }
 private:
  void check_index(int u) const { assert(0<=u && u<size()); }
  void check_built() const { assert(built_); }
  void check_vertex(int u) const { check_built(); check_index(u); }
  std::vector<std::vector<int>> graph_;
  std::vector<int> tin_,tout_,parent_,depth_,subtree_size_,order_;
  bool built_;
};
} // namespace CPCL
