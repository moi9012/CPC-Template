#include <bits/stdc++.h>
using namespace std;
struct SegTree{
 int n;vector<long long>t;explicit SegTree(const vector<long long>&a){n=1;while(n<(int)a.size())n<<=1;t.assign(2*n,LLONG_MIN);for(int i=0;i<(int)a.size();++i)t[n+i]=a[i];for(int i=n-1;i;--i)t[i]=max(t[i<<1],t[i<<1|1]);}
 void set_value(int p,long long x){for(t[p+=n]=x;p>1;p>>=1)t[p>>1]=max(t[p],t[p^1]);}
 long long query(int l,int r)const{long long ans=LLONG_MIN;for(l+=n,r+=n;l<r;l>>=1,r>>=1){if(l&1)ans=max(ans,t[l++]);if(r&1)ans=max(ans,t[--r]);}return ans;}
};
int main(int argc,char**argv){
#ifdef CPCL_FILE_IO
 if(argc!=2)return 2;string name=argv[1];if(!freopen((name+".in").c_str(),"r",stdin))return 2;if(!freopen((name+".out").c_str(),"w",stdout))return 2;
#endif
 ios::sync_with_stdio(false);cin.tie(nullptr);
 int T;if(!(cin>>T))return 0;while(T--){int n,q;cin>>n>>q;vector<long long>a(n);for(auto&x:a)cin>>x;vector<vector<int>>g(n);for(int i=1;i<n;++i){int u,v;cin>>u>>v;--u;--v;g[u].push_back(v);g[v].push_back(u);}
 vector<int>par(n,-1),dep(n),sz(n,1),heavy(n,-1),head(n),pos(n),at(n),ord{0};par[0]=0;
 for(int i=0;i<(int)ord.size();++i){int u=ord[i];for(int v:g[u])if(v!=par[u])par[v]=u,dep[v]=dep[u]+1,ord.push_back(v);}
 for(int i=n-1;i>=0;--i){int u=ord[i],best=0;for(int v:g[u])if(par[v]==u){sz[u]+=sz[v];if(sz[v]>best)best=sz[v],heavy[u]=v;}}
 int timer=0;vector<pair<int,int>>tasks{{0,0}};while(!tasks.empty()){auto [s,h]=tasks.back();tasks.pop_back();for(int u=s;u!=-1;u=heavy[u]){head[u]=h;pos[u]=timer;at[timer++]=u;vector<int>light;for(int v:g[u])if(par[v]==u&&v!=heavy[u])light.push_back(v);for(int i=(int)light.size()-1;i>=0;--i)tasks.push_back({light[i],light[i]});}}
 vector<long long>b(n);for(int u=0;u<n;++u)b[pos[u]]=a[u];SegTree seg(b);
 while(q--){int type,u,v;cin>>type>>u>>v;--u;if(type==1){a[u]=v;seg.set_value(pos[u],v);}else{--v;long long ans=LLONG_MIN;while(head[u]!=head[v]){if(dep[head[u]]<dep[head[v]])swap(u,v);ans=max(ans,seg.query(pos[head[u]],pos[u]+1));u=par[head[u]];}if(dep[u]>dep[v])swap(u,v);ans=max(ans,seg.query(pos[u],pos[v]+1));cout<<ans<<'\n';}}
 }
}
