#include <cstdio>
#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include <CPCL/Tree/HeavyLightDecomposition.hpp>
#include <CPCL/DS/SegmentTree.hpp>
int main(int argc,char**argv){
#ifdef CPCL_FILE_IO
 if(argc!=2)return 2;std::string name=argv[1];if(!std::freopen((name+".in").c_str(),"r",stdin))return 2;if(!std::freopen((name+".out").c_str(),"w",stdout))return 2;
#endif
 std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
 int T;if(!(std::cin>>T))return 0;while(T--){int n,q;std::cin>>n>>q;std::vector<long long>a(n);for(auto&x:a)std::cin>>x;
 CPCL::HeavyLightDecomposition hld(n);for(int i=1;i<n;++i){int u,v;std::cin>>u>>v;hld.add_edge(u-1,v-1);}hld.build();
 std::vector<long long> base(n);for(int u=0;u<n;++u)base[hld.pos(u)]=a[u];
 CPCL::SegmentTree<long long> seg(base,std::numeric_limits<long long>::lowest(),[](const long long&x,const long long&y){return std::max(x,y);});
 while(q--){int type,u,v;std::cin>>type>>u>>v;--u;if(type==1)seg.set(hld.pos(u),v);else{--v;long long ans=std::numeric_limits<long long>::lowest();for(auto part:hld.path_segments(u,v))ans=std::max(ans,seg.query(part.l,part.r));std::cout<<ans<<'\n';}}
 }
}
