#include <cassert>
#include <random>
#include <utility>
#include <vector>
#include <CPCL/Tree/EulerTour.hpp>
static void check_tree(int n,const std::vector<std::pair<int,int>>& edges,int root) {
  CPCL::EulerTour tour(n); std::vector<std::vector<int>> g(n);
  for(auto [u,v]:edges){tour.add_edge(u,v);g[u].push_back(v);g[v].push_back(u);}
  tour.build(root);
  std::vector<int> pos(n,-1),par(n,-1),dep(n,0),ord{root}; par[root]=root;
  for(int i=0;i<(int)ord.size();++i){int u=ord[i];for(int v:g[u])if(v!=par[u]){par[v]=u;dep[v]=dep[u]+1;ord.push_back(v);}}
  for(int i=0;i<n;++i){int u=tour.vertex_at(i);assert(pos[u]==-1);pos[u]=i;assert(tour.tin(u)==i);assert(tour.parent(u)==par[u]);assert(tour.depth(u)==dep[u]);}
  for(int u=0;u<n;++u){
    int expected=0;
    for(int v=0;v<n;++v){bool anc=false;for(int x=v;;x=par[x]){if(x==u)anc=true;if(x==root)break;}assert(tour.is_ancestor(u,v)==anc);expected+=anc;}
    auto [l,r]=tour.subtree_range(u);assert(l==tour.tin(u)&&r==tour.tout(u));assert(r-l==expected);assert(tour.subtree_size(u)==expected);
    for(int p=l;p<r;++p)assert(tour.is_ancestor(u,tour.vertex_at(p)));
  }
}
int main(){
  check_tree(1,{},0); check_tree(2,{{0,1}},0);
  check_tree(7,{{0,1},{1,2},{1,3},{0,4},{4,5},{4,6}},0);
  check_tree(7,{{0,1},{1,2},{1,3},{0,4},{4,5},{4,6}},3);
  std::mt19937 rng(0xE0170A26);
  for(int t=0;t<200;++t){int n=1+rng()%50;std::vector<std::pair<int,int>> e;for(int v=1;v<n;++v)e.push_back({int(rng()%v),v});check_tree(n,e,int(rng()%n));}
  const int n=100000;CPCL::EulerTour chain(n);for(int v=1;v<n;++v)chain.add_edge(v-1,v);chain.build();
  assert(chain.subtree_size(0)==n);assert(chain.subtree_size(n-1)==1);assert(chain.depth(n-1)==n-1);
}
