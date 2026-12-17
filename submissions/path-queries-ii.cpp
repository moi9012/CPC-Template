#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct LazySegmentTree {
  int n;
  vector<ll> seg, tag;

  explicit LazySegmentTree(const vector<ll>& a)
      : n(static_cast<int>(a.size())), seg(4 * n), tag(4 * n) {
    build(1, 0, n, a);
  }

  void build(int p, int l, int r, const vector<ll>& a) {
    if (r - l == 1) {
      seg[p] = a[l];
      return;
    }
    int mid = (l + r) >> 1;
    build(p << 1, l, mid, a);
    build(p << 1 | 1, mid, r, a);
    pull(p);
  }

  void pull(int p) {
    seg[p] = seg[p << 1] + seg[p << 1 | 1];
  }

  void apply(int p, int len, ll v) {
    seg[p] += v * len;
    tag[p] += v;
  }

  void push(int p, int l, int r) {
    if (tag[p] == 0 || r - l == 1) return;
    int mid = (l + r) >> 1;
    apply(p << 1, mid - l, tag[p]);
    apply(p << 1 | 1, r - mid, tag[p]);
    tag[p] = 0;
  }

  void update(int p, int l, int r, int ql, int qr, ll v) {
    if (qr <= l || r <= ql) return;
    if (ql <= l && r <= qr) {
      apply(p, r - l, v);
      return;
    }
    push(p, l, r);
    int mid = (l + r) >> 1;
    update(p << 1, l, mid, ql, qr, v);
    update(p << 1 | 1, mid, r, ql, qr, v);
    pull(p);
  }

  ll query(int p, int l, int r, int ql, int qr) {
    if (qr <= l || r <= ql) return 0;
    if (ql <= l && r <= qr) return seg[p];
    push(p, l, r);
    int mid = (l + r) >> 1;
    return query(p << 1, l, mid, ql, qr) +
           query(p << 1 | 1, mid, r, ql, qr);
  }

  void range_add(int l, int r, ll v) {
    if (l < r) update(1, 0, n, l, r, v);
  }

  ll range_sum(int l, int r) {
    return l < r ? query(1, 0, n, l, r) : 0;
  }
};

struct HeavyLightDecomposition {
  int n, tim;
  vector<vector<int>> g;
  vector<int> fa, dep, sz, son, top, dfn, rnk;
  unique_ptr<LazySegmentTree> seg;

  explicit HeavyLightDecomposition(int n)
      : n(n), tim(0), g(n), fa(n, -1), dep(n), sz(n, 1),
        son(n, -1), top(n), dfn(n), rnk(n) {}

  void add_edge(int u, int v) {
    g[u].push_back(v);
    g[v].push_back(u);
  }

  void dfs1(int root) {
    vector<int> order{root};
    fa[root] = root;
    for (int i = 0; i < static_cast<int>(order.size()); ++i) {
      int u = order[i];
      for (int v : g[u]) {
        if (v == fa[u]) continue;
        fa[v] = u;
        dep[v] = dep[u] + 1;
        order.push_back(v);
      }
    }
    for (int i = n - 1; i >= 0; --i) {
      int u = order[i], best = 0;
      for (int v : g[u]) {
        if (fa[v] != u) continue;
        sz[u] += sz[v];
        if (sz[v] > best) best = sz[v], son[u] = v;
      }
    }
  }

  void dfs2(int root) {
    vector<pair<int, int>> st{{root, root}};
    while (!st.empty()) {
      auto [u, tp] = st.back();
      st.pop_back();
      top[u] = tp;
      dfn[u] = tim;
      rnk[tim++] = u;
      for (int i = static_cast<int>(g[u].size()) - 1; i >= 0; --i) {
        int v = g[u][i];
        if (fa[v] == u && v != son[u]) st.push_back({v, v});
      }
      if (son[u] != -1) st.push_back({son[u], tp});
    }
  }

  void build(const vector<ll>& a, int root) {
    dfs1(root);
    dfs2(root);
    vector<ll> base(n);
    for (int u = 0; u < n; ++u) base[dfn[u]] = a[u];
    seg = make_unique<LazySegmentTree>(base);
  }

  void path_update(int u, int v, ll k) {
    while (top[u] != top[v]) {
      if (dep[top[u]] < dep[top[v]]) swap(u, v);
      seg->range_add(dfn[top[u]], dfn[u] + 1, k);
      u = fa[top[u]];
    }
    if (dep[u] > dep[v]) swap(u, v);
    seg->range_add(dfn[u], dfn[v] + 1, k);
  }

  ll path_query(int u, int v) {
    ll ans = 0;
    while (top[u] != top[v]) {
      if (dep[top[u]] < dep[top[v]]) swap(u, v);
      ans += seg->range_sum(dfn[top[u]], dfn[u] + 1);
      u = fa[top[u]];
    }
    if (dep[u] > dep[v]) swap(u, v);
    return ans + seg->range_sum(dfn[u], dfn[v] + 1);
  }

  void subtree_update(int u, ll k) {
    seg->range_add(dfn[u], dfn[u] + sz[u], k);
  }

  ll subtree_query(int u) {
    return seg->range_sum(dfn[u], dfn[u] + sz[u]);
  }
};

int main(int argc, char** argv) {
#ifdef CPCL_FILE_IO
  if (argc != 2) return 2;
  string name = argv[1];
  if (!freopen((name + ".in").c_str(), "r", stdin)) return 2;
  if (!freopen((name + ".out").c_str(), "w", stdout)) return 2;
#endif
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int T;
  if (!(cin >> T)) return 0;
  while (T--) {
    int n, q, root;
    cin >> n >> q >> root;
    vector<ll> a(n);
    for (ll& x : a) cin >> x;

    HeavyLightDecomposition hld(n);
    for (int i = 1; i < n; ++i) {
      int u, v;
      cin >> u >> v;
      hld.add_edge(u - 1, v - 1);
    }
    hld.build(a, root - 1);

    while (q--) {
      int op, u, v;
      ll k;
      cin >> op;
      if (op == 1) {
        cin >> u >> v >> k;
        hld.path_update(u - 1, v - 1, k);
      } else if (op == 2) {
        cin >> u >> v;
        cout << hld.path_query(u - 1, v - 1) << '\n';
      } else if (op == 3) {
        cin >> u >> k;
        hld.subtree_update(u - 1, k);
      } else {
        cin >> u;
        cout << hld.subtree_query(u - 1) << '\n';
      }
    }
  }
}
