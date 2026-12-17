#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

namespace CPCL {

// Heavy-light decomposition of an unweighted tree.
// Vertices are 0-indexed. Each subtree maps to [pos(u), pos(u)+subtree_size(u)).
// path_segments(u,v) returns disjoint intervals in u-to-v traversal order;
// reversed=true means traverse the interval from right to left.
// Build: O(n); LCA: O(log n); path decomposition: O(log n) segments; space: O(n).
class HeavyLightDecomposition {
 public:
  struct PathSegment {
    int l, r;
    bool reversed;
  };

  explicit HeavyLightDecomposition(int n)
      : graph_(n), parent_(n,-1), depth_(n,0), size_(n,0), heavy_(n,-1),
        head_(n,-1), pos_(n,-1), vertex_at_(n,-1), built_(false) {
    assert(n > 0);
  }

  int size() const { return static_cast<int>(graph_.size()); }

  void add_edge(int u, int v) {
    assert(!built_);
    check_index(u); check_index(v); assert(u != v);
    graph_[u].push_back(v); graph_[v].push_back(u);
  }

  void build(int root = 0) {
    check_index(root);
    parent_.assign(size(),-1); depth_.assign(size(),0);
    size_.assign(size(),1); heavy_.assign(size(),-1);
    head_.assign(size(),-1); pos_.assign(size(),-1);
    vertex_at_.assign(size(),-1);

    std::vector<int> order;
    order.reserve(size());
    order.push_back(root);
    parent_[root] = root;
    for (int i=0; i<static_cast<int>(order.size()); ++i) {
      int u=order[i];
      for (int v:graph_[u]) if(v!=parent_[u]) {
        assert(parent_[v]==-1);
        parent_[v]=u;
        depth_[v]=depth_[u]+1;
        order.push_back(v);
      }
    }
    assert(static_cast<int>(order.size())==size());

    for (int i=static_cast<int>(order.size())-1; i>=0; --i) {
      int u=order[i], best=0;
      for(int v:graph_[u]) if(parent_[v]==u) {
        size_[u]+=size_[v];
        if(size_[v]>best) best=size_[v],heavy_[u]=v;
      }
    }

    // Process heavy chains. Light subtrees are stacked so that a deeper
    // chain vertex's light subtrees are visited before those of its ancestors.
    int timer=0;
    std::vector<std::pair<int,int>> tasks{{root,root}};
    while(!tasks.empty()) {
      auto [start,chain_head]=tasks.back(); tasks.pop_back();
      for(int u=start;u!=-1;u=heavy_[u]) {
        head_[u]=chain_head;
        pos_[u]=timer;
        vertex_at_[timer++]=u;
        std::vector<int> light;
        for(int v:graph_[u]) if(parent_[v]==u && v!=heavy_[u]) light.push_back(v);
        for(int i=static_cast<int>(light.size())-1;i>=0;--i)
          tasks.push_back({light[i],light[i]});
      }
    }
    assert(timer==size());
    built_=true;
  }

  int parent(int u) const { check_vertex(u); return parent_[u]; }
  int depth(int u) const { check_vertex(u); return depth_[u]; }
  int subtree_size(int u) const { check_vertex(u); return size_[u]; }
  int head(int u) const { check_vertex(u); return head_[u]; }
  int pos(int u) const { check_vertex(u); return pos_[u]; }
  int vertex_at(int p) const {
    check_built(); assert(0<=p && p<size()); return vertex_at_[p];
  }
  std::pair<int,int> subtree_range(int u) const {
    check_vertex(u); return {pos_[u],pos_[u]+size_[u]};
  }

  int lca(int u,int v) const {
    check_vertex(u); check_vertex(v);
    while(head_[u]!=head_[v]) {
      if(depth_[head_[u]]>depth_[head_[v]]) u=parent_[head_[u]];
      else v=parent_[head_[v]];
    }
    return depth_[u]<depth_[v]?u:v;
  }

  int distance(int u,int v) const {
    int p=lca(u,v);
    return depth_[u]+depth_[v]-2*depth_[p];
  }

  std::vector<PathSegment> path_segments(int u,int v,bool edge_values=false) const {
    check_vertex(u); check_vertex(v);
    std::vector<PathSegment> left,right;
    while(head_[u]!=head_[v]) {
      if(depth_[head_[u]]>=depth_[head_[v]]) {
        left.push_back({pos_[head_[u]],pos_[u]+1,true});
        u=parent_[head_[u]];
      } else {
        right.push_back({pos_[head_[v]],pos_[v]+1,false});
        v=parent_[head_[v]];
      }
    }
    if(depth_[u]>=depth_[v]) {
      int l=pos_[v]+(edge_values?1:0);
      if(l<pos_[u]+1) left.push_back({l,pos_[u]+1,true});
    } else {
      int l=pos_[u]+(edge_values?1:0);
      if(l<pos_[v]+1) right.push_back({l,pos_[v]+1,false});
    }
    for(auto it=right.rbegin();it!=right.rend();++it) left.push_back(*it);
    return left;
  }

 private:
  void check_index(int u) const { assert(0<=u && u<size()); }
  void check_built() const { assert(built_); }
  void check_vertex(int u) const { check_built(); check_index(u); }

  std::vector<std::vector<int>> graph_;
  std::vector<int> parent_,depth_,size_,heavy_,head_,pos_,vertex_at_;
  bool built_;
};

}  // namespace CPCL
