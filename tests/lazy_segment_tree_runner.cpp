#include <bits/stdc++.h>
#include <CPCL/DS/LazySegmentTree.hpp>
using namespace std;
int main(int argc,char** argv){
#ifdef CPCL_FILE_IO
 if(argc!=2)return 2; string name=argv[1];
 if(freopen((name+".in").c_str(),"r",stdin)==nullptr)return 2;
 if(freopen((name+".out").c_str(),"w",stdout)==nullptr)return 2;
#endif
 ios::sync_with_stdio(false); cin.tie(nullptr);
 int T; if(!(cin>>T))return 0;
 while(T--){
  int n,q; cin>>n>>q; vector<long long>a(n); for(auto&x:a)cin>>x;
  CPCL::LazySegmentTree st(a);
  while(q--){int type,l,r;cin>>type>>l>>r;
   if(type==1){long long d;cin>>d;st.range_add(l-1,r,d);}
   else cout<<st.range_sum(l-1,r)<<'\n';
  }
 }
}