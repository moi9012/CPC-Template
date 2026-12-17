#include <bits/stdc++.h>
using namespace std;
struct SegTree{
 int n=1; vector<long long>t;
 explicit SegTree(const vector<long long>&a){while(n<(int)a.size())n<<=1;t.assign(2*n,LLONG_MAX);for(int i=0;i<(int)a.size();++i)t[n+i]=a[i];for(int i=n-1;i;--i)t[i]=min(t[i<<1],t[i<<1|1]);}
 void set_value(int p,long long x){p+=n;t[p]=x;while(p>>=1)t[p]=min(t[p<<1],t[p<<1|1]);}
 long long query(int l,int r)const{long long z=LLONG_MAX;for(l+=n,r+=n;l<r;l>>=1,r>>=1){if(l&1)z=min(z,t[l++]);if(r&1)z=min(z,t[--r]);}return z;}
};
int main(int argc,char**argv){
#ifdef CPCL_FILE_IO
 if(argc!=2)return 2;string name=argv[1];
 if(freopen((name+".in").c_str(),"r",stdin)==nullptr)return 2;
 if(freopen((name+".out").c_str(),"w",stdout)==nullptr)return 2;
#endif
 ios::sync_with_stdio(false);cin.tie(nullptr);int n,q;if(!(cin>>n>>q))return 0;vector<long long>a(n);for(auto&x:a)cin>>x;SegTree st(a);
 while(q--){int t,x;long long y;cin>>t>>x>>y;if(t==1)st.set_value(x-1,y);else cout<<st.query(x-1,(int)y)<<'\n';}
}