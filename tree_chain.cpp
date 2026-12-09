#include <iostream>
#include <vector>
#include <utility>
using namespace std;

typedef long long ll;

const int N = 100005;

int n, q, root;
ll a[N];          // 原始点权
vector<int> g[N];

// 树剖预处理
int fa[N], dep[N], sz[N], son[N];   // 父亲、深度、子树大小、重儿子
int top[N], dfn[N], rnk[N], tim;    // 链顶、dfs序、dfn反映射、时间戳

// 线段树
ll seg[N << 2], tag[N << 2];

void push_up(int p) { seg[p] = seg[p<<1] + seg[p<<1|1]; }

void build(int p, int l, int r) {
    if (l == r) { seg[p] = a[rnk[l]]; return; }
    int mid = (l + r) >> 1;
    build(p<<1, l, mid);
    build(p<<1|1, mid+1, r);
    push_up(p);
}

void add_tag(int p, int l, int r, ll v) {
    seg[p] += v * (r - l + 1);
    tag[p] += v;
}

void push_down(int p, int l, int r) {
    if (!tag[p]) return;
    int mid = (l + r) >> 1;
    add_tag(p<<1, l, mid, tag[p]);
    add_tag(p<<1|1, mid+1, r, tag[p]);
    tag[p] = 0;
}

void update(int p, int l, int r, int ql, int qr, ll v) {
    if (ql <= l && r <= qr) { add_tag(p, l, r, v); return; }
    push_down(p, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) update(p<<1, l, mid, ql, qr, v);
    if (qr > mid)  update(p<<1|1, mid+1, r, ql, qr, v);
    push_up(p);
}

ll query(int p, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return seg[p];
    push_down(p, l, r);
    int mid = (l + r) >> 1;
    ll res = 0;
    if (ql <= mid) res += query(p<<1, l, mid, ql, qr);
    if (qr > mid)  res += query(p<<1|1, mid+1, r, ql, qr);
    return res;
}

// ====== 树剖核心 ======
void dfs1(int u, int f, int d) {
    fa[u] = f; dep[u] = d; sz[u] = 1; son[u] = 0;
    for (int v : g[u]) {
        if (v == f) continue;
        dfs1(v, u, d + 1);
        sz[u] += sz[v];
        if (sz[v] > sz[son[u]]) son[u] = v;
    }
}

void dfs2(int u, int tp) {
    top[u] = tp;
    dfn[u] = ++tim;
    rnk[tim] = u;
    if (!son[u]) return;
    dfs2(son[u], tp);           // 先走重儿子，保证重链连续
    for (int v : g[u]) {
        if (v == fa[u] || v == son[u]) continue;
        dfs2(v, v);             // 轻儿子新开一条链
    }
}

// 路径修改：u->v 路径上所有点权 +val
void path_update(int u, int v, ll val) {
    while (top[u] != top[v]) {
        if (dep[top[u]] < dep[top[v]]) swap(u, v);
        update(1, 1, n, dfn[top[u]], dfn[u], val);
        u = fa[top[u]];
    }
    if (dep[u] > dep[v]) swap(u, v);
    update(1, 1, n, dfn[u], dfn[v], val);
}

// 路径查询：u->v 路径点权和
ll path_query(int u, int v) {
    ll res = 0;
    while (top[u] != top[v]) {
        if (dep[top[u]] < dep[top[v]]) swap(u, v);
        res += query(1, 1, n, dfn[top[u]], dfn[u]);
        u = fa[top[u]];
    }
    if (dep[u] > dep[v]) swap(u, v);
    res += query(1, 1, n, dfn[u], dfn[v]);
    return res;
}

// 子树修改/查询（DFS序上连续区间）
void subtree_update(int u, ll val) {
    update(1, 1, n, dfn[u], dfn[u] + sz[u] - 1, val);
}
ll subtree_query(int u) {
    return query(1, 1, n, dfn[u], dfn[u] + sz[u] - 1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q >> root;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i < n; i++) {
        int u, v; cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    
    dfs1(root, 0, 1);
    dfs2(root, root);
    build(1, 1, n);

    while (q--) {
        int op, u, v;
        ll k;
        cin >> op;
        if (op == 1) {       // 路径加
            cin >> u >> v >> k;
            path_update(u, v, k);
        } else if (op == 2) { // 路径求和
            cin >> u >> v;
            cout << path_query(u, v) << "\n";
        } else if (op == 3) { // 子树加
            cin >> u >> k;
            subtree_update(u, k);
        } else {              // 子树求和
            cin >> u;
            cout << subtree_query(u) << "\n";
        }
    }
    return 0;
}