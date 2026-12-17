#include <algorithm>
#include <cassert>
#include <queue>
#include <random>
#include <utility>
#include <vector>
#include <CPCL/Tree/HeavyLightDecomposition.hpp>

static void check_tree(int n,const std::vector<std::pair<int,int>>& edges,int root) {
  CPCL::HeavyLightDecomposition hld(n);
  std::vector<std::vector<int>> g(n);
  for(auto [u,v]:edges){hld.add_edge(u,v);g[u].push_back(v);g[v].push_back(u);}
  hld.build(root);
  std::vector<int> par(n,-1),dep(n),order{root};par[root]=root;
  for(int i=0;i<(int)order.size();++i){int u=order[i];for(int v:g[u])if(v!=par[u]){par[v]=u;dep[v]=dep[u]+1;order.push_back(v);}}
  std::vector<int> position(n,-1);
  for(int p=0;p<n;++p){int u=hld.vertex_at(p);assert(position[u]==-1);position[u]=p;assert(hld.pos(u)==p);assert(hld.parent(u)==par[u]);assert(hld.depth(u)==dep[u]);}
  for(int u=0;u<n;++u){
    int cnt=0;
    for(int v=0;v<n;++v){int x=v;while(x!=root&&x!=u)x=par[x];if(x==u)++cnt;}
    auto [l,r]=hld.subtree_range(u);assert(r-l==cnt);assert(hld.subtree_size(u)==cnt);
    for(int p=l;p<r;++p){int v=hld.vertex_at(p),x=v;while(x!=root&&x!=u)x=par[x];assert(x==u);}
  }
  for(int s=0;s<n;++s)for(int t=0;t<n;++t){
    std::vector<int> prev(n,-1);std::queue<int> q;q.push(s);prev[s]=s;
    while(!q.empty()){int u=q.front();q.pop();for(int v:g[u])if(prev[v]==-1){prev[v]=u;q.push(v);}}
    std::vector<int> expected;for(int x=t;;x=prev[x]){expected.push_back(x);if(x==s)break;}std::reverse(expected.begin(),expected.end());
    std::vector<int> actual;
    for(auto seg:hld.path_segments(s,t)){
      if(seg.reversed)for(int p=seg.r-1;p>=seg.l;--p)actual.push_back(hld.vertex_at(p));
      else for(int p=seg.l;p<seg.r;++p)actual.push_back(hld.vertex_at(p));
    }
    assert(actual==expected);
    assert(hld.distance(s,t)==(int)expected.size()-1);
    assert(hld.lca(s,t)==([&](){int a=s,b=t;while(dep[a]>dep[b])a=par[a];while(dep[b]>dep[a])b=par[b];while(a!=b)a=par[a],b=par[b];return a;})());
    auto edge_segs=hld.path_segments(s,t,true);std::vector<int> edge_nodes;
    for(auto seg:edge_segs){if(seg.reversed)for(int p=seg.r-1;p>=seg.l;--p)edge_nodes.push_back(hld.vertex_at(p));else for(int p=seg.l;p<seg.r;++p)edge_nodes.push_back(hld.vertex_at(p));}
    std::vector<int> expected_edges;
    for(int i=1;i<(int)expected.size();++i) {
      int a=expected[i-1],b=expected[i];
      expected_edges.push_back(dep[a]>dep[b]?a:b);
    }
    assert(edge_nodes==expected_edges);
  }
}
int main(){
  check_tree(1,{},0);check_tree(2,{{0,1}},0);
  check_tree(9,{{0,1},{0,2},{1,3},{1,4},{2,5},{5,6},{5,7},{7,8}},0);
  std::mt19937 rng(0xA11CE2026);
  for(int t=0;t<150;++t){int n=1+rng()%45;std::vector<std::pair<int,int>> e;for(int v=1;v<n;++v)e.push_back({int(rng()%v),v});check_tree(n,e,int(rng()%n));}
  const int n=100000;CPCL::HeavyLightDecomposition chain(n);for(int v=1;v<n;++v)chain.add_edge(v-1,v);chain.build();assert(chain.distance(0,n-1)==n-1);assert(chain.subtree_size(0)==n);
}
