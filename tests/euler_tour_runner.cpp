#include <cstdio>
#include <iostream>
#include <string>
#include <vector>
#include <CPCL/Tree/EulerTour.hpp>
#include <CPCL/DS/BIT.hpp>
int main(int argc,char** argv){
#ifdef CPCL_FILE_IO
 if(argc!=2)return 2;std::string name=argv[1];if(!std::freopen((name+".in").c_str(),"r",stdin))return 2;if(!std::freopen((name+".out").c_str(),"w",stdout))return 2;
#endif
 std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
 int T;if(!(std::cin>>T))return 0;while(T--){int n,q;std::cin>>n>>q;std::vector<long long>a(n);for(auto&x:a)std::cin>>x;
 CPCL::EulerTour tour(n);for(int i=1;i<n;++i){int u,v;std::cin>>u>>v;tour.add_edge(u-1,v-1);}tour.build();
 CPCL::BIT<> bit(n);for(int u=0;u<n;++u)bit.add(tour.tin(u) + 1,a[u]);
 while(q--){int type,s;std::cin>>type>>s;--s;if(type==1){long long x;std::cin>>x;bit.add(tour.tin(s) + 1,x-a[s]);a[s]=x;}else{auto [l,r]=tour.subtree_range(s);std::cout<<bit.query(l + 1,r)<<'\n';}}}
}
