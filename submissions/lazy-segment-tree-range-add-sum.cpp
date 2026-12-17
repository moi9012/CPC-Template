#include <bits/stdc++.h>
#include <CPCL/DS/LazySegmentTree.hpp>
using namespace std;
int main(){
 ios::sync_with_stdio(false); cin.tie(nullptr);
 int T; cin>>T;
 while(T--){
  int n,q; cin>>n>>q; vector<long long>a(n); for(auto&x:a)cin>>x;
  CPCL::LazySegmentTree st(a);
  while(q--){int type,l,r;cin>>type>>l>>r;
   if(type==1){long long d;cin>>d;st.range_add(l-1,r,d);}
   else cout<<st.range_sum(l-1,r)<<'\n';
  }
 }
}