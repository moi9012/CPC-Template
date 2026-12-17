#include <bits/stdc++.h>
#include <CPCL/DS/SegmentTree.hpp>
using namespace std;
int main(int argc,char**argv){
#ifdef CPCL_FILE_IO
 if(argc!=2)return 2; string name=argv[1];
 if(freopen((name+".in").c_str(),"r",stdin)==nullptr)return 2;
 if(freopen((name+".out").c_str(),"w",stdout)==nullptr)return 2;
#endif
 ios::sync_with_stdio(false);cin.tie(nullptr);
 int n,q;if(!(cin>>n>>q))return 0;vector<long long>a(n);for(auto&x:a)cin>>x;
 CPCL::SegmentTree<long long> st(a);
 while(q--){int t,x;long long y;cin>>t>>x>>y;if(t==1)st.set(x-1,y);else cout<<st.query(x-1,(int)y)<<'\n';}
}