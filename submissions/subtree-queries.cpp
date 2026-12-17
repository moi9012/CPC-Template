#include <bits/stdc++.h>
using namespace std;
struct Fenwick{
 int n;vector<long long>b;explicit Fenwick(int n):n(n),b(n+1){}
 void add(int p,long long x){for(++p;p<=n;p+=p&-p)b[p]+=x;}
 long long sum(int r)const{long long x=0;for(;r;r-=r&-r)x+=b[r];return x;}
 long long range_sum(int l,int r)const{return sum(r)-sum(l);}
};
int main(int argc,char**argv){
#ifdef CPCL_FILE_IO
 if(argc!=2)return 2;string name=argv[1];if(!freopen((name+".in").c_str(),"r",stdin))return 2;if(!freopen((name+".out").c_str(),"w",stdout))return 2;
#endif
 ios::sync_with_stdio(false);cin.tie(nullptr);
 int T;if(!(cin>>T))return 0;while(T--){int n,q;cin>>n>>q;vector<long long>a(n);for(auto&x:a)cin>>x;
 vector<vector<int>>g(n);for(int i=1;i<n;++i){int u,v;cin>>u>>v;--u;--v;g[u].push_back(v);g[v].push_back(u);}
 vector<int>tin(n),tout(n),ord;ord.reserve(n);struct F{int u,p;bool out;};vector<F>st{{0,0,false}};
 while(!st.empty()){auto [u,p,out]=st.back();st.pop_back();if(out){tout[u]=ord.size();continue;}tin[u]=ord.size();ord.push_back(u);st.push_back({u,p,true});for(int i=(int)g[u].size()-1;i>=0;--i){int v=g[u][i];if(v!=p)st.push_back({v,u,false});}}
 Fenwick bit(n);for(int u=0;u<n;++u)bit.add(tin[u],a[u]);
 while(q--){int type,s;cin>>type>>s;--s;if(type==1){long long x;cin>>x;bit.add(tin[s],x-a[s]);a[s]=x;}else cout<<bit.range_sum(tin[s],tout[s])<<'\n';}}
}
